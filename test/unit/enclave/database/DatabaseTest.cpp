#include <gtest/gtest.h>
#include "../../EnclaveHelper.h"
#include "enclave_test_u.h"
#include "sgx_urts.h"
#include "OmniStatus.h"

extern std::string global_string;

TEST(Database_Enclave, put) {
	OmniStatus omni_status;
	sgx_status_t ret = ecall_database_put(EnclaveHelper::get_instance()->get_pid(), &omni_status, "test_key", "test_value");
	EXPECT_EQ(ret, SGX_SUCCESS);
	EXPECT_EQ(omni_status, OMNI_SUCCESS);
}

TEST(Database_Enclave, get) {
	OmniStatus omni_status;
	sgx_status_t ret = ecall_database_get(EnclaveHelper::get_instance()->get_pid(), &omni_status, "test_key");
	EXPECT_EQ(ret, SGX_SUCCESS);
	EXPECT_EQ(omni_status, OMNI_SUCCESS);
	EXPECT_STREQ(global_string.c_str(), "test_value");
}

TEST(Database_Enclave, del) {
	OmniStatus omni_status;
	sgx_status_t ret = ecall_database_del(EnclaveHelper::get_instance()->get_pid(), &omni_status, "test_key");
	EXPECT_EQ(ret, SGX_SUCCESS);
	EXPECT_EQ(omni_status, OMNI_SUCCESS);
}