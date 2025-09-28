#include "Process.h"
#include "app/log/Log.h"
#include "app/config/Config.h"
#include "app/include/Resource.h"
#include "app/attester/Attester.h"
#include "app/validator/Validator.h"
#include "app/reporter/Reporter.h"
#include "app/http/RestServer.h"
#include "app/http/ReplyProcess.h"
#include "app/plot/Plot.h"
#include "app/utils/Utils.h"
#include "enclave_u.h"

namespace omni {
	Process* Process::process = NULL;

	Process::Process() {
		this->http_server = std::shared_ptr<RestServer>(new RestServer(U("http://192.168.1.81:7891/")));
	}

	Process::~Process() {
		this->http_server;
	}

	/**
	* @decription: single instance class function
	* @return: process instance
	*/

	Process* Process::get_instance() {
		if (Process::process == NULL) {
			Process::process = new Process();
		}

		return Process::process;
	}

	/**
	* @decription: get eid of enclave
	* @return: eid
	*/
	sgx_enclave_id_t Process::get_eid() {
		return this->eid;
	}

	/**
	* @decription: initialize process
	* @return: result
	*/
	bool Process::initialize() {
		// initialize config
		if (!this->initialize_config()) {
			Log::get_instance()->error("Initialize config failed!\n");
			return false;
		}

		// initialize enclave
		if (!this->initialize_enclave()) {
			Log::get_instance()->error("Initialize enclave failed!\n");
			return false;
		}

		// initialize metadata
		if (!this->initialize_metadata()) {
			Log::get_instance()->error("Initialize metadata failed!\n");
			return false;
		}

		// initialize plot
		if (!this->initialize_plot()) {
			Log::get_instance()->error("Initialize plot failed!\n");
			return false;
		}

		// initialize attester
		if (!this->initialize_attester()) {
			Log::get_instance()->error("Initialize attester failed!\n");
			return false;
		}

		return true;
	}

	/**
	* @decription: initialize config
	* @return: result
	*/
	bool Process::initialize_config() {
		Config* config = Config::get_instance();
		if (NULL == config) {
			Log::get_instance()->error("Get config single instance failed!\n");
			return false;
		}

		if (!config->initialize()) {
			return false;
		}

		return true;
	}

	/**
	* @decription: initialize enclave
	* @return: result
	*/
	bool Process::initialize_enclave() {
		// to be continued, there should be some detecting code for SGX

		Log::get_instance()->info("Initialize enclave...\n");
		// launch enclave
		sgx_launch_token_t token = { 0 };
		int updated = 0;
		sgx_status_t ret = sgx_create_enclave(ENCLAVE_FILE_PATH, SGX_DEBUG_FLAG, &token,
			&updated, &(this->eid), NULL);
		if (ret != SGX_SUCCESS) {
			printf("Initialize enclave failed! Error code is %#x.\n", ret);
			return false;
		}

		// initialize config info in enclave
		ret = ecall_config_set_profit_address(this->eid, Config::get_instance()->get_profit_address().c_str());
		if (ret != SGX_SUCCESS) {
			printf("Set profit address failed! Error code is %#x.\n", ret);
			return false;
		}

		ret = ecall_config_set_file_path(this->eid, Config::get_instance()->get_file_path().c_str());
		if (ret != SGX_SUCCESS) {
			printf("Set file path failed! Error code is %#x.\n", ret);
			return false;
		}

		return true;
	}

	/**
	* @decription: initialize metadata
	* @return: result
	*/
	bool Process::initialize_metadata() {
		OmniStatus omni_status = OmniStatus::OMNI_SUCCESS;
		sgx_status_t ret = ecall_metadata_initialize(this->get_eid(), &omni_status);
		if (SGX_SUCCESS != ret) {
			Log::get_instance()->info("initialize metadata failed! SGX error code is %#x\n", ret);
			return false;
		}

		if (OmniStatus::OMNI_SUCCESS != omni_status) {
			Log::get_instance()->info("initialize metadata failed!\n");
			return false;
		}

		return true;
	}

	/**
	* @decription: initialize plot
	* @return: result
	*/
	bool Process::initialize_plot() {
		OmniStatus omni_status = OmniStatus::OMNI_SUCCESS;
		omni_status = Plot::get_instance()->restore_remaining_task();

		if (OmniStatus::OMNI_SUCCESS != omni_status) {
			Log::get_instance()->info("initialize plot failed!\n");
			return false;
		}

		return true;
	}

	/**
	* @decription: initialize attester
	* @return: result
	*/
	bool Process::initialize_attester() {
		Attester* attester = Attester::get_instance();
		if (NULL == attester) {
			Log::get_instance()->error("Get attester single instance failed!\n");
			return false;
		}

		return true;
	}

	/**
	* @decription: process main loop
	* @return: result
	*/
	int Process::run() {
		OmniStatus omni_status = OmniStatus::OMNI_SUCCESS;

		// enter network
		omni_status = Attester::get_instance()->enter_network();
		if (OmniStatus::OMNI_SUCCESS != omni_status) {
			Log::get_instance()->error("Enter network failed!\n");
			return -1;
		}
		Log::get_instance()->info("Enter network successfully!\n");

		// start http service
		this->start_http_service();

		// start proof reporting task
		this->start_report_task();

		// start validation task
		this->start_validation_task();

		while (true) {
			Utils::sleep(1000);
		}
		
		return 0;
	}

	/**
	* @decription: start http server
	* @return: result
	*/
	void Process::start_http_service() {
		Log::get_instance()->info("Starting http service!\n");
		this->http_server->Run();
		Omni_OffChain::ReplyProcess::GetInftance().Start();
	}

	/**
	* @decription: start validation task
	* @return: result
	*/
	void Process::start_validation_task() {
		Log::get_instance()->info("Starting validation task!\n");
		Validator::get_instance()->run();
	}

	/**
	* @decription: start report task
	* @return: result
	*/
	void Process::start_report_task() {
		Log::get_instance()->info("Starting report task!\n");
		Reporter::get_instance()->run();
	}
}