#pragma once
#include <string>
#include <memory>
#include <mutex>
#include "OmniStatus.h"

namespace omni {
	class Log {
	public:
		~Log();
		static Log* get_instance();
		OmniStatus error(const char* format, ...);
		OmniStatus warn(const char* format, ...);
		OmniStatus info(const char* format, ...);
		OmniStatus debug(const char* format, ...);

	private:
		Log();
		std::shared_ptr<char> log_buf;
		static Log* log;
		static std::mutex log_mutex;
	};
}