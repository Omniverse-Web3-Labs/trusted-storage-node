#pragma once
#include <string>
#include "OmniStatus.h"

namespace omni {
	class Database {
	public:
		static Database* get_instance();
		OmniStatus put(std::string key, std::string value);
		OmniStatus get(std::string key, std::string &value);
		OmniStatus del(std::string key);

	private:
		Database() {

		}

		static Database* database;
	};
}