#include <stdio.h>
#include <time.h>
#include <sys/timeb.h>
#include <stdarg.h>
#include "Log.h"
#include "app/include/Parameter.h"
#include "app/include/Resource.h"

namespace omni
{
    Log* Log::log = NULL;
    std::mutex Log::log_mutex;

    /**
     * @desination: single instance class function to get instance
     * @return: log instance
     */
    Log* Log::get_instance()
    {
        if (Log::log == NULL) {
            log_mutex.lock();
            if (Log::log == NULL) {
                Log::log = new Log();
            }
            log_mutex.unlock();
        }

        return Log::log;
    }

    Log::Log() {
        log_buf = std::shared_ptr<char>(new char[LOG_BUF_SIZE], [](char* p) {delete[] p; });
    }

    Log::~Log() {
        log_buf = nullptr;
    }

    /**
     * @description: print information
     * @param format -> data format
     */
    void Log::error(const char* format, ...)
    {
        va_list va;
        va_start(va, format);
        log_mutex.lock();
        int n = vsnprintf(this->log_buf.get(), LOG_BUF_SIZE, format, va);
        va_end(va);
        std::string log_str(this->log_buf.get(), n);
        log_mutex.unlock();
        this->base_log(log_str, LOG_ERR_TAG);
    }

    /**
     * @description: print information
     * @param format -> data format
     */
    void Log::warn(const char* format, ...)
    {
        va_list va;
        va_start(va, format);
        log_mutex.lock();
        int n = vsnprintf(this->log_buf.get(), LOG_BUF_SIZE, format, va);
        va_end(va);
        std::string log_str(this->log_buf.get(), n);
        log_mutex.unlock();
        this->base_log(log_str, LOG_WARN_TAG);
    }

    /**
     * @description: print information
     * @param format -> data format
     */
    void Log::info(const char* format, ...)
    {
        va_list va;
        va_start(va, format);
        log_mutex.lock();
        int n = vsnprintf(this->log_buf.get(), LOG_BUF_SIZE, format, va);
        va_end(va);
        std::string log_str(this->log_buf.get(), n);
        log_mutex.unlock();
        this->base_log(log_str, LOG_INFO_TAG);
    }

    /**
     * @description: print information
     * @param format -> data format
     */
    void Log::debug(const char* format, ...)
    {
        va_list va;
        va_start(va, format);
        log_mutex.lock();
        int n = vsnprintf(this->log_buf.get(), LOG_BUF_SIZE, format, va);
        va_end(va);
        std::string log_str(this->log_buf.get(), n);
        log_mutex.unlock();
        this->base_log(log_str, LOG_DEBUG_TAG);
    }

    /**
     * @description: print base data
     * @param log_str -> data for logging
     * @param tag -> log tag
     */
    void Log::base_log(std::string log_str, std::string tag)
    {
        //// Get timestamp
        //struct timeval cur_time;
        //gettimeofday(&cur_time, NULL);

        //int milli_sec = cur_time.tv_usec / 1000;

        timeb tb;
        ftime(&tb);
        char time_str[64]{ 0 };
        tm t;

        errno_t err = localtime_s(&t, &tb.time);
        if (0 == err) {
            if (strftime(time_str, sizeof(time_str), "%b %e %Y %T", &t) == 0)
            {
                time_str[0] = 0;
            }
        }

        printf("[%s.%03d] [%s] %s", time_str, tb.millitm, tag.c_str(), log_str.c_str());

        fflush(stdout);
    }

} // namespace omni
