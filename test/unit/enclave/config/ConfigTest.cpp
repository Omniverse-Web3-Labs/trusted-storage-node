#include <gtest/gtest.h>
#include "../../EnclaveHelper.h"
#include "enclave_test_u.h"
#include "sgx_urts.h"
#include "OmniStatus.h"

extern std::string global_string;

//TEST(Config_Enclave, get_plot_path) {
//	OmniStatus omni_status;
//	char* path = NULL;
//	size_t path_size = 0;
//	sgx_status_t ret = ecall_config_get_plot_path(EnclaveHelper::get_instance()->get_pid(), &omni_status, &path, &path_size);
//	EXPECT_EQ(ret, SGX_SUCCESS);
//	EXPECT_EQ(omni_status, OMNI_SUCCESS);
//}

TEST(Config_Enclave, get_file_path) {
	OmniStatus omni_status;
	char origin_path[] = "E://Test";
	sgx_status_t ret = ecall_config_set_file_path(EnclaveHelper::get_instance()->get_pid(), origin_path);
	EXPECT_EQ(ret, SGX_SUCCESS);
	ret = ecall_config_get_file_path(EnclaveHelper::get_instance()->get_pid());
	EXPECT_EQ(ret, SGX_SUCCESS);
	EXPECT_STREQ(global_string.c_str(), origin_path);
}