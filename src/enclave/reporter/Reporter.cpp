#include <CJsonObject.hpp>
#include "Reporter.h"
#include "log/Log.h"
#include "metadata/Metadata.h"
#include "utils/CryptoUtils.h"
#include "validator/file/FileRandomInspector.h"
#include "Resource.h"

namespace omni {
	Reporter* Reporter::reporter = NULL;

	/**
	* @decription: single instance class function
	* @return: reporter instance
	*/

	Reporter* Reporter::get_instance() {
		if (Reporter::reporter == NULL) {
			Reporter::reporter = new Reporter();
		}

		return Reporter::reporter;
	}

	OmniStatus Reporter::send_storage_proof(uint64_t time_stamp) {
		OmniStatus omni_status = OmniStatus::OMNI_SUCCESS;
		sgx_status_t sgx_status = SGX_SUCCESS;

		// check file validation flag
		if (!FileRandomInspector::get_instance()->get_validated_file_proof()) {
			Log::get_instance()->error("Send storage proof failed! File has not been validated!\n");
			return OmniStatus::OMNI_REPORTER_FILE_NOT_VALIDATED;
		}

		// get pubkey
		secp256k1_public_t pub_key = Metadata::get_instance()->get_public_key();
		std::string pub_key_str = CryptoUtils::hexstring_safe(&(pub_key.data), sizeof(pub_key.data));

		// get prikey
		secp256k1_private_t priv_key = Metadata::get_instance()->get_private_key();

		// construct report
		neb::CJsonObject report_json;
		report_json.Add(REPORTER_PUB_KEY, pub_key_str);
		report_json.Add(REPORTER_TIME_STAMP, time_stamp);

		// get plot info
		size_t plot_size = Metadata::get_instance()->get_plot_size() * 1024 * 1024 * 1024;
		report_json.Add(REPORTER_PLOT_SIZE, plot_size);

		// get file info to be stored
		uint64_t files_size = 0;
		std::vector<std::string> file_cids_to_be_stored = Metadata::get_instance()->get_cids_of_files_to_be_stored();
		report_json.AddEmptySubArray(REPORTER_ADDED_FILES);
		for (uint32_t i = 0; i < file_cids_to_be_stored.size(); i++) {
			StoredFile* file = Metadata::get_instance()->get_file_to_be_stored(file_cids_to_be_stored[i]);
			if (NULL == file) {
				continue;
			}
			neb::CJsonObject added_file;
			added_file.Add(file->get_cid());
			added_file.Add(file->get_origin_size());
			report_json[REPORTER_ADDED_FILES].Add(added_file);
			files_size += file->get_origin_size();
		}

		// get file info to be deleted
		std::vector<std::string> file_cids_to_be_deleted = Metadata::get_instance()->get_cids_of_files_to_be_deleted();
		report_json.AddEmptySubArray(REPORTER_DELETED_FILES);
		for (uint32_t i = 0; i < file_cids_to_be_deleted.size(); i++) {
			StoredFile* file = Metadata::get_instance()->get_file_to_be_deleted(file_cids_to_be_deleted[i]);
			if (NULL == file) {
				continue;
			}
			neb::CJsonObject deleted_file;
			deleted_file.Add(file->get_cid());
			deleted_file.Add(file->get_origin_size());
			report_json[REPORTER_DELETED_FILES].Add(deleted_file);
		}

		// total file size
		files_size += Metadata::get_instance()->get_file_stored_size();
		report_json.Add(REPORTER_FILE_SIZE, files_size);

		// compute hash
		sgx_sha256_hash_t hash;
		std::string data_buffer;
		data_buffer = pub_key_str + std::to_string(time_stamp);
		// total file size
		data_buffer += std::to_string(files_size);
		// plot size
		data_buffer += std::to_string(plot_size);
		for (int i = 0; i < report_json[REPORTER_ADDED_FILES].GetArraySize(); i++) {
			std::string cid;
			report_json[REPORTER_ADDED_FILES][i].Get(0, cid);
			size_t file_size;
			report_json[REPORTER_ADDED_FILES][i].Get(1, file_size);
			data_buffer += cid;
			Log::get_instance()->debug("cid:%s\n", cid.c_str());
			Log::get_instance()->debug("size:%llu\n", file_size);
			data_buffer += std::to_string(file_size);
		}

		for (int i = 0; i < report_json[REPORTER_DELETED_FILES].GetArraySize(); i++) {
			std::string cid;
			report_json[REPORTER_DELETED_FILES][i].Get(0, cid);
			size_t file_size;
			report_json[REPORTER_DELETED_FILES][i].Get(1, file_size);
			data_buffer += cid;
			data_buffer += std::to_string(file_size);
		}

		if (data_buffer.size() > UINT32_MAX) {
			Log::get_instance()->error("Data to be hashed is too large!\n");
			return OmniStatus::OMNI_REPORTER_DATA_TO_BE_HASHED_TOO_LARGE_FAILED;
		}
		sgx_sha256_msg((uint8_t*)data_buffer.c_str(), (uint32_t)data_buffer.size(), &hash);
		std::string hash_str = CryptoUtils::hexstring_safe(&hash, sizeof(hash));
		Log::get_instance()->debug("Reporter hash: %s\n", hash_str.c_str());

		// compute signature
		std::string sign;
		if (!CryptoUtils::sign_recoverable(priv_key, hash, sign)) {
			Log::get_instance()->error("Reporter compute signature failed!\n");
			return OmniStatus::OMNI_REPORTER_COMPUTE_SIGNATURE_FAILED;
		}

		report_json.Add(REPORTER_SIGNATURE, sign);

		// send report
		sgx_status = ocall_reporter_send_storage_proof(&omni_status, report_json.ToString().c_str());
		if (SGX_SUCCESS != sgx_status) {
			Log::get_instance()->error("Send storage proof failed! SGX error code is: %#x\n", sgx_status);
			return OmniStatus::OMNI_REPORTER_SEND_PROOF_FAILED;
		}

		if (OmniStatus::OMNI_SUCCESS != omni_status) {
			Log::get_instance()->error("Send storage proof failed! Error code is: %d\n", omni_status);
			return omni_status;
		}

		Log::get_instance()->info("Send storage proof successfully!\n");
		FileRandomInspector::get_instance()->clear_validated_file_proof();

		// deal report result
		Metadata::get_instance()->deal_report_result(file_cids_to_be_stored, file_cids_to_be_deleted);

		return omni_status;
	}
}