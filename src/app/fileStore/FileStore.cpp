#include "FileStore.h"
#include "enclave_u.h"
#include "app/process/Process.h"
#include "app/log/Log.h"

namespace omni {
	FileStore* FileStore::file_store = NULL;

	/**
	* @decription: Single instance class function
	* @return: Config instance
	*/

	FileStore* FileStore::get_instance() {
		if (FileStore::file_store == NULL) {
			FileStore::file_store = new FileStore();
		}

		return FileStore::file_store;
	}

	OmniStatus FileStore::store_file(std::string cid) {
		OmniStatus omni_status = OmniStatus::OMNI_SUCCESS;
		sgx_status_t sgx_status = ecall_fileStore_add_file(Process::get_instance()->get_eid(), &omni_status, cid.c_str());
		if (SGX_SUCCESS != sgx_status) {
			Log::get_instance()->error("Store file falied! SGX error code is: %#x\n", sgx_status);
			return OmniStatus::OMNI_REPORTER_SEND_PROOF_FAILED;
		}

		if (OmniStatus::OMNI_SUCCESS != omni_status) {
			Log::get_instance()->error("Store file failed! Error code is: %d\n", omni_status);
			return omni_status;
		}
		return omni_status;
	}

	OmniStatus FileStore::delete_file(std::string cid) {
		OmniStatus omni_status = OmniStatus::OMNI_SUCCESS;
		sgx_status_t sgx_status = ecall_fileStore_delete_file(Process::get_instance()->get_eid(), &omni_status, cid.c_str());
		if (SGX_SUCCESS != sgx_status) {
			Log::get_instance()->error("Delete file falied! SGX error code is: %#x\n", sgx_status);
			return OmniStatus::OMNI_REPORTER_SEND_PROOF_FAILED;
		}

		if (OmniStatus::OMNI_SUCCESS != omni_status) {
			Log::get_instance()->error("Delete file failed! Error code is: %d\n", omni_status);
			return omni_status;
		}
		return omni_status;
	}
}