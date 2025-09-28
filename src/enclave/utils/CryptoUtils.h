#pragma once
#include <string>
#include <sgx_tkey_exchange.h>

namespace omni {
	class secp256k1_public_t
	{
	public:
		uint8_t data[65];
	};

	class secp256k1_private_t
	{
	public:
		uint8_t data[32];
	};

	class CryptoUtils {
	public:
		static std::string hexstring_safe(const void* vsrc, size_t len);
		static std::string hash_to_cid(const uint8_t* hash);
		static int char_to_int(char input);
		static std::shared_ptr<uint8_t> hex_string_to_bytes(const char* src, size_t len);
		static bool generate_keypairs(secp256k1_private_t &priv_key, secp256k1_public_t &pub_key);
		static bool sign_recoverable(secp256k1_private_t priv_key, sgx_sha256_hash_t hash, std::string &sign);
	};
}