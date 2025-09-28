#pragma once
#include <string>

namespace omni {
	class DiskUtils {
	public:
		static uint64_t get_total_space_of_dir(std::string path);
		static uint64_t get_free_space_of_dir(std::string path);
	};
}