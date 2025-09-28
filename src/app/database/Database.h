#pragma once
#include <string>
#include "leveldb/db.h"
#include "OmniStatus.h"

namespace omni {
	class Database {
	public:
		~Database();
		static Database* get_instance();
		OmniStatus put(std::string key, std::string value);
		OmniStatus get(std::string key, std::string &value);
		OmniStatus del(std::string key);

	private:
		static Database* database;
		static leveldb::DB* db;
		leveldb::WriteOptions write_options;

		Database();
	};
}	// namespace omni