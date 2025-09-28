#pragma once
#include <string>
#include "OmniStatus.h"

namespace omni {
	class FileUtils {
	public:
		static OmniStatus create_directory(std::string path);
		static OmniStatus remove_directory(std::string path);
		static OmniStatus remove_file(std::string path);
		static OmniStatus write_file(std::string path, uint8_t* data, size_t data_size);
		static OmniStatus get_file(std::string path, std::shared_ptr<uint8_t> &data, uint32_t* data_size);
		static OmniStatus rename(std::string old_path, std::string new_path);
	};
}