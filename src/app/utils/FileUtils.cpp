#include <filesystem>
#include <fstream>
#include <cstring>
#include "FileUtils.h"
#include "app/log/Log.h"
#include "app/utils/Utils.h"

namespace omni {
	FileUtils* FileUtils::file_utils = NULL;

	/**
	* @decription: single instance class function
	* @return: FileUtils instance
	*/
	FileUtils* FileUtils::get_instance() {
		if (FileUtils::file_utils == NULL) {
			FileUtils::file_utils = new FileUtils();
		}

		return FileUtils::file_utils;
	}

	bool FileUtils::remove_directory(std::string path) {
		bool ret = true;

		std::filesystem::path str(path);
		if (!std::filesystem::exists(str)) {
			Log::get_instance()->warn("directory to be removed is not existed:%s\n", path.c_str());
		}
		uintmax_t count = std::filesystem::remove_all(str);
		if (count <= 0) {
			Log::get_instance()->warn("remove directory %s failed!\n", path.c_str());
			ret = false;
		}

		return ret;
	}

	bool FileUtils::remove_file(std::string path) {
		bool ret = true;

		std::filesystem::path str(path);
		if (!std::filesystem::exists(str)) {
			Log::get_instance()->warn("remove file %s failed! File not exists!\n", path.c_str());
			return false;
		}
		ret = std::filesystem::remove(str);
		if (!ret) {
			Log::get_instance()->warn("remove file %s failed!\n", path.c_str());
		}

		return ret;
	}

	bool FileUtils::create_directory(std::string path) {
		bool ret = true;
		std::filesystem::path str(path);
		if (!std::filesystem::exists(str)) {
			ret = create_directories(str);
			if (!ret) {
				Log::get_instance()->warn("Create directory %s failed!\n", path.c_str());
			}
		}
		return ret;
	}

	bool FileUtils::write_file(std::string path, uint8_t* data, size_t data_size) {
		bool ret = true;
		std::fstream fs;
		fs.open(path, std::ios::out | std::ios::trunc | std::ios::binary);
		if (!fs) {
			Log::get_instance()->warn("Write file %s failed! Encounter a problem when opening file!\n", path.c_str());
			return false;
		}
		fs.write((char*)data, data_size);
		return ret;
	}

	bool FileUtils::get_file(std::string path, std::shared_ptr<uint8_t>& data, uint32_t* data_size) {
		bool ret = true;
		std::fstream fin;
		fin.open(path, std::ios::in | std::ios::binary);
		if (!fin) {
			Log::get_instance()->warn("Get file %s failed! Encounter a problem when opening file!\n", path.c_str());
			return false;
		}
		
		// get length of file:
		fin.seekg(0, fin.end);
		size_t length = fin.tellg();
		fin.seekg(0, fin.beg);

		if (length > UINT32_MAX) {
			Log::get_instance()->error("File is too large to read!\n");
			return false;
		}

		data = Utils::wrap_malloc(length);
		if (!data) {
			Log::get_instance()->error("FileUtils get file %s failed!\n", path.c_str());
			return false;
		}

		// read data as a block:
		fin.read((char*)data.get(), length);

		if (fin) {
			Log::get_instance()->info("read file successfully!\n");
			
			*data_size = (uint32_t)length;
		}
		else {
			ret = false;
			Log::get_instance()->info("read file failed!\n");
		}
		fin.close();

		return ret;
	}

	bool FileUtils::rename(std::string old_path, std::string new_path) {
		bool ret = true;

		std::filesystem::path str(old_path);
		if (!std::filesystem::exists(str)) {
			Log::get_instance()->warn("rename file %s failed! File not exists!\n", old_path.c_str());
			return false;
		}

		str = new_path;
		if (std::filesystem::exists(str)) {
			Log::get_instance()->warn("rename file %s failed! File not exists!\n", new_path.c_str());
			return false;
		}

		try {
			std::filesystem::rename(old_path, new_path);
		}
		catch(std::exception e) {
			Log::get_instance()->warn("rename file %s failed with message %s!\n", old_path.c_str(), e.what());
			return false;
		}

		return ret;
	}
}