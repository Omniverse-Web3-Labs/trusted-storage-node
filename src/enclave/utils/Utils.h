#pragma once
#include <memory>

#include "OmniStatus.h"

namespace omni {
	class Utils {
	public:
		static OmniStatus seal_data_mrsigner(const uint8_t* src, uint32_t src_size, std::shared_ptr<uint8_t> &sealed_data, uint32_t* sealed_data_size);
		static std::shared_ptr<uint8_t> enc_malloc(size_t sz);
		static void sleep(uint32_t ms);
	};
}