#include "PlotValidator.h"
#include "enclave_t.h"
#include "Resource.h"

namespace omni {
	/**
	* @decription: validate plotted file of hash, and also randomly inspect chunks of the file
	* @return: validate result
	*/
	OmniStatus PlotValidator::validate_plotted_file(size_t index) {
		OmniStatus omni_status = OmniStatus::OMNI_SUCCESS;

		std::shared_ptr<uint8_t> hash_u = Metadata::get_instance()->get_plotted_file_by_index(index);

		if (nullptr == hash_u) {
			Log::get_instance()->error("Validate plotted file, file not exists!\n");
			return OmniStatus::OMNI_UNEXPECTED_ERROR;
		}

		// get plotted file info
		std::string hash_str = CryptoUtils::hexstring_safe(hash_u.get(), HASH_LENGTH);
		std::string data_info_path = Config::get_instance()->get_plot_path() + "/" + hash_str + "/" + PLOT_DATA_INFO;
		std::shared_ptr<uint8_t> data_info;
		uint32_t data_size;
		omni_status = FileUtils::get_file(data_info_path, data_info, &data_size);
		if (OmniStatus::OMNI_SUCCESS != omni_status) {
			Log::get_instance()->error("Validate plotted file, get data info failed!\n");
			return omni_status;
		}

		// validate data info merkle tree
		sgx_sha256_hash_t root_sgx_hash;
		sgx_sha256_msg(data_info.get(), data_size, &root_sgx_hash);
		if (memcmp(&root_sgx_hash, hash_u.get(), HASH_LENGTH) != 0) {
			Log::get_instance()->error("Validate plotted file, check root hash failed!\n");
			return OmniStatus::OMNI_PLOTVALIDATOR_CHECK_ROOT_HASH_FAILED;
		}

		// inspect each chunk
		uint32_t check_chunk_num = (uint32_t)ceil(PLOT_RANDOM_DATA_NUM * PLOTVALIDATOR_INSPECT_RATIO_OF_BLOCK);
		Log::get_instance()->debug("inspect chunk num: %u\n", check_chunk_num);
		for (uint32_t i = 0; i < check_chunk_num; i++) {
			uint32_t rand_val;
			sgx_read_rand((uint8_t*)&rand_val, 4);
			size_t block_index = rand_val % PLOT_RANDOM_DATA_NUM;
			std::string chunk_hash = CryptoUtils::hexstring_safe(data_info.get() + block_index * HASH_LENGTH, HASH_LENGTH);
			
			// validate chunk
			omni_status = this->validate_chunk(hash_str, chunk_hash, block_index);
			if (OmniStatus::OMNI_SUCCESS != omni_status) {
				return omni_status;
			}
		}

		return omni_status;
	}

	/**
	* @decription: validate one chunk of a plotted file
	* @return: validate result
	*/
	OmniStatus PlotValidator::validate_chunk(std::string root_hash, std::string chunk_hash, size_t index) {
		OmniStatus omni_status = OmniStatus::OMNI_SUCCESS;

		// get chunk data
		std::string chunk_path = Config::get_instance()->get_plot_path() + "/" + root_hash + "/" + std::to_string(index) + "-" + chunk_hash;
		Log::get_instance()->debug("Validate chunk: %s\n", chunk_path.c_str());
		std::shared_ptr<uint8_t> chunk_data;
		uint32_t chunk_data_size = 0;
		omni_status = FileUtils::get_file(chunk_path, chunk_data, &chunk_data_size);
		if (OmniStatus::OMNI_SUCCESS != omni_status) {
			Log::get_instance()->error("get chunk data of plotted file:%s failed!\n", chunk_path.c_str());
			return omni_status;
		}

		// compute chunk data hash
		sgx_sha256_hash_t chunk_hash_computed;
		sgx_sha256_msg(chunk_data.get(), chunk_data_size, &chunk_hash_computed);
		std::shared_ptr<uint8_t> chunk_hash_u = CryptoUtils::hex_string_to_bytes(chunk_hash.c_str(), chunk_hash.size());
		if (nullptr == chunk_hash_u) {
			Log::get_instance()->error("PlotValidator: hex string to bytes failed! Skip plotted file %s check!\n", root_hash.c_str());
			return OmniStatus::OMNI_HEX_STRING_TO_BYTES_FAILED;
		}

		// compare chunk hash
		int mem_ret = memcmp(chunk_hash_u.get(), chunk_hash_computed, HASH_LENGTH);
		if (0 != mem_ret) {
			Log::get_instance()->error("PlotValidator: validate chunk data:%s hash failed!\n", chunk_path.c_str());
			return OmniStatus::OMNI_PLOTVALIDATOR_CHUNK_HASH_CHECK_FAILED;
		}

		return omni_status;
	}
}