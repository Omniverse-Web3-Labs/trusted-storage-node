#pragma once
#include <string>
#include <algorithm>

#include "OmniStatus.h"
#include "metadata/IMetadata.h"

namespace omni {
	class FileValidator {
	public:
		FileValidator() {};
		OmniStatus validate_file(std::string cid);
		OmniStatus validate_chunk(std::string cid, std::string chunk_hash);
		OmniStatus validate_block(uint8_t* block_data, uint32_t block_size);
		void set_metadata(IMetadata* m) {
			metadata = m;
		};

	private:
		OmniStatus validate_chunk_info_merkle_tree(std::string hash, neb::CJsonObject &tree);
		IMetadata* metadata = NULL;
	};
}