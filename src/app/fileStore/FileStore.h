#pragma once
#include <string>
#include "omniStatus.h"

namespace omni {
	class FileStore {
	public:
		static FileStore* get_instance();
		OmniStatus store_file(std::string cid);
		OmniStatus delete_file(std::string cid);

	private:
		FileStore() {

		}

		static FileStore* file_store;
	};
}