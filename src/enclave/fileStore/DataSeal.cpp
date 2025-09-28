#include <sgx_key_exchange.h>
#include "DataSeal.h"
#include "Parameter.h"
#include "Resource.h"
#include "log/Log.h"
#include "utils/FileUtils.h"
#include "ipfs/IPFS.h"
#include "enclave_t.h"
#include "utils/Utils.h"
#include "utils/CryptoUtils.h"
#include "config/Config.h"

namespace omni {
	DataSeal::DataSeal() {
		this->data_buffer_offset = FILESTORE_BLOCK_TAG_SIZE;
		this->data_buffer = Utils::enc_malloc(FILESTORE_MAX_BLOCK_SIZE);
		memset(this->data_buffer.get(), 0, FILESTORE_MAX_BLOCK_SIZE);
	}

	OmniStatus DataSeal::deal_file(const char* cid) {
		OmniStatus omni_status = OmniStatus::OMNI_SUCCESS;

		this->root_cid = cid;

		// clean previous directory
		std::string file_directory = Config::get_instance()->get_file_path() + "/" + cid;
		omni_status = FileUtils::remove_directory(file_directory);

		// create directory
		omni_status = FileUtils::create_directory(file_directory);

		if (OmniStatus::OMNI_SUCCESS != omni_status) {
			return omni_status;
		}
		this->file_json.AddEmptySubArray(FILESTORE_LINKS);

		// seal block
		omni_status = this->deal_block(cid);
		if (OmniStatus::OMNI_SUCCESS != omni_status) {
			return omni_status;
		}

		// seal left data chunk
		if (this->data_buffer_offset > FILESTORE_BLOCK_TAG_SIZE) {
			omni_status = this->seal_chunk();
			if (OmniStatus::OMNI_SUCCESS != omni_status) {
				return omni_status;
			}
		}

		// compute root hash
		omni_status = this->compute_root_hash();
		Log::get_instance()->debug("Origin size is: %lld\n", this->origin_size);

		if (OmniStatus::OMNI_SUCCESS != omni_status) {
			Log::get_instance()->error("Root hash is miscalculated!\n");
		}

		return omni_status;
	}

	OmniStatus DataSeal::deal_block(const char* cid) {
		OmniStatus omni_status = OmniStatus::OMNI_SUCCESS;
		
		// get ipfs block data
		std::shared_ptr<uint8_t> block_data;
		uint32_t block_size = 0;
		omni_status = IPFS::get_instance()->get_block(cid, block_data, &block_size);
		if (OMNI_SUCCESS != omni_status) {
			return omni_status;
		}

		// compare cid
		sgx_sha256_hash_t data_hash;
		sgx_sha256_msg(block_data.get(), block_size, &data_hash);
		std::string real_cid = CryptoUtils::hash_to_cid((uint8_t*)&data_hash);
		if (memcmp(cid, real_cid.c_str(), CID_LENGTH) != 0) {
			return OmniStatus::OMNI_UNEXPECTED_ERROR;
		}

		// persist data if buffer overflow
		if (this->data_buffer_offset + block_size + FILESTORE_BLOCK_TAG_SIZE > FILESTORE_MAX_BLOCK_SIZE) {
			omni_status = this->seal_chunk();
			if (OmniStatus::OMNI_SUCCESS != omni_status) {
				return omni_status;
			}
			this->data_buffer_offset = FILESTORE_BLOCK_TAG_SIZE;
		}

		// copy data to data buffer
		// increase block num
		this->block_num_in_chunk++;
		Log::get_instance()->debug("Deal block block num is: %u\n", this->block_num_in_chunk);
		memcpy(this->data_buffer.get(), &(this->block_num_in_chunk), sizeof(uint32_t));
		uint32_t block_num = 0;
		memcpy(&block_num, this->data_buffer.get(), sizeof(uint32_t));
		// block data size
		memcpy(this->data_buffer.get() + this->data_buffer_offset, &block_size, FILESTORE_BLOCK_TAG_SIZE);
		this->data_buffer_offset += FILESTORE_BLOCK_TAG_SIZE;
		// copy block data
		memcpy(this->data_buffer.get() + this->data_buffer_offset, block_data.get(), block_size);
		this->data_buffer_offset += block_size;
		this->origin_size += block_size;
		block_num = 0;
		memcpy(&block_num, this->data_buffer.get(), sizeof(uint32_t));
		Log::get_instance()->debug("Deal block block num: %u, offset: %u!\n", block_num, this->data_buffer_offset);

		// deal with children
		std::vector<std::shared_ptr<uint8_t>> children_hashes;
		omni_status = IPFS::get_hashs_from_block(block_data.get(), block_size, children_hashes);
		if (OmniStatus::OMNI_SUCCESS != omni_status) {
			return omni_status;
		}

		for (size_t i = 0; i < children_hashes.size(); i++) {
			std::string child_cid = CryptoUtils::hash_to_cid(children_hashes[i].get());
			omni_status = this->deal_block(child_cid.c_str());
			if (OmniStatus::OMNI_SUCCESS != omni_status) {
				return omni_status;
			}
		}

		return omni_status;
	}

