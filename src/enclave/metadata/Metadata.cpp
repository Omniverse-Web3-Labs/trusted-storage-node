#include <sgx_tkey_exchange.h>
#include "Metadata.h"
#include "sgx_tseal.h"
#include "enclave_t.h"
#include "Parameter.h"
#include "Resource.h"
#include "CJsonObject.hpp"
#include "enclave/utils/Utils.h"
#include "enclave/database/Database.h"
#include "enclave/log/Log.h"
#include "enclave/config/Config.h"
#include "StoredFile.h"
#include "enclave/utils/CryptoUtils.h"

namespace omni {
	Metadata* Metadata::metadata = NULL;

	/**
	* @decription: Single instance class function
	* @return: Config instance
	*/

	Metadata* Metadata::get_instance() {
		if (Metadata::metadata == NULL) {
			Metadata::metadata = new Metadata();
		}

		return Metadata::metadata;
	}

	Metadata::~Metadata() {
		for (std::map<std::string, StoredFile*>::iterator it = this->files_stored.begin(); it != this->files_stored.end(); it++) {
			delete it->second;
		}
		this->files_stored.clear();
	}

	secp256k1_public_t Metadata::get_public_key() {
		return this->pub_key;
	}

	secp256k1_private_t Metadata::get_private_key() {
		return this->priv_key;
	}

	std::string Metadata::get_profit_address() {
		return this->profit_address;
	}

	OmniStatus Metadata::initialize() {
		OmniStatus omni_status = this->restore_metadata();
		if (OmniStatus::OMNI_SUCCESS != omni_status) {
			Log::get_instance()->info("restore metadata failed!\n");
			omni_status = this->create_metadata();
			if (OmniStatus::OMNI_SUCCESS != omni_status) {
				Log::get_instance()->info("create metadata failed!\n");
			}
		}
		else {
			Log::get_instance()->info("Metadata restore successfully!\n");
		}
		return omni_status;
	}

