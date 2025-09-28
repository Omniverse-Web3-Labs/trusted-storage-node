#pragma once
#include <string>
#include "omniStatus.h"
#include "Resource.h"

namespace omni {
	class Plot {
	public:
		static Plot* get_instance();
		OmniStatus do_plot(uint32_t size);
		OmniStatus restore_remaining_task();
		OmniStatus change_plot(uint32_t size);

	private:
		Plot() {

		}

		static Plot* plot;
	};
}