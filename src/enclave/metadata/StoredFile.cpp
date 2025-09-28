#include <sgx_key_exchange.h>
#include <CJsonObject.hpp>
#include "StoredFile.h"
#include "utils/FileUtils.h"
#include "ipfs/IPFS.h"
#include "enclave_t.h"
#include "utils/Utils.h"
#include "utils/CryptoUtils.h"
#include "config/Config.h"
#include "Parameter.h"
#include "Resource.h"
#include "enclave/log/Log.h"

namespace omni {
	StoredFile::StoredFile() {
	}

	OmniStatus StoredFile::create_stored_file(const neb::CJsonObject& file_json, StoredFile** stored_file) {
		OmniStatus omni_status = OmniStatus::OMNI_SUCCESS;

		StoredFile* tmp = new StoredFile();

		if (NULL == tmp) {
			return OmniStatus::OMNI_UNEXPECTED_ERROR;
		}

		tmp->cid = file_json(FILESTORE_CID);
		tmp->hash = file_json(FILESTORE_ROOT_HASH);
		file_json.Get(FILESTORE_ORIGIN_SIZE, tmp->origin_size);
		file_json.Get(FILESTORE_SEALED_SIZE, tmp->sealed_size);
		*stored_file = tmp;

		return omni_status;
	}

	std::string StoredFile::get_cid() {
		return this->cid;
	}

	std::string StoredFile::get_hash() {
		return this->hash;
	}

	size_t StoredFile::get_origin_size() {
		return this->origin_size;
	}

	size_t StoredFile::get_sealed_size() {
		return this->sealed_size;
	}

	neb::CJsonObject StoredFile::get_json() {
		neb::CJsonObject json;
		json.Add(FILESTORE_CID, this->cid);
		json.Add(FILESTORE_ROOT_HASH, this->hash);
		json.Add(FILESTORE_ORIGIN_SIZE, this->origin_size);
		json.Add(FILESTORE_SEALED_SIZE, this->sealed_size);
		return json;
	}
}