	OmniStatus Metadata::restore_metadata() {
		OmniStatus omni_status = OmniStatus::OMNI_FAIL;
		sgx_status_t sgx_status = SGX_SUCCESS;

		this->files_plotted.clear();
		this->files_stored.clear();
		// unserialization and unseal
		std::string value;
		omni_status = Database::get_instance()->get(METADATA_DB_KEY, value);

		if (OmniStatus::OMNI_SUCCESS != omni_status) {
			return omni_status;
		}

		sgx_sealed_data_t* p_sealed_data = (sgx_sealed_data_t*)value.c_str();
		uint32_t unsealed_data_size = sgx_get_encrypt_txt_len(p_sealed_data);
		std::shared_ptr<uint8_t> p_unsealed_data = Utils::enc_malloc(unsealed_data_size);
		if (!p_unsealed_data) {
			Log::get_instance()->error("Metadata restore failed! Malloc failed!\n");
			return OmniStatus::OMNI_MALLOC_FAILED;
		}

		sgx_status = sgx_unseal_data(p_sealed_data, NULL, NULL, p_unsealed_data.get(), &unsealed_data_size);

		if (SGX_SUCCESS != sgx_status) {
			Log::get_instance()->error("Metadata restore failed! SGX error code is %#x!\n", sgx_status);
			return OmniStatus::OMNI_METADATA_UNSEAL_FAILED;
		}

		neb::CJsonObject meta_json;
		if (!meta_json.Parse(std::string((char*)p_unsealed_data.get(), unsealed_data_size))) {
			return OmniStatus::OMNI_METADATA_PARSE_DATA_FAILED;
		}

		// restore prikey
		std::string prikey_str = meta_json(METADATA_PRIKEY);
		std::shared_ptr<uint8_t> p_prikey = CryptoUtils::hex_string_to_bytes(prikey_str.c_str(), prikey_str.size());
		memcpy(&(this->priv_key.data), p_prikey.get(), sizeof(this->priv_key.data));

		// restore pubkey
		std::string pubkey_str = meta_json(METADATA_PUBKEY);
		std::shared_ptr<uint8_t> p_pubkey = CryptoUtils::hex_string_to_bytes(pubkey_str.c_str(), pubkey_str.size());
		memcpy(&(this->pub_key.data), p_pubkey.get(), sizeof(this->pub_key.data));

		// restore profit address
		this->profit_address = meta_json(METADATA_PROFIT_ADDRESS);

		// restore plot files
		for (int i = 0; i < meta_json[METADATA_PLOT].GetArraySize(); i++) {
			std::string file_name;
			meta_json[METADATA_PLOT].Get(i, file_name);
			std::shared_ptr<uint8_t> file_name_u = CryptoUtils::hex_string_to_bytes(file_name.c_str(), file_name.size());
			if (nullptr == file_name_u) {
				Log::get_instance()->debug("Metadata restore plot info failed!\n");
				return OmniStatus::OMNI_METADATA_RESTORE_PLOT_INFO_FAILED;
			}
			this->files_plotted.push_back(file_name_u);
		}
		Log::get_instance()->debug("Metadata restore plot size: %llu\n", meta_json[METADATA_PLOT].GetArraySize());

		// restore stored files
		for (int i = 0; i < meta_json[METADATA_FILES].GetArraySize(); i++) {
			StoredFile* stored_file = NULL;
			omni_status = StoredFile::create_stored_file(meta_json[METADATA_FILES][i], &stored_file);
			if (OmniStatus::OMNI_SUCCESS != omni_status) {
				return omni_status;
			}
			this->files_stored[stored_file->get_cid()] = stored_file;
			this->file_stored_size += stored_file->get_origin_size();
		}
		Log::get_instance()->debug("Metadata restore num of files: %d\n", meta_json[METADATA_FILES].GetArraySize());

		// restore files to be stored
		for (int i = 0; i < meta_json[METADATA_FILES_TO_BE_STORED].GetArraySize(); i++) {
			StoredFile* stored_file = NULL;
			omni_status = StoredFile::create_stored_file(meta_json[METADATA_FILES_TO_BE_STORED][i], &stored_file);
			if (OmniStatus::OMNI_SUCCESS != omni_status) {
				return omni_status;
			}
			this->files_to_be_stored[stored_file->get_cid()] = stored_file;
		}
		Log::get_instance()->debug("Metadata restore num of files to be stored: %d\n", meta_json[METADATA_FILES_TO_BE_STORED].GetArraySize());

		// restore files to be deleted
		for (int i = 0; i < meta_json[METADATA_FILES_TO_BE_DELETED].GetArraySize(); i++) {
			StoredFile* stored_file = NULL;
			omni_status = StoredFile::create_stored_file(meta_json[METADATA_FILES_TO_BE_DELETED][i], &stored_file);
			if (OmniStatus::OMNI_SUCCESS != omni_status) {
				return omni_status;
			}
			this->files_to_be_deleted[stored_file->get_cid()] = stored_file;
		}
		Log::get_instance()->debug("Metadata restore num of files to be deleted: %d\n", meta_json[METADATA_FILES_TO_BE_DELETED].GetArraySize());

		return omni_status;
	}

	OmniStatus Metadata::create_metadata() {
		OmniStatus omni_status = OmniStatus::OMNI_SUCCESS;

		this->files_stored.clear();
		this->files_plotted.clear();
		// generate keypair
		omni_status = this->generate_keypair();
		if (OmniStatus::OMNI_SUCCESS != omni_status) {
			// write log
			return omni_status;
		}
		Log::get_instance()->info("generate keypair successfully!\n");

		// get profit address
		this->profit_address = Config::get_instance()->get_profit_address();

		return omni_status;
	}

