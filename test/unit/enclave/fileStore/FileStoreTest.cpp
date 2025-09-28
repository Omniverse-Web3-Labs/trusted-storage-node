#include <gtest/gtest.h>
#include "../../EnclaveHelper.h"
#include "enclave_test_u.h"
#include "sgx_urts.h"
#include "OmniStatus.h"

TEST(FileStore_Enclave, add_file) {
	OmniStatus omni_status;
	char cid[] = "QmYRgUhjrYv5DtHJvJKwHxEUwK9C9tW86ngQ126hHUrZaf";
	sgx_status_t ret = ecall_fileStore_add_file(EnclaveHelper::get_instance()->get_pid(), &omni_status, cid);
	EXPECT_EQ(ret, SGX_SUCCESS);
	EXPECT_EQ(omni_status, OMNI_SUCCESS);
}

TEST(FileStore_Enclave, delete_file) {
	OmniStatus omni_status;
	char cid[] = "QmdHUb7ttiCvFGqf8D3L5PH7iomPx86ZAarH8xKrjwgqZT";
	sgx_status_t ret = ecall_fileStore_delete_file(EnclaveHelper::get_instance()->get_pid(), &omni_status, cid);
	EXPECT_EQ(ret, SGX_SUCCESS);
	EXPECT_EQ(omni_status, OMNI_SUCCESS);
}

TEST(FileStore_Enclave, check_file_store_status) {
	OmniStatus omni_status;
	char cid[] = "QmdHUb7ttiCvFGqf8D3L5PH7iomPx86ZAarH8xKrjwgqZT";
	sgx_status_t ret = ecall_fileStore_check_file_store_status(EnclaveHelper::get_instance()->get_pid(), &omni_status, cid);
	EXPECT_EQ(ret, SGX_SUCCESS);
	EXPECT_EQ(omni_status, OMNI_SUCCESS);
}