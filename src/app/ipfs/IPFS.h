#pragma once
#include <string>
#include "omniStatus.h"
#include "IIPFS.h"

namespace omni {
	class IPFS : public IIPFS {
	public:
		static IPFS* get_instance();
		uint32_t get_block(const char* cid, std::shared_ptr<uint8_t> &data);
		OmniStatus del(const char* cid);
		bool is_online();

	private:
		IPFS();
		~IPFS();

		static IPFS* ipfs;
		std::shared_ptr<web::http::client::http_client> http_client;
	};
}