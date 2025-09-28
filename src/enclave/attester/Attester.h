#pragma once
#include "OmniStatus.h"

namespace omni {
	class Attester {
	public:
		static Attester* get_instance();


		OmniStatus enter_network();

	private:
		Attester() {

		}

		static Attester* attester;
	};
}