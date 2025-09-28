#pragma once
#include <string>

#include "OmniStatus.h"

namespace omni {
	class StoredFile {
	public:
		static OmniStatus create_stored_file(const neb::CJsonObject& file_json, StoredFile** stored_file);
		neb::CJsonObject get_json();
		std::string get_cid();
		std::string get_hash();
		size_t get_origin_size();
		size_t get_sealed_size();

	private:
		StoredFile();
		std::string cid;
		std::string hash;
		size_t origin_size;
		size_t sealed_size;
	};
}