#include <gtest/gtest.h>
#include <sgx_tseal.h>
#include "../../EnclaveHelper.h"
#include "enclave_test_u.h"
#include "sgx_urts.h"
#include "OmniStatus.h"

TEST(Utils_Enclave, seal_data_mrsigner) {
	OmniStatus omni_status;
	char data[] = "xxx";
	sgx_sealed_data_t sealed_data;
	size_t sealed_size;
	sgx_status_t ret = ecall_Utils_seal_data_mrsigner(EnclaveHelper::get_instance()->get_pid(), &omni_status, (uint8_t*)data, sizeof(data));
	EXPECT_EQ(ret, SGX_SUCCESS);
	EXPECT_EQ(omni_status, OmniStatus::OMNI_SUCCESS);
}