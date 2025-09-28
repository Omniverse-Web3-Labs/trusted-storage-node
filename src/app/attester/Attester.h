#pragma once
#include <memory>
#include "OmniStatus.h"

namespace web {
	namespace http {
		namespace client {
			class http_client;
		}
	}
}

namespace omni {
	class Attester {
	public:
		static Attester* get_instance();


		OmniStatus enter_network();
		OmniStatus send_register_message(std::string register_info);

	private:
		Attester();
		~Attester();

		static Attester* attester;
		std::shared_ptr<web::http::client::http_client> inst_http_client; // instance of http client
	};
}