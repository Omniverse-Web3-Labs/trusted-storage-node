#pragma once
#include <string>
#include <time.h>
#include <memory>

namespace omni {
	class Utils {
	public:
		static int64_t get_system_time();
		static std::shared_ptr<uint8_t> wrap_malloc(size_t sz);
		static void sleep(uint32_t ms);

	private:
		Utils() {

		}
	};
}