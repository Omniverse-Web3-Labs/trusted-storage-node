#pragma once
#include <string>

namespace omni {
	class Config {
	public:
		static Config* get_instance();
		bool initialize(std::string path = "");
		std::string get_file_path();
		std::string get_plot_path();
		std::string get_ipfs_url();
		std::string get_api_url();
		std::string get_profit_address();

	private:
		Config() {

		}

		static Config* config;
		std::string base_path;
		std::string file_path;
		std::string plot_path;
		std::string ipfs_url;
		std::string api_url;
		std::string profit_address;
	};
}