#pragma once
#include <string>
#include <memory>
#include <CJsonObject.hpp>

#include "OmniStatus.h"

namespace omni {
	class DataSeal {
	public:
		DataSeal();
		OmniStatus deal_file(const char* cid);
		size_t get_origin_size();
		size_t get_sealed_size();
		std::string get_root_cid();
		std::string get_root_hash();
		neb::CJsonObject& get_file_json();

	private:
		OmniStatus deal_block(const char* cid);
		OmniStatus seal_chunk();
		OmniStatus compute_root_hash();

		std::string root_cid;
		std::string root_hash;
		std::shared_ptr<uint8_t> data_buffer;
		uint32_t data_buffer_offset = 0;
		uint32_t block_num_in_chunk = 0;
		size_t origin_size = 0;
		size_t sealed_size = 0;
		neb::CJsonObject file_json;
	};
}