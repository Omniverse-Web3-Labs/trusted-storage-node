#include <filesystem>
#include <fstream>
#include <Windows.h>
#include "Utils.h"
#include "app/log/Log.h"

namespace omni {
	/**
	* @decription: get system time
	* @return: system time in millisecond
	*/
	int64_t Utils::get_system_time() {
		time_t tt = time(NULL);
		return tt;
	}

	std::shared_ptr<uint8_t> Utils::wrap_malloc(size_t sz) {
		try {
			std::shared_ptr<uint8_t> ptr(new uint8_t[sz], [](uint8_t* p) {delete[] p; });
			return ptr;
		}
		catch (std::exception& e) {
			Log::get_instance()->error("Malloc failed! Error message is: %s\n", e.what());
		}
		return nullptr;
	}

	void Utils::sleep(uint32_t ms) {
		Sleep(ms);
	}
}