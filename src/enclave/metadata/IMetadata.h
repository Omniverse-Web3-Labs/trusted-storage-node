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
#include "StoredFile.h"

#include <sgx_tkey_exchange.h>

namespace omni {
	class IMetadata {
	public:
		virtual OmniStatus initialize() = 0;
		virtual bool file_exist(std::string cid) = 0;
		virtual StoredFile* get_file_stored(std::string cid) = 0;
		virtual size_t get_stored_file_size() = 0;
		virtual std::vector<std::string> get_cids_of_files_stored() = 0;

	private:
		virtual OmniStatus restore_metadata() = 0;
		virtual OmniStatus create_metadata() = 0;
		virtual OmniStatus generate_keypair() = 0;
		virtual OmniStatus store_metadata() = 0;
	};
}