#pragma once
#include <string>

#include "OmniStatus.h"

namespace omni {
	class Config {
	public:
		static Config* get_instance();
		std::string get_file_path();
		void set_file_path(const char* path);
		std::string get_profit_address();
		void set_profit_address(const char* profit_address);
		std::string get_plot_path();

	private:
		Config() {

		}

		static Config* config;
		std::string file_path;
		std::string plot_path;
		std::string profit_address;
	};
}