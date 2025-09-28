#include "FileUtils.h"
#include "enclave_t.h"
#include "utils/Utils.h"

namespace omni {
	OmniStatus FileUtils::remove_directory(std::string path) {
		OmniStatus omni_status = OmniStatus::OMNI_SUCCESS;
		sgx_status_t sgx_status = ocall_fileUtils_remove_directory(&omni_status, path.c_str());
		if (SGX_SUCCESS != sgx_status) {
			return OmniStatus::OMNI_UNEXPECTED_ERROR;
		}
		return omni_status;
	}

	OmniStatus FileUtils::remove_file(std::string path) {
		OmniStatus omni_status = OmniStatus::OMNI_SUCCESS;
		sgx_status_t sgx_status = ocall_fileUtils_remove_file(&omni_status, path.c_str());
		if (SGX_SUCCESS != sgx_status) {
			return OmniStatus::OMNI_UNEXPECTED_ERROR;
		}
		return omni_status;
	}

	OmniStatus FileUtils::create_directory(std::string path) {
		OmniStatus omni_status = OmniStatus::OMNI_SUCCESS;
		sgx_status_t sgx_status = ocall_fileUtils_create_directory(&omni_status, path.c_str());
		if (SGX_SUCCESS != sgx_status) {
			return OmniStatus::OMNI_UNEXPECTED_ERROR;
		}
		return omni_status;
	}

	OmniStatus FileUtils::write_file(std::string path, uint8_t* data, size_t data_size) {
		OmniStatus omni_status = OmniStatus::OMNI_SUCCESS;
		sgx_status_t sgx_status = ocall_fileUtils_write_file(&omni_status, path.c_str(), data, data_size);
		if (SGX_SUCCESS != sgx_status) {
			return OmniStatus::OMNI_FILEUTILS_UNEXPECTED_ERROR;
		}
		return omni_status;
	}

	OmniStatus FileUtils::get_file(std::string path, std::shared_ptr<uint8_t> &data, uint32_t* data_size) {
		OmniStatus omni_status = OmniStatus::OMNI_SUCCESS;
		uint8_t* tmp_data = NULL;
		uint32_t tmp_data_size = 0;
		sgx_status_t sgx_status = ocall_fileUtils_get_file(&omni_status, path.c_str(), &tmp_data, &tmp_data_size);
		if (SGX_SUCCESS != sgx_status) {
			return OmniStatus::OMNI_FILEUTILS_UNEXPECTED_ERROR;
		}

		if (OmniStatus::OMNI_SUCCESS != omni_status) {
			return omni_status;
		}
		
		data = Utils::enc_malloc(tmp_data_size);
		if (!data) {
			ocall_free_buffer(&omni_status, &tmp_data);
			return OmniStatus::OMNI_MALLOC_FAILED;
		}

		*data_size = tmp_data_size;
		memcpy(data.get(), tmp_data, tmp_data_size);
		ocall_free_buffer(&omni_status, &tmp_data);

		return omni_status;
	}

	OmniStatus FileUtils::rename(std::string old_path, std::string new_path) {
		OmniStatus omni_status = OmniStatus::OMNI_SUCCESS;
		sgx_status_t sgx_status = ocall_fileUtils_rename(&omni_status, old_path.c_str(), new_path.c_str());
		if (SGX_SUCCESS != sgx_status) {
			return OmniStatus::OMNI_UNEXPECTED_ERROR;
		}
		return omni_status;
	}
}