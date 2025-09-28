#pragma once
#include <string>
#include <cpprest/http_client.h>
#include "omniStatus.h"
#include "app/config/Config.h"
#include "app/log/Log.h"

namespace omni {
	class IIPFS {
	public:
		virtual uint32_t get_block(const char* cid, std::shared_ptr<uint8_t>& data) = 0;
		virtual OmniStatus del(const char* cid) = 0;
		virtual bool is_online() = 0;
	};
}