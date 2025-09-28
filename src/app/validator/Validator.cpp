#include "Validator.h"
#include "app/process/Process.h"
#include "app/log/Log.h"
#include "enclave_u.h"

namespace omni {
	Validator* Validator::validator = NULL;

	/**
	* @decription: single instance class function
	* @return: validator instance
	*/
	Validator* Validator::get_instance() {
		if (Validator::validator == NULL) {
			Validator::validator = new Validator();
		}

		return Validator::validator;
	}

	void validate_loop() {
		sgx_status_t sgx_status = ecall_validator_validation_task(Process::get_instance()->get_eid());
		if (SGX_SUCCESS != sgx_status) {
			Log::get_instance()->error("Start validation task failed! SGX error code is: %#x\n", sgx_status);
		}
	}

	void Validator::run() {
		this->validate_task_ptr = std::make_shared<std::future<void>>(std::async(std::launch::async, validate_loop));
	}
}