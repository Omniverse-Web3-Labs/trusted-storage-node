#include <gtest/gtest.h>
#include "../../EnclaveHelper.h"
#include "enclave_test_u.h"
#include "sgx_urts.h"
#include "OmniStatus.h"

TEST(DataSeal_Enclave, deal_file) {
	OmniStatus omni_status;
	sgx_status_t ret = ecall_config_set_file_path(EnclaveHelper::get_instance()->get_pid(), "C:/Omni");
	EXPECT_EQ(ret, SGX_SUCCESS);
	char cid[] = "QmdHUb7ttiCvFGqf8D3L5PH7iomPx86ZAarH8xKrjwgqZT";
	ret = ecall_dataSeal_deal_file(EnclaveHelper::get_instance()->get_pid(), &omni_status, cid);
	EXPECT_EQ(ret, SGX_SUCCESS);
	EXPECT_EQ(omni_status, OMNI_SUCCESS);
}

TEST(DataSeal_Enclave, deal_block) {
	OmniStatus omni_status;
	sgx_status_t ret = ecall_config_set_file_path(EnclaveHelper::get_instance()->get_pid(), "C:/Omni");
	EXPECT_EQ(ret, SGX_SUCCESS);
	char cid[] = "QmdHUb7ttiCvFGqf8D3L5PH7iomPx86ZAarH8xKrjwgqZT";
	ret = ecall_dataSeal_deal_block(EnclaveHelper::get_instance()->get_pid(), &omni_status, cid);
	EXPECT_EQ(ret, SGX_SUCCESS);
	EXPECT_EQ(omni_status, OMNI_SUCCESS);
}

TEST(DataSeal_Enclave, seal_chunk) {
	OmniStatus omni_status;
	char data = NULL;
	size_t data_size = 0;
	sgx_status_t ret = ecall_dataSeal_seal_chunk(EnclaveHelper::get_instance()->get_pid(), &omni_status);
	EXPECT_EQ(ret, SGX_SUCCESS);
	EXPECT_EQ(omni_status, OMNI_SUCCESS);
}


TEST(DataSeal_Enclave, compute_root_hash) {
	OmniStatus omni_status;
	char data = NULL;
	size_t data_size = 0;
	sgx_status_t ret = ecall_dataSeal_compute_root_hash(EnclaveHelper::get_instance()->get_pid(), &omni_status);
	EXPECT_EQ(ret, SGX_SUCCESS);
	EXPECT_EQ(omni_status, OMNI_SUCCESS);
}