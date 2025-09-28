#include <cpprest/http_client.h>
#include "Reporter.h"
#include "app/utils/Utils.h"
#include "app/config/Config.h"
#include "app/log/Log.h"
#include "enclave_u.h"
#include "app/process/Process.h"
#include "Parameter.h"

using namespace web::http::client;
using namespace utility;

namespace omni {
	Reporter* Reporter::reporter = NULL;

	Reporter::Reporter() {
		std::string api_url = Config::get_instance()->get_api_url();
		try {
			string_t str16 = conversions::to_utf16string(api_url);
			web::uri uri(str16);
			inst_http_client = std::shared_ptr<http_client>(new http_client(uri));
		}
		catch (web::http::http_exception const& e) {
			Log::get_instance()->error("Reporter contructing error: %s!\n", e.what());
		}
	}

	/**
	* @decription: Single instance class function
	* @return: Config instance
	*/
	Reporter* Reporter::get_instance() {
		if (Reporter::reporter == NULL) {
			Reporter::reporter = new Reporter();
		}

		return Reporter::reporter;
	}

	void report_loop() {
		int64_t target_report_time = 0;
		OmniStatus omni_status = OmniStatus::OMNI_SUCCESS;

		// init 
		/*target_report_time = Utils::get_system_time() + REPORTER_INTERVAL;*/
		target_report_time = Utils::get_system_time() + 30;

		while (true) {
			int64_t cur_time = Utils::get_system_time();
			if (cur_time >= target_report_time) {
				// report proof
				sgx_status_t sgx_status = ecall_reporter_send_storage_proof(Process::get_instance()->get_eid(), &omni_status, cur_time);
				if (SGX_SUCCESS != sgx_status) {
					Log::get_instance()->error("Report task failed! SGX error code is: %#x\n", sgx_status);
				}

				if (OmniStatus::OMNI_SUCCESS != omni_status) {
					Log::get_instance()->error("Report task failed! Error code is: %d\n", omni_status);
				}

				//target_report_time = cur_time + REPORTER_INTERVAL;
			}

			Utils::sleep(30 * 1000);
		}
	}

	void Reporter::run() {
		this->report_task_ptr = std::make_shared<std::future<void>>(std::async(std::launch::async, report_loop));
	}

	OmniStatus Reporter::report_storage_proof(std::string proof) {
		Log::get_instance()->debug("Report storage proof: %s\n", proof.c_str());
		OmniStatus omni_status = OmniStatus::OMNI_SUCCESS;

		std::string request_uri = std::string("/update_storage_proof");

		web::http::http_request req_msg;
		req_msg.set_method(web::http::methods::POST);
		req_msg.set_request_uri(conversions::to_utf16string(request_uri));

		// set body
		req_msg.set_body(proof);

		auto responseTask = this->inst_http_client->request(req_msg);

		try {
			auto status_code = responseTask.get().status_code();
			if (200 != status_code) {
				Log::get_instance()->error("Report storage proof failed! Status code is %d\n", status_code);

				return OmniStatus::OMNI_REPORTER_SEND_PROOF_FAILED;
			}

			auto const& v = responseTask.get().extract_json().get();
			if (0 != v.at(U("code")).as_integer()) {
				std::string err_msg = conversions::to_utf8string(v.at(U("message")).as_string());
				Log::get_instance()->error("Report storage proof failed with message: %s\n", err_msg.c_str());
				return OmniStatus::OMNI_REPORTER_SEND_PROOF_FAILED;
			}

			return OmniStatus::OMNI_SUCCESS;
		}
		catch (web::http::http_exception const& e) {
			Log::get_instance()->error("Report storage proof exception: %s!\n", e.what());

			return OmniStatus::OMNI_REPORTER_SEND_PROOF_FAILED;
		}

		return omni_status;
	}
}