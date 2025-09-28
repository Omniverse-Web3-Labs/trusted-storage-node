#include "EnclaveHelper.h"

EnclaveHelper* EnclaveHelper::enclave_helper = NULL;

#define ENCLAVE_FILE _T("C:/George/storage_service/test/enclave_test/enclave_test.signed.dll")

/**
 * @desination: single instance class function to get instance
 * @return: log instance
 */
EnclaveHelper* EnclaveHelper::get_instance()
{
    if (EnclaveHelper::enclave_helper == NULL)
    {
        //log_mutex.lock();
        if (EnclaveHelper::enclave_helper == NULL)
        {
            EnclaveHelper::enclave_helper = new EnclaveHelper();
        }
        //log_mutex.unlock();
    }

    return EnclaveHelper::enclave_helper;
}

/**
 * @desination: constructor
 */
EnclaveHelper::EnclaveHelper()
{
    this->eid = 0;
}

sgx_enclave_id_t EnclaveHelper::get_pid() {
    return this->eid;
}

int EnclaveHelper::init_enclave() {
	sgx_enclave_id_t   eid;
	sgx_status_t       ret = SGX_SUCCESS;
	sgx_launch_token_t token = { 0 };
	int updated = 0;
	// Create the Enclave with above launch token.
	ret = sgx_create_enclave(ENCLAVE_FILE, SGX_DEBUG_FLAG, &token,
		&updated, &eid, NULL);
	if (ret != SGX_SUCCESS) {
		printf("App: error %#x, failed to create enclave.\n", ret);
		return -1;
	}
    this->eid = eid;

    return 0;
}