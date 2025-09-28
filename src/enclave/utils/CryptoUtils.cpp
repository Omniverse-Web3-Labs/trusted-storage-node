#include "CryptoUtils.h"
#include "secp256k1/src/secp256k1.c"
#include "OmniStatus.h"
#include "Parameter.h"
#include "Resource.h"
#include "sgx_trts.h"
#include "utils/Utils.h"

namespace omni {
    const double base58_ifactor = 1.36565823730976103695740418120764243208481439700722980119458355862779176747360903943915516885072037696111192757109;
    const char* const BASE58_ALPHABET = "123456789ABCDEFGHJKLMNPQRSTUVWXYZabcdefghijkmnopqrstuvwxyz";

    /**
     * @description: transform string to hexstring, thread safe
     * @param vsrc: source byte array
     * @param len: source byte array length
     * @return: hexstringed data
     */
    std::string CryptoUtils::hexstring_safe(const void* vsrc, size_t len)
    {
        const char _hextable[] = "0123456789abcdef";
        size_t i;
        const uint8_t* src = (const uint8_t*)vsrc;
        char* hex_buffer = (char*)malloc(len * 2);
        if (hex_buffer == NULL)
        {
            return "";
        }
        memset(hex_buffer, 0, len * 2);
        char* bp;

        for (i = 0, bp = hex_buffer; i < len; ++i)
        {
            *bp = _hextable[src[i] >> 4];
            ++bp;
            *bp = _hextable[src[i] & 0xf];
            ++bp;
        }

        std::string ans(hex_buffer, len * 2);

        free(hex_buffer);

        return ans;
    }

    /**
     * @description: convert hash to cid
     * @param hash: hash to be encoded
     * @return: CID
     */
    std::string CryptoUtils::hash_to_cid(const uint8_t* hash)
    {
        int length = 0, pbegin = 0, pend = HASH_LENGTH + 2;
        const int size = (int)(1 + base58_ifactor * ((double)pend - pbegin));
        unsigned char* b58 = new unsigned char[size];
        for (int i = 0; i < size; i++) b58[i] = 0;
        while (pbegin != pend)
        {
            unsigned int carry = pbegin == 0 ? 18 : pbegin == 1 ? 32 : hash[pbegin - 2];
            int i = 0;
            for (int it1 = size - 1; (carry || i < length) && (it1 != -1); it1--, i++)
            {
                carry += 256 * b58[it1];
                b58[it1] = carry % 58;
                carry /= 58;
            }
            if (carry)
            {
                delete[] b58;
                return 0;
            }
            length = i;
            pbegin++;
        }
        int it2 = size - length;
        while ((it2 - size) && !b58[it2])
        {
            it2++;
        }

        std::string res((size_t)size - it2, '\0');
        size_t res_index = 0;
        for (; it2 < size; ++it2)
        {
            res[res_index] = BASE58_ALPHABET[b58[it2]];
            res_index++;
        }

        delete[] b58;
        return res;
    }

    /**
     * @description: Change char to int
     * @param input -> Input char
     * @return: Corresponding int
     */
    int CryptoUtils::char_to_int(char input)
    {
        if (input >= '0' && input <= '9')
            return input - '0';
        if (input >= 'A' && input <= 'F')
            return input - 'A' + 10;
        if (input >= 'a' && input <= 'f')
            return input - 'a' + 10;
        return 0;
    }

    /**
     * @description: Convert hexstring to bytes array
     * @param src -> Source char*
     * @param len -> Source char* length
     * @return: Bytes array
     * @producer
     */
    std::shared_ptr<uint8_t> CryptoUtils::hex_string_to_bytes(const char* src, size_t len)
    {
        if (len % 2 != 0)
        {
            return NULL;
        }
                
        std::shared_ptr<uint8_t> p_target = Utils::enc_malloc(len / 2);
        if (nullptr == p_target) {
            return nullptr;
        }

        uint8_t* target = p_target.get();

        for (size_t i = 0; i < len / 2; i++) {
            *(target++) = (uint8_t)(char_to_int(*src) * 16 + char_to_int(src[1]));
            src += 2;
        }

        return p_target;
    }

    bool CryptoUtils::generate_keypairs(secp256k1_private_t& priv_key, secp256k1_public_t& pub_key) {
        unsigned char sec_key[32];
        secp256k1_pubkey pubkey;
        unsigned char pk_buf[65];
        size_t pk_size = 65;

        // random private key
        sgx_read_rand((uint8_t*)sec_key, sizeof(sec_key));        

        secp256k1_context* context = secp256k1_context_create(SECP256K1_CONTEXT_SIGN | SECP256K1_CONTEXT_VERIFY);

        secp256k1_ec_pubkey_create(context, &pubkey, sec_key);
        secp256k1_ec_pubkey_serialize(context, pk_buf, &pk_size, &pubkey, SECP256K1_EC_UNCOMPRESSED);

        memcpy(&(priv_key.data), sec_key, 32);
        memcpy(&(pub_key.data), pk_buf, 65);

        secp256k1_context_destroy(context);

        return true;
    }

    bool CryptoUtils::sign_recoverable(secp256k1_private_t priv_key, sgx_sha256_hash_t hash, std::string& sign) {
        secp256k1_ecdsa_recoverable_signature sig_recoverable;
        secp256k1_context* context = secp256k1_context_create(SECP256K1_CONTEXT_SIGN | SECP256K1_CONTEXT_VERIFY);
        unsigned char* p_hash = (unsigned char*)hash;
        unsigned char* p_priv = (unsigned char*)&priv_key;
        //int ret = secp256k1_ecdsa_sign_recoverable(context, &sig_recoverable, (unsigned char*)&hash, (unsigned char*)&priv_key, NULL, NULL);
        int ret = secp256k1_ecdsa_sign_recoverable(context, &sig_recoverable, p_hash, p_priv, NULL, NULL);
        if (1 != ret) {
            return false;
        }

        unsigned char buf[65];
        int rcid;
        ret = secp256k1_ecdsa_recoverable_signature_serialize_compact(context, buf, &rcid, &sig_recoverable);
        if (1 != ret) {
            return false;
        }
        buf[64] = (unsigned char)rcid;
        sign = hexstring_safe((void*)&buf, 65);

        secp256k1_context_destroy(context);

        return true;
    }
}