	OmniStatus Metadata::generate_keypair() {
		if (!CryptoUtils::generate_keypairs(this->priv_key, this->pub_key)) {
			return OmniStatus::OMNI_METADATA_GENERATE_KEYPAIR_FAILED;
		}

		return OmniStatus::OMNI_SUCCESS;
	}

	OmniStatus Metadata::store_metadata() {
		OmniStatus omni_status = OmniStatus::OMNI_FAIL;

		neb::CJsonObject meta_json;

		// add pubkey
		std::string hex_str_pubkey = CryptoUtils::hexstring_safe(&(this->pub_key.data), sizeof(this->pub_key.data));
		meta_json.Add(METADATA_PUBKEY, hex_str_pubkey);

		// add prikey
		std::string hex_str_prikey = CryptoUtils::hexstring_safe(&(this->priv_key.data), sizeof(this->priv_key.data));
		meta_json.Add(METADATA_PRIKEY, hex_str_prikey);

		// add profit address
		meta_json.Add(METADATA_PROFIT_ADDRESS, this->profit_address);

		// add plot files
		meta_json.AddEmptySubArray(METADATA_PLOT);
		for (std::vector<std::shared_ptr<uint8_t>>::iterator it = this->files_plotted.begin(); it != this->files_plotted.end(); it++) {
			std::string file_name = CryptoUtils::hexstring_safe(it->get(), HASH_LENGTH);
			meta_json[METADATA_PLOT].Add(file_name);
		}
		Log::get_instance()->debug("Metadata plot size: %lluG\n", this->files_plotted.size());

		// add stored files
		meta_json.AddEmptySubArray(METADATA_FILES);
		for (std::map<std::string, StoredFile*>::iterator it = this->files_stored.begin(); it != this->files_stored.end(); it++) {
			StoredFile* stored_file = it->second;
			neb::CJsonObject json = stored_file->get_json();
			meta_json[METADATA_FILES].Add(json);
		}
		Log::get_instance()->debug("Metadata store file num: %d\n", this->files_stored.size());

		// add files to be stored
		meta_json.AddEmptySubArray(METADATA_FILES_TO_BE_STORED);
		for (std::map<std::string, StoredFile*>::iterator it = this->files_to_be_stored.begin(); it != this->files_to_be_stored.end(); it++) {
			StoredFile* stored_file = it->second;
			neb::CJsonObject json = stored_file->get_json();
			meta_json[METADATA_FILES_TO_BE_STORED].Add(json);
		}
		Log::get_instance()->debug("Metadata added file num: %d\n", this->files_to_be_stored.size());

		// add files to be deleted
		meta_json.AddEmptySubArray(METADATA_FILES_TO_BE_DELETED);
		for (std::map<std::string, StoredFile*>::iterator it = this->files_to_be_deleted.begin(); it != this->files_to_be_deleted.end(); it++) {
			StoredFile* stored_file = it->second;
			neb::CJsonObject json = stored_file->get_json();
			meta_json[METADATA_FILES_TO_BE_DELETED].Add(json);
		}
		Log::get_instance()->debug("Metadata deleted file num: %d\n", this->files_to_be_deleted.size());

		// seal and serialization
		std::string store_str = meta_json.ToString();

		std::shared_ptr<uint8_t> p_sealed_data;
		uint32_t sealed_data_size = 0;

		if (store_str.size() > UINT32_MAX) {
			Log::get_instance()->error("Metadata to be stored is too large!\n");
			return OmniStatus::OMNI_METADATA_TOO_LARGE_TO_STORE_FAILED;
		}
		omni_status = Utils::seal_data_mrsigner((uint8_t*)store_str.c_str(), (uint32_t)store_str.size(), p_sealed_data, &sealed_data_size);
		if (OmniStatus::OMNI_SUCCESS != omni_status) {
			return omni_status;
		}
		std::string value((char*)p_sealed_data.get(), sealed_data_size);
		omni_status = Database::get_instance()->put(METADATA_DB_KEY, value);

		if (OmniStatus::OMNI_SUCCESS != omni_status) {
			return omni_status;
		}

		return omni_status;
	}

