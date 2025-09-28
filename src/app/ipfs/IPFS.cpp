#include <cpprest/http_client.h>
#include "IPFS.h"
#include "app/config/Config.h"
#include "app/log/Log.h"
#include "app/utils/Utils.h"

namespace omni {
	const std::string block_get_timeout = "1s";
	const std::string cat_timeout = "6s";
	const std::string add_timeout = "600s";

	IPFS* IPFS::ipfs = NULL;

	IPFS::IPFS() {
		std::string ipfs_url = Config::get_instance()->get_ipfs_url();
		try {
			utility::string_t str16 = utility::conversions::to_utf16string(ipfs_url);
			web::uri uri(str16);
			http_client = std::shared_ptr<web::http::client::http_client>(new web::http::client::http_client(uri));
		}
		catch (web::http::http_exception const& e) {
			Log::get_instance()->error("IPFS contructing error: %s!\n", e.what());
		}
	}

	IPFS::~IPFS() {
		this->http_client = nullptr;
	}

	/**
	* @decription: single instance class function
	* @return: IPFS instance
	*/

	IPFS* IPFS::get_instance() {
		if (IPFS::ipfs == NULL) {
			IPFS::ipfs = new IPFS();
		}

		return IPFS::ipfs;
	}

	/**
	 * @description: test if there is usable IPFS
	 * @return: Test result
	 */
	bool IPFS::is_online()
	{
		std::string request_uri = std::string("/version");

		web::http::http_request req_msg;
		req_msg.set_method(web::http::methods::POST);
		req_msg.set_request_uri(utility::conversions::to_utf16string(request_uri));
		auto responseTask = this->http_client->request(req_msg);

		try {
			if (200 != responseTask.get().status_code()) {
				Log::get_instance()->error("Get IPFS version failed!\n");

				return false;
			}

			return true;
		}
		catch (web::http::http_exception const& e) {
			Log::get_instance()->error("Get IPFS version exception: %s!\n", e.what());

			return false;
		}
	}

	/**
	* @decription: get block of cid
	* @param cid: cid of block
	* @param data: data of block
	* @return: size of block
	* @producer
	*/
	uint32_t IPFS::get_block(const char* cid, std::shared_ptr<uint8_t> &data) {
		std::string request_uri = std::string("/block/get?arg=") + cid + "&timeout=" + block_get_timeout;

		web::http::http_request req_msg;
		req_msg.set_method(web::http::methods::POST);
		req_msg.set_request_uri(utility::conversions::to_utf16string(request_uri));
		auto responseTask = this->http_client->request(req_msg);

		try {
			if (200 != responseTask.get().status_code()) {
				Log::get_instance()->error("Get IPFS file block failed!\n");

				return 0;
			}

			auto const& v = responseTask.get().extract_vector().get();
			data = Utils::wrap_malloc(v.size());
			if (!data) {
				return 0;
			}
			memcpy(data.get(), &v[0], v.size());

			if (v.size() > UINT32_MAX) {
				Log::get_instance()->error("Block of IPFS is too large!\n");
				return 0;
			}

			return (uint32_t)v.size();
		}
		catch (web::http::http_exception const& e) {
			Log::get_instance()->error("Get IPFS file block exception: %s!\n", e.what());

			return 0;
		}
	}

	OmniStatus IPFS::del(const char* cid) {
		OmniStatus omni_status = OmniStatus::OMNI_SUCCESS;
		std::string request_uri = std::string("/pin/rm?arg=") + cid;

		web::http::http_request req_msg;
		req_msg.set_method(web::http::methods::POST);
		req_msg.set_request_uri(utility::conversions::to_utf16string(request_uri));
		auto responseTask = this->http_client->request(req_msg);

		try {
			if (200 != responseTask.get().status_code()) {
				Log::get_instance()->error("Delete IPFS file block failed!\n");

				return OmniStatus::OMNI_IPFS_DELETE_BLOCK_FAILED;
			}
		}
		catch (web::http::http_exception const& e) {
			Log::get_instance()->error("Delete IPFS file block exception: %s!\n", e.what());

			return OmniStatus::OMNI_IPFS_DELETE_BLOCK_FAILED;
		}
		return omni_status;
	}
}