#pragma once

#include <mutex>
#include <string>

namespace omni {
	class Log {
	public:
		~Log();
		static Log* log;
		static Log* get_instance();
		void error(const char* format, ...);
		void warn(const char* format, ...);
		void info(const char* format, ...);
		void debug(const char* format, ...);
		
	private:
		void base_log(std::string logStr, std::string tag);
		std::shared_ptr<char> log_buf;
		static std::mutex log_mutex;
		Log();
	};
}	// namespace omni