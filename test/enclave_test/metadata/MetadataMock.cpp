#include "MetadataMock.h"
#include "enclave_t.h"

namespace omni {
	IMetadata* MetadataMock::metadata = NULL;

	/**
	* @decription: Single instance class function
	* @return: Config instance
	*/

	IMetadata* MetadataMock::get_instance() {
		if (MetadataMock::metadata == NULL) {
			MetadataMock::metadata = new MetadataMock();
		}

		return MetadataMock::metadata;
	}

	MetadataMock::~MetadataMock() {
		for (std::map<std::string, StoredFile*>::iterator it = this->stored_files.begin(); it != this->stored_files.end(); it++) {
			delete it->second;
		}
		this->stored_files.clear();
	}

	OmniStatus MetadataMock::initialize() {
		OmniStatus omni_status;
		omni_status = this->restore_metadata();
		if (OmniStatus::OMNI_SUCCESS == omni_status) {
			return omni_status;
		}
		return omni_status;
	}

	OmniStatus MetadataMock::restore_metadata() {
		OmniStatus omni_status = OmniStatus::OMNI_FAIL;
		sgx_status_t sgx_status = SGX_SUCCESS;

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
		uint8_t* p_prikey = CryptoUtils::hex_string_to_bytes(prikey_str.c_str(), prikey_str.size());
		memcpy(&this->priv_key, p_prikey, sizeof(this->priv_key));
		free(p_prikey);

		// restore pubkey
		std::string pubkey_str = meta_json(METADATA_PUBKEY);
		uint8_t* p_pubkey = CryptoUtils::hex_string_to_bytes(pubkey_str.c_str(), pubkey_str.size());
		memcpy(&this->pub_key, p_pubkey, sizeof(this->pub_key));
		free(p_pubkey);

		// restore profit address
		this->profit_address = meta_json(METADATA_PROFIT_ADDRESS);

		// restore plot files

		// restore stored files
		for (int i = 0; i < meta_json[METADATA_FILES].GetArraySize(); i++) {
			this->add_stored_file(meta_json[METADATA_FILES][i]);
		}

		return omni_status;
	}

	OmniStatus MetadataMock::create_metadata() {
		OmniStatus omni_status = OmniStatus::OMNI_SUCCESS;

		this->stored_files.clear();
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

	OmniStatus MetadataMock::generate_keypair() {
		if (!CryptoUtils::generate_keypairs(this->priv_key, this->pub_key)) {
			return OmniStatus::OMNI_METADATA_GENERATE_KEYPAIR_FAILED;
		}

		return OmniStatus::OMNI_SUCCESS;
	}

	OmniStatus MetadataMock::store_metadata() {
		OmniStatus omni_status = OmniStatus::OMNI_FAIL;

		neb::CJsonObject meta_json;

		// add pubkey
		std::string hex_str_pubkey = CryptoUtils::hexstring_safe(&(this->pub_key), sizeof(this->pub_key));
		meta_json.Add(METADATA_PUBKEY, hex_str_pubkey);

		// add prikey
		std::string hex_str_prikey = CryptoUtils::hexstring_safe(&(this->priv_key), sizeof(this->priv_key));
		meta_json.Add(METADATA_PRIKEY, hex_str_prikey);

		// add profit address
		meta_json.Add(METADATA_PROFIT_ADDRESS, this->profit_address);

		// add plot files

		// add stored files
		meta_json.AddEmptySubArray(METADATA_FILES);
		for (std::map<std::string, StoredFile*>::iterator it = this->stored_files.begin(); it != this->stored_files.end(); it++) {
			StoredFile* stored_file = it->second;
			neb::CJsonObject json = stored_file->get_json();
			meta_json[METADATA_FILES].Add(json);
		}

		// seal and serialization
		std::string store_str = meta_json.ToString();

		sgx_sealed_data_t* p_sealed_data = NULL;
		size_t sealed_data_size = 0;
		omni_status = Utils::seal_data_mrsigner((uint8_t*)store_str.c_str(), store_str.size(), &p_sealed_data, &sealed_data_size);
		if (OmniStatus::OMNI_SUCCESS != omni_status) {
			return omni_status;
		}
		std::string value((char*)p_sealed_data, sealed_data_size);
		omni_status = Database::get_instance()->put(METADATA_DB_KEY, value);

		if (NULL != p_sealed_data) {
			free(p_sealed_data);
		}

		if (OmniStatus::OMNI_SUCCESS != omni_status) {
			return omni_status;
		}

		return omni_status;
	}

	OmniStatus MetadataMock::add_stored_file(const neb::CJsonObject& file_json) {
		OmniStatus omni_status = OmniStatus::OMNI_SUCCESS;

		StoredFile* stored_file = NULL;
		omni_status = StoredFile::create_stored_file(file_json, &stored_file);
		if (OmniStatus::OMNI_SUCCESS != omni_status) {
			return omni_status;
		}
		this->stored_files[stored_file->get_cid()] = stored_file;

		return omni_status;
	}

	bool MetadataMock::file_exist(std::string cid) {
		return (this->stored_files.find(cid) != this->stored_files.end());
	}

	StoredFile* MetadataMock::get_stored_file(std::string cid) {
		if (!file_exist(cid)) {
			return NULL;
		}
		return this->stored_files[cid];
	}

	OmniStatus MetadataMock::del_stored_file(std::string cid) {
		OmniStatus omni_status = OmniStatus::OMNI_SUCCESS;

		/*StoredFile* stored_file = this->stored_files[cid];
		if (!stored_file) {
			return OmniStatus::OMNI_STORAGE_FILE_NOT_EXIST;
		}

		delete stored_file;

		this->stored_files.erase(cid);*/

		return omni_status;
	}

	size_t MetadataMock::get_stored_file_size() {
		return this->stored_files.size();
	}

	std::vector<std::string> MetadataMock::get_stored_files_cids() {
		std::vector<std::string> files_cids;

		for (std::map<std::string, StoredFile*>::iterator it = this->stored_files.begin(); it != this->stored_files.end(); it++) {
			files_cids.push_back(it->first);
		}

		return files_cids;
	}
}