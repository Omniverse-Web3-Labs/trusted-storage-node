#pragma once
#include <future>

namespace omni {
	class Validator {
	public:
		static Validator* get_instance();
		void run();

	private:
		Validator() {
		};

		static Validator* validator;
		std::shared_ptr<std::future<void>> validate_task_ptr;
	};
}