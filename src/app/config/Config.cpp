#include <fstream>
#include <json/CJsonObject.hpp>
#include "Config.h"
#include "app/utils/Utils.h"
#include "app/log/Log.h"

namespace omni {
	Config* Config::config = NULL;

	/**
	* @decription: Single instance class function
	* @return: Config instance
	*/

	Config* Config::get_instance() {
		if (Config::config == NULL) {
			Config::config = new Config();
		}

		return Config::config;
	}

	bool Config::initialize(std::string path) {
		bool ret = true;
		std::ifstream fin;
		if (path.empty()) {
			fin.open("C://George/storage_service/test/unit/out/build/x64-Debug/config.json", std::ios::in | std::ios::binary);
		}
		else {
			fin.open(path);
		}

		if (!fin) {
			Log::get_instance()->error("open config file failed!\n");
			return false;
		}

		// get length of file:
		fin.seekg(0, fin.end);
		size_t length = fin.tellg();
		fin.seekg(0, fin.beg);

		std::shared_ptr<uint8_t> buffer = Utils::wrap_malloc(length);

		// read data as a block:
		fin.read((char*)buffer.get(), length);

		if (fin) {
			Log::get_instance()->info("read config file successfully\n");

			neb::CJsonObject config_json;
			if (!config_json.Parse(std::string((char*)buffer.get(), length))) {
				Log::get_instance()->info("parse config file failed\n");
				ret = false;
			}
			else {
				this->base_path = config_json("base_path");
				this->file_path = this->base_path + "/file";
				this->plot_path = this->base_path + "/plot";
				this->ipfs_url = config_json("ipfs_url");
				this->api_url = config_json("api_url");
				this->profit_address = config_json("profit_address");
			}
		}
		else {
			ret = false;
			Log::get_instance()->info("read config file failed\n");
		}
		fin.close();

		return ret;
	}

	std::string Config::get_file_path() {
		return this->file_path;
	}

	std::string Config::get_plot_path() {
		return this->plot_path;
	}

	std::string Config::get_ipfs_url() {
		return this->ipfs_url;
	}

	std::string Config::get_api_url() {
		return this->api_url;
	}

	std::string Config::get_profit_address() {
		return this->profit_address;
	}
}