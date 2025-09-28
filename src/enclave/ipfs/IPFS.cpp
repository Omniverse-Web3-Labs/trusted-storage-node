#include "IPFS.h"
#include "enclave_t.h"
#include "Parameter.h"
#include "Resource.h"
#include "utils/Utils.h"

namespace omni {
	IPFS* IPFS::ipfs = NULL;

	/**
	* @decription: single instance class function
	* @return: IPFS instance
	*/

	IPFS* IPFS::get_instance() {
		if (IPFS::ipfs == NULL) {
			IPFS::ipfs = new IPFS();
		}

		return IPFS::ipfs;
	}

    /**
    * @description: test if there is usable IPFS
    * @return: test result
    */
    bool IPFS::is_online() {
        int is_online;
        sgx_status_t sgx_status = ocall_ipfs_is_online(&is_online);
        if (SGX_SUCCESS != sgx_status) {
            return false;
        }

        if (is_online != 1) {
            return false;
        }

        return true;
    }

	/**
	* @description: get ipfs block
	* @param cid: pointer to ipfs content id
	* @return: omni status
	*/
	OmniStatus IPFS::get_block(const char* cid, std::shared_ptr<uint8_t> &data, uint32_t* data_size) {
		OmniStatus omni_status = OmniStatus::OMNI_SUCCESS;

        uint8_t* ipfs_data = NULL;
        sgx_status_t sgx_status = ocall_ipfs_get_block(&omni_status, cid, &ipfs_data, data_size);
        if (SGX_SUCCESS != sgx_status) {
            return OmniStatus::OMNI_UNEXPECTED_ERROR;
        }

        std::shared_ptr<uint8_t> enclave_data = Utils::enc_malloc(*data_size);
        if (!enclave_data) {
            ocall_free_buffer(&omni_status, &ipfs_data);
            return OmniStatus::OMNI_MALLOC_FAILED;
        }
        memcpy(enclave_data.get(), ipfs_data, *data_size);
        ocall_free_buffer(&omni_status, &ipfs_data);

        data = enclave_data;

		return omni_status;
	}

	/**
	* @description: del ipfs file
	* @param cid: pointer to ipfs content id
	* @return: omni status
	*/
	OmniStatus IPFS::del(const char* cid) {
		OmniStatus omni_status = OmniStatus::OMNI_SUCCESS;

        sgx_status_t sgx_status = ocall_ipfs_del(&omni_status, cid);
        if (SGX_SUCCESS != sgx_status) {
            return OmniStatus::OMNI_UNEXPECTED_ERROR;
        }

		return omni_status;
	}

    /**
     * @description: Get the hashs of links from ipfs block
     * @param block_data -> ipfs block data
     * @param block_size -> ipfs block size
     * @param hashs -> Return hashs, which need to be released when used up
     * @return: Status
     */
    OmniStatus IPFS::get_hashs_from_block(const uint8_t* block_data, size_t block_size, std::vector<std::shared_ptr<uint8_t>>& hashs)
    {
        if (block_data == NULL || block_size == 0)
        {
            return OmniStatus::OMNI_IPFS_BLOCK_EMPTY;
        }

        size_t index = 0;
        while (index <= block_size)
        {
            if (block_data[index] != 0x12)
            {
                break;
            }
            index++;

            // Get link size
            uint32_t link_size = 0;
            for (uint8_t shift = 0;; shift += 7)
            {
                if (shift >= 64)
                {
                    return OmniStatus::OMNI_UNEXPECTED_ERROR;
                }

                if (index >= block_size)
                {
                    return OmniStatus::OMNI_UNEXPECTED_ERROR;
                }

                uint8_t b = block_data[index];
                index++;
                link_size |= uint32_t(b & 0x7F) << shift;
                if (b < 0x80)
                {
                    break;
                }
            }

            std::shared_ptr<uint8_t> hash = Utils::enc_malloc(HASH_LENGTH);
            if (!hash) {
                return OmniStatus::OMNI_MALLOC_FAILED;
            }

            memcpy(hash.get(), block_data + index + 4, HASH_LENGTH);
            hashs.push_back(hash);

            index += link_size;
        }

        return OmniStatus::OMNI_SUCCESS;
    }
}