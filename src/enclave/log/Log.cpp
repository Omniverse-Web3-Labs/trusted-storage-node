#include "Log.h"
#include "enclave_t.h"
#include "Parameter.h"

namespace omni {
	Log* Log::log = NULL;
	std::mutex Log::log_mutex;

    /**
     * @desination: single instance class function to get instance
     * @return: log instance
     */
	Log* Log::get_instance() {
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

	OmniStatus Log::error(const char* format, ...) {
		OmniStatus omni_status = OmniStatus::OMNI_SUCCESS;
		va_list va;
		va_start(va, format);
		log_mutex.lock();
		int n = vsnprintf(this->log_buf.get(), LOG_BUF_SIZE, format, va);
		va_end(va);
		std::string log_str(this->log_buf.get(), n);
		log_mutex.unlock();
		sgx_status_t sgx_status = ocall_log_error(log_str.c_str());
		if (SGX_SUCCESS != sgx_status) {
			return OmniStatus::OMNI_UNEXPECTED_ERROR;
		}
		return omni_status;
	}

	OmniStatus Log::warn(const char* format, ...) {
		OmniStatus omni_status = OmniStatus::OMNI_SUCCESS;
		va_list va;
		va_start(va, format);
		log_mutex.lock();
		int n = vsnprintf(this->log_buf.get(), LOG_BUF_SIZE, format, va);
		va_end(va);
		std::string log_str(this->log_buf.get(), n);
		log_mutex.unlock();
		sgx_status_t sgx_status = ocall_log_warn(log_str.c_str());
		if (SGX_SUCCESS != sgx_status) {
			return OmniStatus::OMNI_UNEXPECTED_ERROR;
		}
		return omni_status;
	}

	OmniStatus Log::info(const char* format, ...) {
		OmniStatus omni_status = OmniStatus::OMNI_SUCCESS;
		va_list va;
		va_start(va, format);
		log_mutex.lock();
		int n = vsnprintf(this->log_buf.get(), LOG_BUF_SIZE, format, va);
		va_end(va);
		std::string log_str(this->log_buf.get(), n);
		log_mutex.unlock();
		sgx_status_t sgx_status = ocall_log_info(log_str.c_str());
		if (SGX_SUCCESS != sgx_status) {
			return OmniStatus::OMNI_UNEXPECTED_ERROR;
		}
		return omni_status;
	}

	OmniStatus Log::debug(const char* format, ...) {
		OmniStatus omni_status = OmniStatus::OMNI_SUCCESS;
		va_list va;
		va_start(va, format);
		log_mutex.lock();
		int n = vsnprintf(this->log_buf.get(), LOG_BUF_SIZE, format, va);
		va_end(va);
		std::string log_str(this->log_buf.get(), n);
		log_mutex.unlock();
		sgx_status_t sgx_status = ocall_log_debug(log_str.c_str());
		if (SGX_SUCCESS != sgx_status) {
			return OmniStatus::OMNI_UNEXPECTED_ERROR;
		}
		return omni_status;
	}
}