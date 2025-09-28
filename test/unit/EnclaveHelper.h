#pragma once
#include <tchar.h>
#include <stdio.h>
#include "sgx_urts.h"

class EnclaveHelper {
public:
	static EnclaveHelper* enclave_helper;
	static EnclaveHelper* get_instance();
	sgx_enclave_id_t get_pid();
	int init_enclave();

private:
	sgx_enclave_id_t eid;
	EnclaveHelper();
};