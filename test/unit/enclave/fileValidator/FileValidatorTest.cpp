#include <gtest/gtest.h>
#include "../../EnclaveHelper.h"
#include "enclave_test_u.h"
#include "sgx_urts.h"
#include "OmniStatus.h"

extern uint8_t* global_bytes;
extern size_t global_size;

TEST(FileValidatorTest_Enclave, validate_file) {
	OmniStatus omni_status = OmniStatus::OMNI_SUCCESS;
	char cid[] = "QmV9ACWEzmYWbHeoXukRmZJD8nB9LB6DDqj1PWojsFyuhd";
	sgx_status_t ret = ecall_fileValidator_validate_file(EnclaveHelper::get_instance()->get_pid(), &omni_status, cid);
	EXPECT_EQ(ret, SGX_SUCCESS);
	EXPECT_EQ(omni_status, OmniStatus::OMNI_SUCCESS);
}

TEST(FileValidatorTest_Enclave, validate_chunk) {
	OmniStatus omni_status = OmniStatus::OMNI_SUCCESS;
	char cid[] = "QmV9ACWEzmYWbHeoXukRmZJD8nB9LB6DDqj1PWojsFyuhd";
	char chunk_hash[] = "a78f51a3c97a51ab0e47f18d8cd6a278b01f5fe2a88e5a49ea8d874ef8a936df";
	sgx_status_t ret = ecall_fileValidator_validate_chunk(EnclaveHelper::get_instance()->get_pid(), &omni_status, cid, chunk_hash);
	EXPECT_EQ(ret, SGX_SUCCESS);
	EXPECT_EQ(omni_status, OmniStatus::OMNI_SUCCESS);
}

//TEST(FileValidatorTest_Enclave, validate_block) {
//	OmniStatus omni_status = OmniStatus::OMNI_SUCCESS;
//	char cid[] = "QmcsojMgF4KVqXphvbkRrUukzheuJNd5Jgd2d9T4Mis5on";
//	size_t chunk_num = 1;
//	size_t block_num = 1;
//	sgx_status_t ret = ecall_fileValidator_validate_block(EnclaveHelper::get_instance()->get_pid(), &omni_status, cid, );
//	EXPECT_EQ(ret, SGX_SUCCESS);
//	EXPECT_EQ(omni_status, OmniStatus::OMNI_SUCCESS);
//}