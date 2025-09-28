#include <cpprest/http_client.h>
#include "Attester.h"
#include "app/process/Process.h"
#include "app/log/Log.h"
#include "app/config/Config.h"
#include "enclave_u.h"

using namespace web::http::client;
using namespace utility;

namespace omni {
	Attester* Attester::attester = NULL;

	Attester::Attester() {
		std::string api_url = Config::get_instance()->get_api_url();
		try {
			string_t str16 = conversions::to_utf16string(api_url);
			web::uri uri(str16);
			inst_http_client = std::shared_ptr<http_client>(new http_client(uri));
		}
		catch (web::http::http_exception const& e) {
			Log::get_instance()->error("Attester contructing error: %s!\n", e.what());
		}
	}

	Attester::~Attester() {
		inst_http_client = nullptr;
	}

	/**
	* @decription: single instance class function
	* @return: Attester instance
	*/
	Attester* Attester::get_instance() {
		if (Attester::attester == NULL) {
			Attester::attester = new Attester();
		}

		return Attester::attester;
	}

	/**
	* @decription: enter network
	* @return: result
	*/
	OmniStatus Attester::enter_network() {
		// to be continued, there should be a process of attestation

		// call get report function in enclave
		OmniStatus omni_status = OmniStatus::OMNI_SUCCESS;
		sgx_status_t sgx_status = ecall_attester_enter_network(Process::get_instance()->get_eid(), &omni_status);
		if (SGX_SUCCESS != sgx_status) {
			return OmniStatus::OMNI_UNEXPECTED_ERROR;
		}

		if (OmniStatus::OMNI_SUCCESS != omni_status) {
			return omni_status;
		}

		return omni_status;
	}

	/**
	* @decription: send register message to network
	* @return: result
	*/
	OmniStatus Attester::send_register_message(std::string register_info) {
		Log::get_instance()->debug("Send register message: %s\n", register_info.c_str());
		OmniStatus omni_status = OmniStatus::OMNI_SUCCESS;

		std::string request_uri = std::string("/register_miner");

		web::http::http_request req_msg;
		req_msg.set_method(web::http::methods::POST);
		req_msg.set_request_uri(conversions::to_utf16string(request_uri));

		// set body
		req_msg.set_body(register_info);

		auto responseTask = this->inst_http_client->request(req_msg);

		try {
			if (200 != responseTask.get().status_code()) {
				Log::get_instance()->error("Send register message failed!\n");

				return OmniStatus::OMNI_ATTESTER_SEND_REGISTER_MESSAGE_FAILED;
			}

			auto const& v = responseTask.get().extract_json().get();
			if (0 != v.at(U("code")).as_integer()) {
				std::string err_msg = conversions::to_utf8string(v.at(U("message")).as_string());
				Log::get_instance()->error("Send register message failed with message: %s\n", err_msg.c_str());
				return OmniStatus::OMNI_ATTESTER_SEND_REGISTER_MESSAGE_FAILED;
			}

			return OmniStatus::OMNI_SUCCESS;
		}
		catch (web::http::http_exception const& e) {
			Log::get_instance()->error("GetSend register message exception: %s!\n", e.what());

			return OmniStatus::OMNI_ATTESTER_SEND_REGISTER_MESSAGE_FAILED;
		}

		return omni_status;
	}
}