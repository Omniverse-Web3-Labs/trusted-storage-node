#include "FileStore.h"
#include "enclave_t.h"
#include "DataSeal.h"
#include "enclave/metadata/Metadata.h"
#include "enclave/ipfs/IPFS.h"
#include "enclave/utils/FileUtils.h"
#include "enclave/config/Config.h"
#include "Resource.h"

namespace omni {
	FileStore* FileStore::file_store = NULL;

	/**
	* @decription: single instance class function
	* @return: FileStore instance
	*/

	FileStore* FileStore::get_instance() {
		if (FileStore::file_store == NULL) {
			FileStore::file_store = new FileStore();
		}

		return FileStore::file_store;
	}

	/**
	* @description: store file according to cid and return MerkleTree
	* @param cid: pointer to ipfs content id
	* @return: omni status
	*/
	OmniStatus FileStore::add_file(const char* cid) {
		Log::get_instance()->info("File store add file: %s\n", cid);
		OmniStatus omni_status = OmniStatus::OMNI_SUCCESS;

		// check file is already stored
		omni_status = check_file_able_to_store(cid);
		if (OmniStatus::OMNI_SUCCESS != omni_status) {
			return omni_status;
		}

		// seal file
		size_t sealed_size = 0;
		size_t origin_size = 0;
		size_t block_num = 0;

		std::shared_ptr<DataSeal> data_seal(new DataSeal());
		omni_status = data_seal->deal_file(cid);
		if (OmniStatus::OMNI_SUCCESS != omni_status) {
			this->delete_file(cid);
			return omni_status;
		}

		// save chunk info to db
		omni_status = Database::get_instance()->put(cid, data_seal->get_file_json().ToString());
		if (OmniStatus::OMNI_SUCCESS != omni_status) {
			return omni_status;
		}

		// add file to metadata
		neb::CJsonObject file_json;
		file_json.Add(FILESTORE_CID, data_seal->get_root_cid());
		file_json.Add(FILESTORE_ROOT_HASH, data_seal->get_root_hash());
		file_json.Add(FILESTORE_ORIGIN_SIZE, data_seal->get_origin_size());
		file_json.Add(FILESTORE_SEALED_SIZE, data_seal->get_sealed_size());

		omni_status = Metadata::get_instance()->add_file(file_json);

		return omni_status;
	}

	OmniStatus FileStore::delete_file(const char* cid) {
		OmniStatus omni_status = OmniStatus::OMNI_SUCCESS;
		OmniStatus tmp_status = OmniStatus::OMNI_SUCCESS;

		if (!Metadata::get_instance()->file_exist(cid)) {
			return OmniStatus::OMNI_STORAGE_FILE_NOT_EXIST;
		}

		// delete ipfs data
		tmp_status = IPFS::get_instance()->del(cid);
		if (OmniStatus::OMNI_SUCCESS != tmp_status) {
			omni_status = OmniStatus::OMNI_STORAGE_DELETE_FILE_FAILED;
			Log::get_instance()->info("delete ipfs data failed: %s, status code: %d\n", cid, tmp_status);
		}

		// delete sealed data
		std::string sealed_file_directory = Config::get_instance()->get_file_path() + "/" + cid;
		tmp_status = FileUtils::remove_directory(sealed_file_directory);
		if (OmniStatus::OMNI_SUCCESS != tmp_status) {
			omni_status = OmniStatus::OMNI_STORAGE_DELETE_FILE_FAILED;
			Log::get_instance()->info("delete sealed file directory failed: %s, status code: %d\n", sealed_file_directory.c_str(), tmp_status);
		}

		// delete chunk list
		tmp_status = Database::get_instance()->del(cid);
		if (OmniStatus::OMNI_SUCCESS != tmp_status) {
			omni_status = OmniStatus::OMNI_STORAGE_DELETE_FILE_FAILED;
			Log::get_instance()->info("delete chunk list failed: %s, status code: %d\n", cid, tmp_status);
		}

		// delete file in metadata
		Metadata::get_instance()->delete_file(cid);

		return omni_status;
	}

	OmniStatus FileStore::check_file_able_to_store(const char* cid) {
		OmniStatus omni_status = OmniStatus::OMNI_SUCCESS;

		if (Metadata::get_instance()->file_exist(cid)) {
			return OmniStatus::OMNI_METADATA_FILE_STORED_EXIST;
		}

		if (Metadata::get_instance()->file_to_be_deleted_exist(cid)) {
			return OmniStatus::OMNI_METADATA_FILE_TO_BE_DELETED_EXIST;
		}

		return omni_status;
	}
}