	OmniStatus Metadata::add_file(const neb::CJsonObject& file_json) {
		OmniStatus omni_status = OmniStatus::OMNI_SUCCESS;

		StoredFile* stored_file = NULL;
		omni_status = StoredFile::create_stored_file(file_json, &stored_file);
		if (OmniStatus::OMNI_SUCCESS != omni_status) {
			return omni_status;
		}
		this->files_to_be_stored_mutex.lock();
		this->files_to_be_stored[stored_file->get_cid()] = stored_file;
		this->files_to_be_stored_mutex.unlock();

		return omni_status;
	}

	OmniStatus Metadata::delete_file(const std::string cid) {
		OmniStatus omni_status = OmniStatus::OMNI_SUCCESS;

		bool exist = file_exist(cid);
		if (exist) {
			StoredFile* stored_file = this->get_file_stored(cid);

			this->files_stored_mutex.lock();
			this->files_stored.erase(cid);
			this->files_stored_mutex.unlock();

			this->files_to_be_deleted_mutex.lock();
			this->files_to_be_deleted[cid] = stored_file;
			this->files_to_be_deleted_mutex.unlock();

			this->file_stored_size_mutex.lock();
			this->file_stored_size -= stored_file->get_origin_size();
			this->file_stored_size_mutex.unlock();
		}
		else {
			omni_status = OmniStatus::OMNI_METADATA_FILE_NOT_EXIST;
			Log::get_instance()->warn("File to be deleted not exist, cid is %s\n", cid.c_str());
		}

		return omni_status;
	}

	bool Metadata::file_exist(std::string cid) {
		this->files_stored_mutex.lock();
		bool ret = (this->files_stored.find(cid) != this->files_stored.end());
		this->files_stored_mutex.unlock();
		return ret;
	}

	bool Metadata::file_to_be_deleted_exist(std::string cid) {
		this->files_to_be_deleted_mutex.lock();
		bool ret = (this->files_to_be_deleted.find(cid) != this->files_to_be_deleted.end());
		this->files_to_be_deleted_mutex.unlock();
		return ret;
	}

	StoredFile* Metadata::get_file_stored(std::string cid) {
		if (!file_exist(cid)) {
			return NULL;
		}
		this->files_stored_mutex.lock();
		StoredFile* ret = this->files_stored[cid];
		this->files_stored_mutex.unlock();
		return ret;
	}

	StoredFile* Metadata::get_file_to_be_stored(std::string cid) {
		StoredFile* ret = NULL;
		this->files_to_be_stored_mutex.lock();
		if (this->files_to_be_stored.find(cid) != this->files_to_be_stored.end()) {
			ret = this->files_to_be_stored[cid];
		}
		this->files_to_be_stored_mutex.unlock();
		return ret;
	}

	StoredFile* Metadata::get_file_to_be_deleted(std::string cid) {
		StoredFile* ret = NULL;
		this->files_to_be_deleted_mutex.lock();
		if (this->files_to_be_deleted.find(cid) != this->files_to_be_deleted.end()) {
			ret = this->files_to_be_deleted[cid];
		}
		this->files_to_be_deleted_mutex.unlock();
		return NULL;
	}

	size_t Metadata::get_stored_file_size() {
		this->files_stored_mutex.lock();
		size_t ret = this->files_stored.size();
		this->files_stored_mutex.unlock();
		return ret;
	}

	std::vector<std::string> Metadata::get_cids_of_files_stored() {
		std::vector<std::string> files_cids;

		this->files_stored_mutex.lock();
		for (std::map<std::string, StoredFile*>::iterator it = this->files_stored.begin(); it != this->files_stored.end(); it++) {
			files_cids.push_back(it->first);
		}
		this->files_stored_mutex.unlock();

		return files_cids;
	}

