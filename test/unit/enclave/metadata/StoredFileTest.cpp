#include <gtest/gtest.h>
#include <json/CJsonObject.hpp>
#include "../../EnclaveHelper.h"
#include "enclave_test_u.h"
#include "sgx_urts.h"
#include "OmniStatus.h"

#define FILESTORE_CID "c"
#define FILESTORE_ROOT_HASH "r"
#define FILESTORE_DATA_HASH "d"
#define FILESTORE_LINKS "l"
#define FILESTORE_LINKS_NUM "n"
#define FILESTORE_ORIGIN_SIZE "o"
#define FILESTORE_SEALED_SIZE "s"
#define FILESTORE_MAX_BLOCK_SIZE 8388608
#define FILESTORE_BLOCK_TAG_SIZE 4

TEST(StoredFile_Enclave, create_and_destroy) {
	OmniStatus omni_status;
	neb::CJsonObject json;
	json.Add(FILESTORE_CID, "QmdHUb7ttiCvFGqf8D3L5PH7iomPx86ZAarH8xKrjwgqZT");
	json.Add(FILESTORE_ROOT_HASH, "c44daa98a9a379c5a1253341fb23a3d4859d6df3603cd3c891b0a8eac3954cb6");
	json.Add(FILESTORE_ORIGIN_SIZE, 1024);
	json.Add(FILESTORE_SEALED_SIZE, 2048);
	std::string str = json.ToString();
	void* p_store_file = NULL;
	sgx_status_t ret = ecall_storedFile_create(EnclaveHelper::get_instance()->get_pid(), &omni_status, str.c_str(), &p_store_file);
	EXPECT_EQ(ret, SGX_SUCCESS);
	EXPECT_EQ(omni_status, SGX_SUCCESS);
	ret = ecall_storedFile_destroy(EnclaveHelper::get_instance()->get_pid(), &p_store_file);
	EXPECT_EQ(ret, SGX_SUCCESS);
}

TEST(StoredFile_Enclave, get_cid) {
	OmniStatus omni_status;
	neb::CJsonObject json;
	json.Add(FILESTORE_CID, "QmdHUb7ttiCvFGqf8D3L5PH7iomPx86ZAarH8xKrjwgqZT");
	json.Add(FILESTORE_ROOT_HASH, "c44daa98a9a379c5a1253341fb23a3d4859d6df3603cd3c891b0a8eac3954cb6");
	json.Add(FILESTORE_ORIGIN_SIZE, 1024);
	json.Add(FILESTORE_SEALED_SIZE, 2048);
	std::string str = json.ToString();
	void* p_store_file = NULL;
	sgx_status_t ret = ecall_storedFile_create(EnclaveHelper::get_instance()->get_pid(), &omni_status, str.c_str(), &p_store_file);
	EXPECT_EQ(ret, SGX_SUCCESS);
	EXPECT_EQ(omni_status, SGX_SUCCESS);
	char buf[46];
	ret = ecall_storedFile_get_cid(EnclaveHelper::get_instance()->get_pid(), &p_store_file, buf, 46);
	EXPECT_EQ(ret, SGX_SUCCESS);
	EXPECT_STREQ(std::string(buf, 46).c_str(), "QmdHUb7ttiCvFGqf8D3L5PH7iomPx86ZAarH8xKrjwgqZT");
	ret = ecall_storedFile_destroy(EnclaveHelper::get_instance()->get_pid(), &p_store_file);
	EXPECT_EQ(ret, SGX_SUCCESS);
}

