#include "FileValidator.h"
#include "sgx_tseal.h"
#include "sgx_trts.h"
#include "enclave_t.h"
#include "global.h"
#include "Parameter.h"
#include "Resource.h"
#include "metadata/Metadata.h"
#include "config/Config.h"
#include "utils/FileUtils.h"
#include "ipfs/IPFS.h"
#include "log/Log.h"

namespace omni {
	/**
	* @decription: validate file of cid, and also randomly inspect chunks of the file
	* @return: validate result
	*/
	OmniStatus FileValidator::validate_file(std::string cid) {
		OmniStatus omni_status = OmniStatus::OMNI_SUCCESS;

		StoredFile* file_stored = Metadata::get_instance()->get_file_stored(cid);

		if (NULL == file_stored) {
			Log::get_instance()->error("Validate file, file %s not exists!\n", cid.c_str());
			return OmniStatus::OMNI_UNEXPECTED_ERROR;
		}

		// get chunk info from db
		std::string chunk_info_str;
		omni_status = Database::get_instance()->get(cid, chunk_info_str);
		if (OmniStatus::OMNI_SUCCESS != omni_status) {
			Log::get_instance()->error("Validate file, get chunk info failed!\n");
			return omni_status;
		}

		neb::CJsonObject chunk_info;
		if (!chunk_info.Parse(chunk_info_str)) {
			return OmniStatus::OMNI_FILEVALIDATOR_PARSE_CHUNK_INFO_FAILED;
		}

		// validate chunk info merkle tree
		omni_status = this->validate_chunk_info_merkle_tree(file_stored->get_hash(), chunk_info);
		if (OmniStatus::OMNI_SUCCESS != omni_status) {
			Log::get_instance()->error("Validate file, validate chunk info failed!\n");
			return omni_status;
		}

		// inspect each chunk
		int chunk_num = chunk_info[FILESTORE_LINKS].GetArraySize();
		for (int i = 0; i < chunk_num; i++) {
			std::string chunk_hash = chunk_info[FILESTORE_LINKS][i](FILESTORE_DATA_HASH);
			
			// validate block
			omni_status = this->validate_chunk(cid, chunk_hash);
			if (OmniStatus::OMNI_SUCCESS != omni_status) {
				return omni_status;
			}
		}

		return omni_status;
	}

	/**
	* @decription: validate one chunk of a file, and also randomly inspect blocks of the chunk
	* @return: validate result
	*/
	OmniStatus FileValidator::validate_chunk(std::string cid, std::string chunk_hash) {
		OmniStatus omni_status = OmniStatus::OMNI_SUCCESS;

		// get chunk data
		std::string chunk_path = Config::get_instance()->get_file_path() + "/" + cid + "/" + chunk_hash;
		Log::get_instance()->debug("Validate chunk: %s\n", chunk_path.c_str());
		std::shared_ptr<uint8_t> chunk_data;
		uint32_t chunk_data_size = 0;
		omni_status = FileUtils::get_file(chunk_path, chunk_data, &chunk_data_size);
		if (OmniStatus::OMNI_SUCCESS != omni_status) {
			Log::get_instance()->error("get chunk data:%s failed!\n", chunk_path.c_str());
			return omni_status;
		}

		// compute chunk data hash
		sgx_sha256_hash_t chunk_hash_computed;
		sgx_sha256_msg(chunk_data.get(), chunk_data_size, &chunk_hash_computed);
		std::shared_ptr<uint8_t> chunk_hash_u = CryptoUtils::hex_string_to_bytes(chunk_hash.c_str(), chunk_hash.size());
		if (nullptr == chunk_hash_u) {
			Log::get_instance()->error("FileValidator: hex string to bytes failed! Skip file %s check!\n", cid.c_str());
			omni_status = OmniStatus::OMNI_HEX_STRING_TO_BYTES_FAILED;
			return omni_status;
		}

		// compare chunk hash
		int mem_ret = memcmp(chunk_hash_u.get(), &chunk_hash_computed, HASH_LENGTH);
		if (0 != mem_ret) {
			Log::get_instance()->error("FileValidator: validate chunk data:%s hash failed!\n", chunk_hash.c_str());
			return OmniStatus::OMNI_FILEVALIDATOR_CHUNK_HASH_CHECK_FAILED;
		}

		// unseal data
		uint32_t unsealed_chunk_data_size = sgx_get_encrypt_txt_len((sgx_sealed_data_t*)chunk_data.get());
		std::shared_ptr<uint8_t> unsealed_chunk_data = Utils::enc_malloc(unsealed_chunk_data_size);
		if (!unsealed_chunk_data) {
			return OmniStatus::OMNI_MALLOC_FAILED;
		}

		memset(unsealed_chunk_data.get(), 0, unsealed_chunk_data_size);
		sgx_status_t sgx_status = sgx_unseal_data((sgx_sealed_data_t*)chunk_data.get(), NULL, NULL, unsealed_chunk_data.get(), &unsealed_chunk_data_size);
		Log::get_instance()->debug("Validate chunk unsealed data size: %u!\n", unsealed_chunk_data_size);
		if (SGX_SUCCESS != sgx_status) {
			Log::get_instance()->error("Validate chunk: unseal data failed!\n");
			return OmniStatus::OMNI_UNSEAL_FAILED;
		}

		// get block number in the chunk
		uint32_t block_num = 0;
		memcpy(&block_num, unsealed_chunk_data.get(), sizeof(uint32_t));
		Log::get_instance()->debug("Validate chunk block num: %u!\n", block_num);
		if (0 == block_num) {
			Log::get_instance()->error("Validate chunk: block num is 0!\n");
			return OmniStatus::OMNI_UNEXPECTED_ERROR;
		}

		// choose block to be validated
		uint32_t rand_num = 0;
		sgx_read_rand((uint8_t*)&rand_num, sizeof(uint32_t));
		uint32_t inspect_block_num = rand_num % block_num;
		Log::get_instance()->debug("Validate chunk inspect block num: %u!\n", inspect_block_num);

		// locate position of block to be validated
		uint32_t inspect_start_pos, inspect_end_pos;
		inspect_start_pos = inspect_end_pos = FILESTORE_BLOCK_TAG_SIZE;
		for (uint32_t i = 0; i <= inspect_block_num; i++) {
			inspect_start_pos = inspect_end_pos;
			inspect_end_pos = 0;
			Log::get_instance()->debug("Validate chunk inspect start pos: %u!\n", inspect_start_pos);
			if (inspect_start_pos + FILESTORE_BLOCK_TAG_SIZE >= unsealed_chunk_data_size) {
				return OmniStatus::OMNI_UNEXPECTED_ERROR;
			}
			memcpy(&inspect_end_pos, unsealed_chunk_data.get() + inspect_start_pos, FILESTORE_BLOCK_TAG_SIZE);
			inspect_start_pos += FILESTORE_BLOCK_TAG_SIZE;
			inspect_end_pos += inspect_start_pos;
			Log::get_instance()->debug("Validate chunk inspect end pos: %u!\n", inspect_end_pos);
			if (inspect_end_pos > unsealed_chunk_data_size) {
				return OmniStatus::OMNI_UNEXPECTED_ERROR;
			}
		}

		omni_status = this->validate_block(unsealed_chunk_data.get() + inspect_start_pos, inspect_end_pos - inspect_start_pos);
		if (OmniStatus::OMNI_SUCCESS != omni_status) {
			return omni_status;
		}

		return omni_status;
	}