	std::vector<std::string> Metadata::get_cids_of_files_to_be_stored() {
		std::vector<std::string> files_cids;

		this->files_to_be_stored_mutex.lock();
		for (std::map<std::string, StoredFile*>::iterator it = this->files_to_be_stored.begin(); it != this->files_to_be_stored.end(); it++) {
			files_cids.push_back(it->first);
		}
		this->files_to_be_stored_mutex.unlock();

		return files_cids;
	}

	std::vector<std::string> Metadata::get_cids_of_files_to_be_deleted() {
		std::vector<std::string> files_cids;

		this->files_to_be_deleted_mutex.lock();
		for (std::map<std::string, StoredFile*>::iterator it = this->files_to_be_deleted.begin(); it != this->files_to_be_deleted.end(); it++) {
			files_cids.push_back(it->first);
		}
		this->files_to_be_deleted_mutex.unlock();

		return files_cids;
	}

	void Metadata::deal_report_result(const std::vector<std::string> &cids_stored, const std::vector<std::string> &cids_deleted) {
		this->files_stored_mutex.lock();
		this->files_to_be_stored_mutex.lock();
		this->file_stored_size_mutex.lock();
		// add files
		for (std::vector<const std::string>::iterator it = cids_stored.begin(); it != cids_stored.end(); it++) {
			std::map<std::string, StoredFile*>::iterator it_stored = this->files_to_be_stored.find(*it);
			if (it_stored != this->files_to_be_stored.end()) {
				this->file_stored_size += it_stored->second->get_origin_size();
				this->files_stored[it_stored->first] = it_stored->second;
				this->files_to_be_stored.erase(it_stored);
			}
			else {
				Log::get_instance()->error("Failed to add file, cid is: %s\n", it->c_str());
			}
		}
		this->file_stored_size_mutex.lock();
		this->files_to_be_stored_mutex.unlock();
		this->files_stored_mutex.unlock();

		// delete files
		this->files_to_be_deleted_mutex.lock();
		for (std::vector<const std::string>::iterator it = cids_deleted.begin(); it != cids_deleted.end(); it++) {
			std::map<std::string, StoredFile*>::iterator it_deleted = this->files_to_be_deleted.find(*it);

			if (it_deleted != this->files_to_be_deleted.end()) {
				this->files_to_be_deleted.erase(it_deleted);
			}
			else {
				Log::get_instance()->error("Failed to delete file, cid is: %s\n", it->c_str());
			}
		}
		this->files_to_be_deleted_mutex.unlock();
	}

	uint64_t Metadata::get_file_stored_size() {
		this->file_stored_size_mutex.lock();
		uint64_t ret = this->file_stored_size;
		this->file_stored_size_mutex.unlock();
		return ret;
	}

	void Metadata::add_plot_file(std::shared_ptr<uint8_t> plot_file) {
		this->files_plotted_mutex.lock();
		this->files_plotted.push_back(plot_file);
		std::string plot_file_str = CryptoUtils::hexstring_safe(plot_file.get(), HASH_LENGTH);
		Log::get_instance()->info("Plot data: %s, %uG successfully\n", plot_file_str.c_str(), this->files_plotted.size());
		this->files_plotted_mutex.unlock();
	}

	size_t Metadata::get_plot_size() {
		this->files_plotted_mutex.lock();
		size_t ret = this->files_plotted.size();
		this->files_plotted_mutex.unlock();
		return ret;
	}

	std::shared_ptr<uint8_t> Metadata::get_plotted_file_by_index(size_t index) {
		std::shared_ptr<uint8_t> ret = nullptr;
		this->files_plotted_mutex.lock();
		if (this->files_plotted.size() > index) {
			ret = this->files_plotted[index];
		}
		this->files_plotted_mutex.unlock();
		return ret;
	}

	void Metadata::delete_plotted_file(size_t index) {
		this->files_plotted_mutex.lock();
		this->files_plotted.erase(this->files_plotted.begin() + index);
		this->files_plotted_mutex.unlock();
	}
}