#include "Plot.h"
#include "enclave_u.h"
#include "app/log/Log.h"
#include "app/process/Process.h"
#include "app/database/Database.h"

namespace omni {
	Plot* Plot::plot = NULL;

	/**
	* @decription: single instance class function
	* @return: Plot instance
	*/

	Plot* Plot::get_instance() {
		if (Plot::plot == NULL) {
			Plot::plot = new Plot();
		}

		return Plot::plot;
	}

	OmniStatus Plot::do_plot(uint32_t size) {
		OmniStatus omni_status =  OmniStatus::OMNI_SUCCESS;

		// get size which will be really ploted
		// to be continued, there should be some code to detect disk
		uint32_t real_plot_size = size;
		Log::get_instance()->info("Available space is %uG in '%s', this turn %uG will be used\n",
			0, "test", real_plot_size);
		Log::get_instance()->info("Start plot %uG files with thread number %d\n", real_plot_size, 0);

		// do plot with multi thread
		for (uint32_t i = 0; i < real_plot_size; i++) {
			sgx_status_t sgx_status = ecall_plotScheduler_plot_increase(Process::get_instance()->get_eid(), &omni_status);
			if (SGX_SUCCESS != sgx_status) {
				Log::get_instance()->error("Plot increase failed! SGX error code is %#x\n", sgx_status);
			}

			if (OmniStatus::OMNI_SUCCESS != omni_status) {
				Log::get_instance()->error("Plot increase failed! Error code is %d\n", omni_status);
			}
		}

		return omni_status;
	}

	OmniStatus Plot::restore_remaining_task() {
		OmniStatus omni_status = OmniStatus::OMNI_SUCCESS;

		std::string remaining_plot_task_str;
		uint32_t remaining_plot_task = 0;
		
		if (OmniStatus::OMNI_SUCCESS != Database::get_instance()->get(PLOT_REMAINING_TASK, remaining_plot_task_str)) {
			Log::get_instance()->error("Restore remaing plot task failed!\n");
		}
		else {
			remaining_plot_task = static_cast<uint32_t>(_atoi64(remaining_plot_task_str.c_str()));
		}

		sgx_status_t sgx_status = ecall_plotScheduler_set_remaining_plot_task(Process::get_instance()->get_eid(), remaining_plot_task);
		if (SGX_SUCCESS != sgx_status) {
			return OmniStatus::OMNI_UNEXPECTED_ERROR;
		}

		return omni_status;
	}

	OmniStatus Plot::change_plot(uint32_t size) {
		sgx_status_t sgx_status = ecall_plotScheduler_change_plot_task(Process::get_instance()->get_eid(), size);
		if (SGX_SUCCESS != sgx_status) {
			return OmniStatus::OMNI_UNEXPECTED_ERROR;
		}

		return OmniStatus::OMNI_SUCCESS;
	}
}