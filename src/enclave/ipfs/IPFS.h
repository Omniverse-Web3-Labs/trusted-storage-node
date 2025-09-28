#pragma once
#include <vector>

#include "OmniStatus.h"

namespace omni {
	class IPFS {
	public:
		static IPFS* get_instance();
		static OmniStatus get_hashs_from_block(const uint8_t* block_data, size_t block_size, std::vector<std::shared_ptr<uint8_t>>& hashs);
		OmniStatus get_block(const char* cid, std::shared_ptr<uint8_t> &data, uint32_t* data_size);
		OmniStatus del(const char* cid);
		bool is_online();

	private:
		IPFS() {

		}

		static IPFS* ipfs;
	};
}