	OmniStatus DataSeal::seal_chunk() {
		OmniStatus omni_status = OmniStatus::OMNI_SUCCESS;
		// seal data chunk
		std::shared_ptr<uint8_t> sealed_data;
		uint32_t sealed_data_size = 0;
		uint32_t block_num = 0;
		memcpy(&block_num, this->data_buffer.get(), sizeof(uint32_t));
		Log::get_instance()->debug("Seal chunk block num: %u!\n", block_num);
		omni_status = Utils::seal_data_mrsigner(this->data_buffer.get(), this->data_buffer_offset, sealed_data, &sealed_data_size);
		// refresh
		if (OmniStatus::OMNI_SUCCESS != omni_status) {
			return omni_status;
		}

		sgx_sha256_hash_t sealed_data_hash;
		sgx_sha256_msg(sealed_data.get(), sealed_data_size, &sealed_data_hash);
		std::string sealed_data_path = Config::get_instance()->get_file_path() + "/" + this->root_cid + "/" + CryptoUtils::hexstring_safe(&sealed_data_hash, HASH_LENGTH);
		// persist data
		Log::get_instance()->debug("seal_chunk path:%s, size: %d\n", sealed_data_path.c_str(), sealed_data_size);
		omni_status = FileUtils::write_file(sealed_data_path, sealed_data.get(), sealed_data_size);
		if (OMNI_SUCCESS != omni_status) {
			return omni_status;
		}
		neb::CJsonObject chunk_json;
		chunk_json.Add(FILESTORE_DATA_HASH, CryptoUtils::hexstring_safe((uint8_t*)&sealed_data_hash, HASH_LENGTH));
		this->file_json[FILESTORE_LINKS].Add(chunk_json);
		this->sealed_size += sealed_data_size;
		return omni_status;
	}

	OmniStatus DataSeal::compute_root_hash() {
		OmniStatus omni_status = OmniStatus::OMNI_SUCCESS;

		if (this->file_json[FILESTORE_LINKS].GetArraySize() <= 0) {
			return OmniStatus::OMNI_UNEXPECTED_ERROR;
		}
		uint32_t hash_buffer_size = this->file_json[FILESTORE_LINKS].GetArraySize() * HASH_LENGTH;
		std::shared_ptr<uint8_t> hash_buffer = Utils::enc_malloc(hash_buffer_size);
		if (!hash_buffer) {
			return OmniStatus::OMNI_MALLOC_FAILED;
		}

		memset(hash_buffer.get(), 0, hash_buffer_size);
		for (int i = 0; i < this->file_json[FILESTORE_LINKS].GetArraySize(); i++) {
			std::string data_hash = this->file_json[FILESTORE_LINKS][i](FILESTORE_DATA_HASH);
			std::shared_ptr<uint8_t> data_hash_u = CryptoUtils::hex_string_to_bytes(data_hash.c_str(), data_hash.size());
			Log::get_instance()->debug("Compute root hash index %d hash %s\n", i, data_hash.c_str());
			if (nullptr == data_hash_u) {
				return OmniStatus::OMNI_UNEXPECTED_ERROR;
			}
			memcpy(hash_buffer.get() + (size_t)i * HASH_LENGTH, data_hash_u.get(), HASH_LENGTH);
		}

		sgx_sha256_hash_t root_hash;
		sgx_sha256_msg(hash_buffer.get(), hash_buffer_size, &root_hash);
		this->root_hash = CryptoUtils::hexstring_safe((uint8_t*)&root_hash, HASH_LENGTH);
		Log::get_instance()->debug("Compute root hash: %s\n", this->root_hash.c_str());

		return omni_status;
	}

	size_t DataSeal::get_origin_size() {
		return this->origin_size;
	}

	size_t DataSeal::get_sealed_size() {
		return this->sealed_size;
	}

	std::string DataSeal::get_root_cid() {
		return this->root_cid;
	}

	std::string DataSeal::get_root_hash() {
		return this->root_hash;
	}

	neb::CJsonObject& DataSeal::get_file_json() {
		return this->file_json;
	}
}