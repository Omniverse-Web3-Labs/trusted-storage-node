#include <CJsonObject.hpp>
#include "Validator.h"
#include "log/Log.h"
#include "metadata/Metadata.h"
#include "utils/CryptoUtils.h"
#include "validator/file/FileRandomInspector.h"
#include "validator/plot/PlotRandomInspector.h"
#include "plot/PlotScheduler.h"

namespace omni {
	/**
	* @decription: validatiion task run in enclave
	*/
	void Validator::validation_task() {
		OmniStatus omni_status = OmniStatus::OMNI_SUCCESS;

		while (true) {
			Log::get_instance()->info("Validating file...\n");
			// store metadata periodically
			omni_status = Metadata::get_instance()->store_metadata();
			if (OmniStatus::OMNI_SUCCESS != omni_status) {
				Log::get_instance()->error("Store metadata failed! Error code is: %d\n", omni_status);
			}

			// randomly inspect plotted files
			omni_status = PlotRandomInspector::get_instance()->random_inspect();
			if (OmniStatus::OMNI_SUCCESS != omni_status) {
				Log::get_instance()->error("Randomly inspect plotted files failed! Error code is: %d\n", omni_status);
			}

			// randomly inspect files
			omni_status = FileRandomInspector::get_instance()->random_inspect();
			if (OmniStatus::OMNI_SUCCESS != omni_status) {
				Log::get_instance()->error("Randomly inspect files failed! Error code is: %d\n", omni_status);
			}

			// do plot
			omni_status = PlotScheduler::get_instance()->do_plot();
			if (OmniStatus::OMNI_SUCCESS != omni_status) {
				Log::get_instance()->error("Plot failed! Error code is: %d\n", omni_status);
			}

			// wait
			for (size_t i = 0; i < VALIDATOR_LOOP_WAIT_TIME; i++) {
				Utils::sleep(1000);
			}
		}
	}
}