	/**
	* @decription: validate one block of a chunk
	* @return: validate result
	*/
	OmniStatus FileValidator::validate_block(uint8_t* block_data, uint32_t block_size) {
		OmniStatus omni_status = OmniStatus::OMNI_SUCCESS;

		// compute block hash
		sgx_sha256_hash_t block_hash;
		sgx_sha256_msg(block_data, block_size, &block_hash);

		// convert block hash to cid
		std::string block_cid = CryptoUtils::hash_to_cid((uint8_t*)block_hash);
		Log::get_instance()->debug("Validate block: %s\n", block_cid.c_str());

		// get block data from ipfs
		std::shared_ptr<uint8_t> block_data_from_ipfs;
		uint32_t block_size_from_ipfs = 0;
		omni_status = IPFS::get_instance()->get_block(block_cid.c_str(), block_data_from_ipfs, &block_size_from_ipfs);
		if (OmniStatus::OMNI_SUCCESS != omni_status) {
			return omni_status;
		}

		// compare block data
		if (memcmp(block_data, block_data_from_ipfs.get(), block_size) != 0) {
			omni_status = OmniStatus::OMNI_FILEVALIDATOR_BLOCK_CHECK_FAILED;
			return omni_status;
		}

		return omni_status;
	}

	/**
	* @decription: validate chunk info merkle tree
	* @return: validate result
	*/
	OmniStatus FileValidator::validate_chunk_info_merkle_tree(std::string hash, neb::CJsonObject &tree) {
		Log::get_instance()->debug("Validate chunk info merkle tree: %s\n", hash.c_str());
		OmniStatus omni_status = OmniStatus::OMNI_SUCCESS;

		int link_size = tree[FILESTORE_LINKS].GetArraySize();
		if (0 == link_size) {
			return OmniStatus::OMNI_SUCCESS;
		}

		if (link_size < 0) {
			return OmniStatus::OMNI_UNEXPECTED_ERROR;
		}

		// malloc buffer
		uint32_t hash_buffer_size = link_size * HASH_LENGTH;
		std::shared_ptr<uint8_t> hash_buffer = Utils::enc_malloc(hash_buffer_size);
		if (!hash_buffer) {
			return OmniStatus::OMNI_MALLOC_FAILED;
		}

		// fill buffer
		memset(hash_buffer.get(), 0, hash_buffer_size);
		Log::get_instance()->debug("chunk info merkle tree hash buffer size: %u\n", hash_buffer_size);
		for (int i = 0; i < link_size; i++) {
			std::string data_hash = tree[FILESTORE_LINKS][i](FILESTORE_DATA_HASH);
			Log::get_instance()->debug("chunk info merkle tree index %d hash %s\n", i, data_hash.c_str());
			std::shared_ptr<uint8_t> tmp_hash_u = CryptoUtils::hex_string_to_bytes(data_hash.c_str(), data_hash.size());
			if (nullptr == tmp_hash_u) {
				return OmniStatus::OMNI_UNEXPECTED_ERROR;
			}
			memcpy(hash_buffer.get() + (size_t)i * HASH_LENGTH, tmp_hash_u.get(), HASH_LENGTH);
		}

		// compute root hash
		sgx_sha256_hash_t root_hash;
		sgx_sha256_msg(hash_buffer.get(), hash_buffer_size, &root_hash);

		// hash to be compared
		std::shared_ptr<uint8_t> hash_u = CryptoUtils::hex_string_to_bytes(hash.c_str(), HASH_LENGTH * 2);
		if (nullptr == hash_u) {
			return OmniStatus::OMNI_MALLOC_FAILED;
		}

		// compare hash
		if (memcmp(hash_u.get(), root_hash, HASH_LENGTH) != 0) {
			omni_status = OmniStatus::OMNI_FILEVALIDATOR_CHUNK_ROOT_HASH_VALIDATE_FAILED;
		}

		return omni_status;
	}
}