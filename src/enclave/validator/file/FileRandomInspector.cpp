#include "FileRandomInspector.h"
#include "sgx_trts.h"
#include "enclave_t.h"
#include "Parameter.h"
#include "fileStore/FileStore.h"
#include "metadata/Metadata.h"
#include "FileValidator.h"

namespace omni {
	FileRandomInspector* FileRandomInspector::file_random_inspector = NULL;

	/**
	* @decription: single instance class function
	* @return: FileRandomInspector instance
	*/

	FileRandomInspector* FileRandomInspector::get_instance() {
		if (FileRandomInspector::file_random_inspector == NULL) {
			FileRandomInspector::file_random_inspector = new FileRandomInspector();
		}

		return FileRandomInspector::file_random_inspector;
	}

	OmniStatus FileRandomInspector::random_inspect() {
		OmniStatus omni_status = OmniStatus::OMNI_SUCCESS;

		// get the size of files needed to be inspected
		size_t stored_files_size = Metadata::get_instance()->get_stored_file_size();
		size_t inspect_files_size = std::max((int)(stored_files_size * FILEVALIDATOR_INSPECT_RATIO), FILEVALIDATOR_INSPECT_MIN_NUM);
		Log::get_instance()->debug("stored file size:%lld, inspect file size:%lld\n", stored_files_size, inspect_files_size);
		// get file list needed to be inspected
		std::vector<std::string> inspect_file_cid_vector;
		std::vector<std::string> stored_file_cid_vector = Metadata::get_instance()->get_cids_of_files_stored();
		if (inspect_files_size >= stored_files_size) {
			inspect_file_cid_vector = stored_file_cid_vector;
		}
		else {
			uint32_t rand_val;
			size_t rand_index = 0;
			std::vector<std::string>::iterator it;
			std::vector<std::string> tmp_stored_file_cid_vector = stored_file_cid_vector;
			for (size_t i = 0; i < inspect_files_size; i++) {
				sgx_read_rand((unsigned char*)&rand_val, sizeof(rand_val));
				rand_index = rand_val % tmp_stored_file_cid_vector.size();
				inspect_file_cid_vector.push_back(tmp_stored_file_cid_vector[rand_index]);
				it = tmp_stored_file_cid_vector.begin() + rand_index;
				tmp_stored_file_cid_vector.erase(it);
			}
		}
		Log::get_instance()->debug("real inspect file size:%lld\n", inspect_file_cid_vector.size());

		// validate each chosen file
		for (std::vector<std::string>::iterator it = inspect_file_cid_vector.begin(); it != inspect_file_cid_vector.end(); it++) {
			std::string cid = *it;
			omni_status = this->validate_file(cid);
			if (OmniStatus::OMNI_SUCCESS != omni_status) {
				Log::get_instance()->info("validate file failed, cid: %s\n", cid.c_str());
				FileStore::get_instance()->delete_file(cid.c_str());
			}
		}

		// update validated file proof
		this->validated_file_proof_mutex.lock();
		this->validated_file_proof = true;
		this->validated_file_proof_mutex.unlock();

		return omni_status;
	}

	bool FileRandomInspector::get_validated_file_proof() {
		this->validated_file_proof_mutex.lock();
		bool ret = this->validated_file_proof;
		this->validated_file_proof_mutex.unlock();
		return ret;
	}

	void FileRandomInspector::clear_validated_file_proof() {
		this->validated_file_proof_mutex.lock();
		this->validated_file_proof = false;
		this->validated_file_proof_mutex.unlock();
	}

	OmniStatus FileRandomInspector::validate_file(std::string cid) {
		OmniStatus omni_status = OmniStatus::OMNI_SUCCESS;

		std::shared_ptr<FileValidator> file_validator(new FileValidator());
		if (nullptr == file_validator) {
			return OmniStatus::OMNI_UNEXPECTED_ERROR;
		}

		omni_status = file_validator->validate_file(cid);
		if (OmniStatus::OMNI_SUCCESS != omni_status) {
			return omni_status;
		}

		return omni_status;
	}
}