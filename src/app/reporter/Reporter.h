#pragma once
#include <string>
#include <future>
#include "omniStatus.h"

class web::http::client::http_client;

namespace omni {
	class Reporter {
	public:
		static Reporter* get_instance();
		void run();
		OmniStatus report_storage_proof(std::string proof);

	private:
		Reporter();

		static Reporter* reporter;
		std::shared_ptr<web::http::client::http_client> inst_http_client;	// instance of http client
		std::shared_ptr<std::future<void>> report_task_ptr;
	};
}