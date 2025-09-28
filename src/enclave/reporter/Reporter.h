#pragma once
#include "OmniStatus.h"

namespace omni {
	class Reporter {
	public:
		static Reporter* get_instance();


		OmniStatus send_storage_proof(uint64_t time_stamp);

	private:
		Reporter() {

		}

		static Reporter* reporter;
	};
}