TEST(StoredFile_Enclave, get_hash) {
	OmniStatus omni_status;
	neb::CJsonObject json;
	json.Add(FILESTORE_CID, "QmdHUb7ttiCvFGqf8D3L5PH7iomPx86ZAarH8xKrjwgqZT");
	json.Add(FILESTORE_ROOT_HASH, "c44daa98a9a379c5a1253341fb23a3d4859d6df3603cd3c891b0a8eac3954cb6");
	json.Add(FILESTORE_ORIGIN_SIZE, 1024);
	json.Add(FILESTORE_SEALED_SIZE, 2048);
	std::string str = json.ToString();
	void* p_store_file = NULL;
	sgx_status_t ret = ecall_storedFile_create(EnclaveHelper::get_instance()->get_pid(), &omni_status, str.c_str(), &p_store_file);
	EXPECT_EQ(ret, SGX_SUCCESS);
	EXPECT_EQ(omni_status, SGX_SUCCESS);
	char buf[64];
	ret = ecall_storedFile_get_hash(EnclaveHelper::get_instance()->get_pid(), &p_store_file, buf, 64);
	EXPECT_EQ(ret, SGX_SUCCESS);
	EXPECT_STREQ(std::string(buf, 64).c_str(), "c44daa98a9a379c5a1253341fb23a3d4859d6df3603cd3c891b0a8eac3954cb6");
	ret = ecall_storedFile_destroy(EnclaveHelper::get_instance()->get_pid(), &p_store_file);
	EXPECT_EQ(ret, SGX_SUCCESS);
}

TEST(StoredFile_Enclave, get_origin_size) {
	OmniStatus omni_status;
	neb::CJsonObject json;
	json.Add(FILESTORE_CID, "QmdHUb7ttiCvFGqf8D3L5PH7iomPx86ZAarH8xKrjwgqZT");
	json.Add(FILESTORE_ROOT_HASH, "c44daa98a9a379c5a1253341fb23a3d4859d6df3603cd3c891b0a8eac3954cb6");
	json.Add(FILESTORE_ORIGIN_SIZE, 1024);
	json.Add(FILESTORE_SEALED_SIZE, 2048);
	std::string str = json.ToString();
	void* p_store_file = NULL;
	sgx_status_t ret = ecall_storedFile_create(EnclaveHelper::get_instance()->get_pid(), &omni_status, str.c_str(), &p_store_file);
	EXPECT_EQ(ret, SGX_SUCCESS);
	EXPECT_EQ(omni_status, SGX_SUCCESS);
	size_t sz;
	ret = ecall_storedFile_get_origin_size(EnclaveHelper::get_instance()->get_pid(), &p_store_file, &sz);
	EXPECT_EQ(ret, SGX_SUCCESS);
	EXPECT_EQ(sz, 1024);
	ret = ecall_storedFile_destroy(EnclaveHelper::get_instance()->get_pid(), &p_store_file);
	EXPECT_EQ(ret, SGX_SUCCESS);
}

TEST(StoredFile_Enclave, get_sealed_size) {
	OmniStatus omni_status;
	neb::CJsonObject json;
	json.Add(FILESTORE_CID, "QmdHUb7ttiCvFGqf8D3L5PH7iomPx86ZAarH8xKrjwgqZT");
	json.Add(FILESTORE_ROOT_HASH, "c44daa98a9a379c5a1253341fb23a3d4859d6df3603cd3c891b0a8eac3954cb6");
	json.Add(FILESTORE_ORIGIN_SIZE, 1024);
	json.Add(FILESTORE_SEALED_SIZE, 2048);
	std::string str = json.ToString();
	void* p_store_file = NULL;
	sgx_status_t ret = ecall_storedFile_create(EnclaveHelper::get_instance()->get_pid(), &omni_status, str.c_str(), &p_store_file);
	EXPECT_EQ(ret, SGX_SUCCESS);
	EXPECT_EQ(omni_status, SGX_SUCCESS);
	size_t sz;
	ret = ecall_storedFile_get_sealed_size(EnclaveHelper::get_instance()->get_pid(), &p_store_file, &sz);
	EXPECT_EQ(ret, SGX_SUCCESS);
	EXPECT_EQ(sz, 2048);
	ret = ecall_storedFile_destroy(EnclaveHelper::get_instance()->get_pid(), &p_store_file);
	EXPECT_EQ(ret, SGX_SUCCESS);
}