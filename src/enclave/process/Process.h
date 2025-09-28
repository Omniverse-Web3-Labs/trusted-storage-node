#pragma once
#include <string>
#include "OmniStatus.h"

#include "global.h"
#include "OmniStatus.h"
#include "Parameter.h"
#include "enclave_t.h"

namespace omni {
	class Process {
	public:
		static Process* get_instance();
		OmniStatus initialize();

	private:
		Process() {

		}

		static Process* process;
	};
}