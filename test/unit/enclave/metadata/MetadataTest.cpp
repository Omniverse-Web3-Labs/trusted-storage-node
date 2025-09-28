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

//TEST(Metadata_Enclave, Initialize) {
//	OmniStatus omni_status;
//	sgx_status_t ret = ecall_metadata_initialize(EnclaveHelper::get_instance()->get_pid(), &omni_status);
//	EXPECT_EQ(ret, SGX_SUCCESS);
//	EXPECT_EQ(omni_status, OMNI_SUCCESS);
//}

TEST(Metadata_Enclave, generate_keypair) {
	OmniStatus status;
	sgx_status_t ret = ecall_metadata_generate_keypair(EnclaveHelper::get_instance()->get_pid(), &status);
	EXPECT_EQ(ret, SGX_SUCCESS);
	EXPECT_EQ(status, OmniStatus::OMNI_SUCCESS);
}

TEST(Metadata_Enclave, create_metadata) {
	OmniStatus omni_status;
	sgx_status_t ret = ecall_metadata_create_metadata(EnclaveHelper::get_instance()->get_pid(), &omni_status);
	EXPECT_EQ(ret, SGX_SUCCESS);
	EXPECT_EQ(omni_status, OMNI_SUCCESS);
}

TEST(Metadata_Enclave, store_metadata) {
	OmniStatus omni_status;
	sgx_status_t ret = ecall_metadata_store_metadata(EnclaveHelper::get_instance()->get_pid(), &omni_status);
	EXPECT_EQ(ret, SGX_SUCCESS);
	EXPECT_EQ(omni_status, OmniStatus::OMNI_SUCCESS);
}

TEST(Metadata_Enclave, add_stored_file) {
	OmniStatus omni_status;
	neb::CJsonObject json;
	json.Add(FILESTORE_CID, "QmV9ACWEzmYWbHeoXukRmZJD8nB9LB6DDqj1PWojsFyuhd");
	json.Add(FILESTORE_ROOT_HASH, "0b2b8e1707bae4d5ee9d078430819861a9eb69f8aaa24937d3546f5f9fd51c2d");
	json.Add(FILESTORE_ORIGIN_SIZE, 3301);
	json.Add(FILESTORE_SEALED_SIZE, 3861);
	std::string str = json.ToString();
	sgx_status_t ret = ecall_metadata_add_file_stored(EnclaveHelper::get_instance()->get_pid(), &omni_status, str.c_str());
	EXPECT_EQ(ret, SGX_SUCCESS);
	EXPECT_EQ(omni_status, OMNI_SUCCESS);
}

TEST(Metadata_Enclave, restore_metadata) {
	OmniStatus omni_status;
	sgx_status_t ret = ecall_metadata_restore_metadata(EnclaveHelper::get_instance()->get_pid(), &omni_status);
	EXPECT_EQ(ret, SGX_SUCCESS);
	EXPECT_EQ(omni_status, OMNI_SUCCESS);
}

//TEST(Metadata_Enclave, GetPubkey) {
//#define printf(_FORMATE, ...) printf_test(_FORMATE, ##__VA_ARGS__)
//	Metadata* metadata = *::getInstance();
//	metadata->getPubkey();
//}