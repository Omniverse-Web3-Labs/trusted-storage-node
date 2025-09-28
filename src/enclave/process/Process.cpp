#include "Process.h"
#include "enclave_t.h"

namespace omni {
	Process* Process::process = NULL;

	/**
	* @decription: single instance class function
	* @return: Process instance
	*/

	Process* Process::get_instance() {
		if (Process::process == NULL) {
			Process::process = new Process();
		}

		return Process::process;
	}

	OmniStatus Process::initialize() {
		OmniStatus omni_status = OmniStatus::OMNI_SUCCESS;
		
		return omni_status;
	}
}