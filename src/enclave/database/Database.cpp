#include "Database.h"
#include "enclave_t.h"
#include "Parameter.h"
#include "log/Log.h"

namespace omni {
	Database* Database::database = NULL;

	/**
	* @decription: single instance class function
	* @return: Database instance
	*/

	Database* Database::get_instance() {
		if (Database::database == NULL) {
			Database::database = new Database();
		}

		return Database::database;
	}

	OmniStatus Database::put(std::string key, std::string value) {
		OmniStatus omni_status = OmniStatus::OMNI_SUCCESS;
		sgx_status_t sgx_status = ocall_database_put(&omni_status, key.c_str(), (uint8_t*)value.c_str(), value.size());
		if (SGX_SUCCESS != sgx_status) {
			return OmniStatus::OMNI_UNEXPECTED_ERROR;
		}
		return omni_status;
	}

	OmniStatus Database::get(std::string key, std::string& value) {
		OmniStatus omni_status = OmniStatus::OMNI_SUCCESS;
		uint8_t* data = NULL;
		size_t size = 0;
		sgx_status_t sgx_status = ocall_database_get(&omni_status, key.c_str(), &data, &size);
		if (SGX_SUCCESS != sgx_status) {
			return OmniStatus::OMNI_UNEXPECTED_ERROR;
		}

		if (OmniStatus::OMNI_SUCCESS != omni_status) {
			return omni_status;
		}

		value = std::string((char*)data, size);

		sgx_status = ocall_free_buffer(&omni_status, &data);

		if (SGX_SUCCESS != sgx_status) {
			return OmniStatus::OMNI_UNEXPECTED_ERROR;
		}
		Log::get_instance()->debug("Database get, key: %s, value, %s\n", key.c_str(), value.c_str());

		return omni_status;
	}

	OmniStatus Database::del(std::string key) {
		OmniStatus omni_status = OmniStatus::OMNI_SUCCESS;
		sgx_status_t sgx_status = ocall_database_del(&omni_status, key.c_str());
		if (SGX_SUCCESS != sgx_status) {
			return OmniStatus::OMNI_UNEXPECTED_ERROR;
		}
		return omni_status;
	}
}