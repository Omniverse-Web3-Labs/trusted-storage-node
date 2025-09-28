#include <sgx_tseal.h>
#include "Utils.h"
#include "enclave_t.h"
#include "enclave/log/Log.h"

namespace omni {
    OmniStatus Utils::seal_data_mrsigner(const uint8_t* src, uint32_t src_size, std::shared_ptr<uint8_t> &sealed_data, uint32_t* sealed_data_size) {
        sgx_status_t sgx_status = SGX_SUCCESS;
        OmniStatus omni_status = OmniStatus::OMNI_SUCCESS;
        *sealed_data_size = sgx_calc_sealed_data_size(0, src_size);
        sealed_data = enc_malloc(*sealed_data_size);
        if (nullptr == sealed_data) {
            return OmniStatus::OMNI_MALLOC_FAILED;
        }

        memset(sealed_data.get(), 0, *sealed_data_size);

        sgx_status = sgx_seal_data(0, NULL, src_size, src, *sealed_data_size, (sgx_sealed_data_t*)sealed_data.get());
        if (SGX_SUCCESS != sgx_status) {
            sealed_data = nullptr;
            return OmniStatus::OMNI_STORAGE_SEAL_FAILED;
        }

        return omni_status;
    }

    std::shared_ptr<uint8_t> Utils::enc_malloc(size_t sz) {
        try {
            std::shared_ptr<uint8_t> ptr(new uint8_t[sz], [](uint8_t* p) {delete[] p; });
            return ptr;
        }
        catch (std::exception& e) {
            Log::get_instance()->error("Malloc failed! Error message is: %s\n", e.what());
        }
        return nullptr;
    }

    void Utils::sleep(uint32_t ms) {
        sgx_status_t sgx_status = ocall_sleep(ms);
        if (SGX_SUCCESS != sgx_status) {
            Log::get_instance()->error("Call sleep failed!\n");
        }
    }
}