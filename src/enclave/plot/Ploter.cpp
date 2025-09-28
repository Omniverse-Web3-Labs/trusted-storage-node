#include <sgx_key_exchange.h>
#include <CJsonObject.hpp>
#include "Ploter.h"
#include "sgx_trts.h"
#include "utils/FileUtils.h"
#include "ipfs/IPFS.h"
#include "enclave_t.h"
#include "utils/Utils.h"
#include "utils/CryptoUtils.h"
#include "config/Config.h"
#include "Parameter.h"
#include "Resource.h"
#include "enclave/log/Log.h"
#include "PlotScheduler.h"
#include "metadata/Metadata.h"

namespace omni {
	Ploter::Ploter() {
	}


	OmniStatus Ploter::plot() {
		OmniStatus omni_status = OmniStatus::OMNI_SUCCESS;

		std::shared_ptr<uint8_t> sealed_data;
		uint32_t sealed_data_size = 0;

		auto random_data = PlotScheduler::get_instance()->get_random_data();

		if (nullptr == random_data) {
			return OmniStatus::OMNI_PLOT_GET_RANDOM_DATA_FAILED;
		}

		// create directory
		char tmp_dir_c[16];
		sgx_read_rand((unsigned char*)tmp_dir_c, 16);
		std::string tmp_dir = Config::get_instance()->get_plot_path() + "/" + CryptoUtils::hexstring_safe(tmp_dir_c, 16);
		omni_status = FileUtils::create_directory(tmp_dir.c_str());
		if (OmniStatus::OMNI_SUCCESS != omni_status) {
			return omni_status;
		}

		// generate files
		std::shared_ptr<uint8_t> all_hashes = Utils::enc_malloc(PLOT_RANDOM_DATA_NUM * HASH_LENGTH);
		if (nullptr == all_hashes) {
			return OmniStatus::OMNI_PLOT_MALLOC_FOR_TOTAL_HASHES_FAILED;
		}

		for (uint32_t i = 0; i < PLOT_RANDOM_DATA_NUM; i++) {
			// seal data
			// to be continued, data must be sealed with mrenclave
			omni_status = Utils::seal_data_mrsigner(random_data.get(), PLOT_RANDOM_DATA_SIZE, sealed_data, &sealed_data_size);
			if (OmniStatus::OMNI_SUCCESS != omni_status) {
				return omni_status;
			}

			sgx_sha256_hash_t sgx_hash;
			sgx_sha256_msg(sealed_data.get(), sealed_data_size, &sgx_hash);

			memcpy(all_hashes.get() + i * HASH_LENGTH, sgx_hash, HASH_LENGTH);

			// save to directory
			std::string sgx_hash_str = CryptoUtils::hexstring_safe(sgx_hash, sizeof(sgx_hash));
			std::string path = tmp_dir + "/" + std::to_string(i) + "-" + sgx_hash_str;
			omni_status = FileUtils::write_file(path, sealed_data.get(), sealed_data_size);

			if (OmniStatus::OMNI_SUCCESS != omni_status) {
				Log::get_instance()->error("Save plot file %s failed! Error code is %d\n", tmp_dir.c_str(), omni_status);
				OmniStatus status = FileUtils::remove_directory(tmp_dir);
				if (OmniStatus::OMNI_SUCCESS != status) {
					Log::get_instance()->error("Delete plot file %s failed!\n", tmp_dir.c_str());
					return status;
				}
				return omni_status;
			}			
		}

		// generate hash for total 1GB plot file with method of hash list
		sgx_sha256_hash_t root_sgx_hash;
		sgx_sha256_msg(all_hashes.get(), PLOT_RANDOM_DATA_NUM * HASH_LENGTH, &root_sgx_hash);
		std::string root_sgx_hash_str = CryptoUtils::hexstring_safe(root_sgx_hash, sizeof(sgx_sha256_hash_t));

		// save sealed data info -- hashs to directory
		std::string data_info_path = tmp_dir + "/" + PLOT_DATA_INFO;
		omni_status = FileUtils::write_file(data_info_path, all_hashes.get(), PLOT_RANDOM_DATA_NUM * HASH_LENGTH);
		if (OmniStatus::OMNI_SUCCESS != omni_status) {
			Log::get_instance()->error("Save plot data info %s failed!\n", data_info_path.c_str());
			OmniStatus status = FileUtils::remove_directory(tmp_dir);
			if (OmniStatus::OMNI_SUCCESS != status) {
				Log::get_instance()->error("Delete plot file %s failed!\n", tmp_dir.c_str());
				return status;
			}
			return omni_status;
		}

		// change name of tmp_dir
		std::string new_dir = Config::get_instance()->get_plot_path() + "/" + root_sgx_hash_str;
		omni_status = FileUtils::rename(tmp_dir, new_dir);
		if (OmniStatus::OMNI_SUCCESS != omni_status) {
			Log::get_instance()->error("Rename tmp dir %s failed!\n", tmp_dir.c_str());
			OmniStatus status = FileUtils::remove_directory(tmp_dir);
			if (OmniStatus::OMNI_SUCCESS != status) {
				Log::get_instance()->error("Delete plot file %s failed!\n", tmp_dir.c_str());
				return status;
			}
			return omni_status;
		}

		// store into metadata
		std::shared_ptr<uint8_t> root_sgx_hash_u = Utils::enc_malloc(HASH_LENGTH);
		memcpy(root_sgx_hash_u.get(), root_sgx_hash, HASH_LENGTH);
		Metadata::get_instance()->add_plot_file(root_sgx_hash_u);

		return omni_status;
	}

	
}