#include <gtest/gtest.h>
#include "../../EnclaveHelper.h"
#include "enclave_test_u.h"
#include "sgx_urts.h"
#include "OmniStatus.h"

extern std::string global_string;
extern uint8_t* global_bytes;
extern size_t global_size;

TEST(CryptoUtils_Enclave, hexstring_safe) {
	uint8_t hex[] = { 111, 58, 64, 11, 3, 105, 88, 79, 23 };
	sgx_status_t ret = ecall_cryptoUtils_hexstring_safe(EnclaveHelper::get_instance()->get_pid(), (void*)hex, sizeof(hex));
	EXPECT_EQ(ret, SGX_SUCCESS);
	EXPECT_STREQ(global_string.c_str(), "6f3a400b0369584f17");
}

TEST(CryptoUtils_Enclave, char_to_int) {
	char a = 'b';
	int b = 0;
	sgx_status_t ret = ecall_cryptoUtils_char_to_int(EnclaveHelper::get_instance()->get_pid(), a, &b);
	EXPECT_EQ(ret, SGX_SUCCESS);
	EXPECT_EQ(b, 11);
}

TEST(CryptoUtils_Enclave, hash_to_cid) {
	uint8_t hash[] = { 0x2A,0xCA,0x4F,0x20,0x98,0x30,0x4C,0xC1,0x8B,0xD9,0xC0,0xAE,0x57,0x4E,0xA7,0x86,0x1C,0xAA,0x31,0x02,0x15,0xEA,0x74,0xFE,0xDF,0xB7,0xA0,0xC5,0xBD,0xA1,0x3E,0x3F };
	sgx_status_t ret = ecall_cryptoUtils_hash_to_cid(EnclaveHelper::get_instance()->get_pid(), hash, sizeof(hash));
	EXPECT_EQ(ret, SGX_SUCCESS);
	EXPECT_STREQ(global_string.c_str(), "QmRDgkoY5w9ot2qpe2NN1KCqJNwGJihZpb95hhXNNgKRAv");
}

TEST(CryptoUtils_Enclave, hex_string_to_bytes) {
	char hex[] = "6f3a400b0369584f17";
	size_t hex_size = sizeof(hex) - 1;
	sgx_status_t ret = ecall_cryptoUtils_hex_string_to_bytes(EnclaveHelper::get_instance()->get_pid(), hex, hex_size);
	EXPECT_EQ(ret, SGX_SUCCESS);
	uint8_t hex_bytes[] = { 111, 58, 64, 11, 3, 105, 88, 79, 23 };
	int cmp_ret = memcmp(hex_bytes, global_bytes, global_size);
	EXPECT_EQ(cmp_ret, 0);
}