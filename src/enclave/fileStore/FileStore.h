#pragma once
#include "OmniStatus.h"

namespace omni {
	class FileStore {
	public:
		static FileStore* get_instance();
		OmniStatus add_file(const char* cid);
		OmniStatus delete_file(const char* cid);

	private:
		FileStore() {

		}
		OmniStatus check_file_able_to_store(const char* cid);

		static FileStore* file_store;
	};
}