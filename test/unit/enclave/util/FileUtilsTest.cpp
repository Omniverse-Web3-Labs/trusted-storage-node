#include <gtest/gtest.h>
#include "../../EnclaveHelper.h"
#include "enclave_test_u.h"
#include "sgx_urts.h"
#include "OmniStatus.h"

extern uint8_t* global_bytes;
extern size_t global_size;

TEST(FileUtils_Enclave, create_directory) {
	OmniStatus omni_status = OmniStatus::OMNI_SUCCESS;
	char path[] = "C:\\Omni\\test";
	sgx_status_t ret = ecall_fileUtils_create_directory(EnclaveHelper::get_instance()->get_pid(), &omni_status, path);
	EXPECT_EQ(ret, SGX_SUCCESS);
	EXPECT_EQ(omni_status, OmniStatus::OMNI_SUCCESS);
}

TEST(FileUtils_Enclave, write_file) {
	OmniStatus omni_status = OmniStatus::OMNI_SUCCESS;
	char path[] = "C:\\Omni\\test\\testfile";
	uint8_t data[] = { 111, 58, 64, 11, 3, 105, 88, 79, 23 };
	sgx_status_t ret = ecall_fileUtils_write_file(EnclaveHelper::get_instance()->get_pid(), &omni_status, path, data, sizeof(data));
	EXPECT_EQ(ret, SGX_SUCCESS);
	EXPECT_EQ(omni_status, OmniStatus::OMNI_SUCCESS);
}

TEST(FileUtils_Enclave, get_file) {
	OmniStatus omni_status = OmniStatus::OMNI_SUCCESS;
	char path[] = "C:\\Omni\\test\\testfile";
	uint8_t origin_data[] = { 111, 58, 64, 11, 3, 105, 88, 79, 23 };
	sgx_status_t ret = ecall_fileUtils_get_file(EnclaveHelper::get_instance()->get_pid(), &omni_status, path);
	EXPECT_EQ(ret, SGX_SUCCESS);
	EXPECT_EQ(omni_status, OmniStatus::OMNI_SUCCESS);
	int cmp_ret = memcmp(origin_data, global_bytes, global_size);
	EXPECT_EQ(cmp_ret, 0);
	EXPECT_EQ(global_size, sizeof(origin_data));
}

TEST(FileUtils_Enclave, rm_file) {
	OmniStatus omni_status = OmniStatus::OMNI_SUCCESS;
	char path[] = "C:\\Omni\\test\\testfile";
	sgx_status_t ret = ecall_fileUtils_rm_file(EnclaveHelper::get_instance()->get_pid(), &omni_status, path);
	EXPECT_EQ(ret, SGX_SUCCESS);
	EXPECT_EQ(omni_status, OmniStatus::OMNI_SUCCESS);
}

TEST(FileUtils_Enclave, rm_dir) {
	OmniStatus omni_status = OmniStatus::OMNI_SUCCESS;
	char path[] = "C:\\Omni\\test";
	sgx_status_t ret = ecall_fileUtils_rm_dir(EnclaveHelper::get_instance()->get_pid(), &omni_status, path);
	EXPECT_EQ(ret, SGX_SUCCESS);
	EXPECT_EQ(omni_status, OmniStatus::OMNI_SUCCESS);
}