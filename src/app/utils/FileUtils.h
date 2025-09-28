#pragma once
#include <string>

namespace omni {
	class FileUtils {
	public:
		static FileUtils* get_instance();
		bool create_directory(std::string path);
		bool remove_directory(std::string path);
		bool get_file(std::string path, std::shared_ptr<uint8_t> &data, uint32_t* data_size);
		bool write_file(std::string path, uint8_t* data, size_t data_size);
		bool remove_file(std::string path);
		bool rename(std::string old_path, std::string new_path);

	private:
		FileUtils() {

		}

		static FileUtils* file_utils;
	};
}