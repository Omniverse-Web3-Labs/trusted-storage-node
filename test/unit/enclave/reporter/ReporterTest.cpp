#include <gtest/gtest.h>
#include "../../EnclaveHelper.h"
#include "enclave_test_u.h"
#include "sgx_urts.h"
#include "OmniStatus.h"

//TEST(Reporter_Enclave, is_online) {
//	OmniStatus omni_status;
//	int is_online = 0;
//	sgx_status_t ret = ecall_ipfs_is_online(EnclaveHelper::get_instance()->get_pid(), &is_online);
//	EXPECT_EQ(ret, SGX_SUCCESS);
//	EXPECT_EQ(is_online, 1);
//}
//
//TEST(Reporter_Enclave, get_block) {
//	OmniStatus omni_status;
//	char cid[] = "QmcsojMgF4KVqXphvbkRrUukzheuJNd5Jgd2d9T4Mis5on";
//	uint8_t* p_data;
//	size_t size;
//	sgx_status_t ret = ecall_ipfs_get_block(EnclaveHelper::get_instance()->get_pid(), &omni_status, cid);
//	EXPECT_EQ(ret, SGX_SUCCESS);
//	EXPECT_EQ(omni_status, OMNI_SUCCESS);
//	EXPECT_EQ(global_size, 3287);
//}
//
//TEST(Reporter_Enclave, del) {
//	OmniStatus omni_status;
//	char cid[] = "QmcsojMgF4KVqXphvbkRrUukzheuJNd5Jgd2d9T4Mis5on";
//	sgx_status_t ret = ecall_ipfs_del(EnclaveHelper::get_instance()->get_pid(), &omni_status, cid);
//	EXPECT_EQ(ret, SGX_SUCCESS);
//	EXPECT_EQ(omni_status, OMNI_SUCCESS);
//}