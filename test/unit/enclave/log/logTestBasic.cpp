#include <gtest/gtest.h>
#include "../../EnclaveHelper.h"
#include "enclave_test_u.h"
#include "sgx_urts.h"
#include "OmniStatus.h"

extern char g_print_buf[];

TEST(Log_Enclave, error) {
	OmniStatus omni_status;
	char format[] = "log error test, param str: %s, int: %d, float:%f";
	sgx_status_t ret = ecall_log_error(EnclaveHelper::get_instance()->get_pid(), &omni_status, format, "string", 3, 3.14159f);
	EXPECT_EQ(ret, SGX_SUCCESS);
	EXPECT_EQ(omni_status, OMNI_SUCCESS);
	char buf[1024];
	sprintf(buf, "log error test, param str: %s, int: %d, float:%f", "string", 3, 3.14159f);
	EXPECT_STREQ(g_print_buf, buf);
}

TEST(Log_Enclave, warn) {
	OmniStatus omni_status;
	char format[] = "log warn test, param str: %s, int: %d, float:%f";
	sgx_status_t ret = ecall_log_warn(EnclaveHelper::get_instance()->get_pid(), &omni_status, format, "string",  3, 3.14159f);
	EXPECT_EQ(ret, SGX_SUCCESS);
	EXPECT_EQ(omni_status, OMNI_SUCCESS);
	char buf[1024];
	sprintf(buf, "log warn test, param str: %s, int: %d, float:%f", "string", 3, 3.14159f);
	EXPECT_STREQ(g_print_buf, buf);
}

TEST(Log_Enclave, info) {
	OmniStatus omni_status;
	char format[] = "log info test, param str: %s, int: %d, float:%f";
	sgx_status_t ret = ecall_log_info(EnclaveHelper::get_instance()->get_pid(), &omni_status, format, "string",  3, 3.14159f);
	EXPECT_EQ(ret, SGX_SUCCESS);
	EXPECT_EQ(omni_status, OMNI_SUCCESS);
	char buf[1024];
	sprintf(buf, "log info test, param str: %s, int: %d, float:%f", "string", 3, 3.14159f);
	EXPECT_STREQ(g_print_buf, buf);
}

TEST(Log_Enclave, debug) {
	OmniStatus omni_status;
	char format[] = "log debug test, param str: %s, int: %d, float:%f";
	sgx_status_t ret = ecall_log_debug(EnclaveHelper::get_instance()->get_pid(), &omni_status, format, "string",  3, 3.14159f);
	EXPECT_EQ(ret, SGX_SUCCESS);
	EXPECT_EQ(omni_status, OMNI_SUCCESS);
	char buf[1024];
	sprintf(buf, "log debug test, param str: %s, int: %d, float:%f", "string", 3, 3.14159f);
	EXPECT_STREQ(g_print_buf, buf);
}