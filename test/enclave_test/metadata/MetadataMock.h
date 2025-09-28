#pragma once
#include <string>
#include <vector>
#include <map>

#include "global.h"
#include "Parameter.h"
#include "OmniStatus.h"
#include "CJsonObject.hpp"
#include "enclave/utils/CryptoUtils.h"
#include "enclave/utils/Utils.h"
#include "enclave/database/Database.h"
#include "enclave/log/Log.h"
#include "enclave/metadata/StoredFile.h"
#include "enclave/metadata/IMetadata.h"
#include "enclave/config/Config.h"

#include <sgx_tkey_exchange.h>

namespace omni {
	class MetadataMock : public IMetadata {
	public:
		static IMetadata* get_instance();
		OmniStatus initialize();
		OmniStatus add_stored_file(const neb::CJsonObject& file_json);
		bool file_exist(std::string cid);
		StoredFile* get_stored_file(std::string cid);
		OmniStatus del_stored_file(std::string cid);
		size_t get_stored_file_size();
		std::vector<std::string> get_stored_files_cids();

	private:
		MetadataMock() {

		}
		~MetadataMock();
		OmniStatus restore_metadata();
		OmniStatus create_metadata();
		OmniStatus generate_keypair();
		OmniStatus store_metadata();

		std::string profit_address;	// used to receive mining reward and order reward
		sgx_ec256_private_t priv_key;	// used to sign report data
		sgx_ec256_public_t pub_key;	// used to verify report signature and used as machine id
		std::vector<uint8_t*> plot_files;	// store hash of plot data measured in G
		std::map<std::string, StoredFile*> stored_files;	// meaningful files needed by other users

		static IMetadata* metadata;
	};
}