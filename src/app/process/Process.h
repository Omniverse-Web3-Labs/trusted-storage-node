#pragma once
#include <tchar.h>
#include <memory>
#include "sgx_urts.h"

class RestServer;

namespace omni {

	class Process {
	public:
		static Process* get_instance();
		bool initialize();
		int run();
		sgx_enclave_id_t get_eid();

		// need to be private
		bool initialize_config();
		bool initialize_enclave();
		bool initialize_metadata();
		bool initialize_plot();
		bool initialize_attester();


		void start_http_service();
		void start_validation_task();
		void start_report_task();

	private:
		Process();
		~Process();

		static Process* process;
		sgx_enclave_id_t   eid;
		std::shared_ptr<RestServer> http_server;
	};
}