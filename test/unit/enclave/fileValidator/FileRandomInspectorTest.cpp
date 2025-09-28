#include <gtest/gtest.h>
#include <json/CJsonObject.hpp>
#include "../../EnclaveHelper.h"
#include "enclave_test_u.h"
#include "sgx_urts.h"
#include "OmniStatus.h"

extern uint8_t* global_bytes;
extern size_t global_size;

#define FILESTORE_CID "c"
#define FILESTORE_ROOT_HASH "r"
#define FILESTORE_DATA_HASH "d"
#define FILESTORE_LINKS "l"
#define FILESTORE_LINKS_NUM "n"
#define FILESTORE_ORIGIN_SIZE "o"
#define FILESTORE_SEALED_SIZE "s"
#define FILESTORE_MAX_BLOCK_SIZE 8388608
#define FILESTORE_BLOCK_TAG_SIZE 4

TEST(FileRandomInspectorTest_Enclave, random_inspect) {
	OmniStatus omni_status = OmniStatus::OMNI_SUCCESS;
	sgx_status_t ret = ecall_metadata_create_metadata(EnclaveHelper::get_instance()->get_pid(), &omni_status);
	EXPECT_EQ(ret, SGX_SUCCESS);
	EXPECT_EQ(omni_status, OMNI_SUCCESS);
	neb::CJsonObject json;
	json.Add(FILESTORE_CID, "QmV9ACWEzmYWbHeoXukRmZJD8nB9LB6DDqj1PWojsFyuhd");
	json.Add(FILESTORE_ROOT_HASH, "0344a99838e691684d55ba26b6fa8b433df26062bcd02a9484e793e9591bebeb");
	json.Add(FILESTORE_ORIGIN_SIZE, 3301);
	json.Add(FILESTORE_SEALED_SIZE, 3861);
	std::string str = json.ToString();
	ret = ecall_metadata_add_file_stored(EnclaveHelper::get_instance()->get_pid(), &omni_status, str.c_str());
	EXPECT_EQ(ret, SGX_SUCCESS);
	EXPECT_EQ(omni_status, OMNI_SUCCESS);
	ret = ecall_fileRandomInspector_random_inspect(EnclaveHelper::get_instance()->get_pid(), &omni_status);
	EXPECT_EQ(ret, SGX_SUCCESS);
	EXPECT_EQ(omni_status, OmniStatus::OMNI_SUCCESS);
}

TEST(FileRandomInspectorTest_Enclave, validate_file) {
	OmniStatus omni_status = OmniStatus::OMNI_SUCCESS;
	char cid[] = "QmV9ACWEzmYWbHeoXukRmZJD8nB9LB6DDqj1PWojsFyuhd";
	sgx_status_t ret = ecall_fileRandomInspector_validate_file(EnclaveHelper::get_instance()->get_pid(), &omni_status, cid);
	EXPECT_EQ(ret, SGX_SUCCESS);
	EXPECT_EQ(omni_status, OmniStatus::OMNI_SUCCESS);
}