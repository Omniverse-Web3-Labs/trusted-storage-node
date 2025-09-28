#pragma once
#include <memory>
#include <mutex>

#include "OmniStatus.h"

namespace omni {
	class PlotScheduler {
	public:
		static PlotScheduler* get_instance();
		OmniStatus do_plot();
		OmniStatus plot_increase();
		void set_remaining_task(uint32_t remaining_task);
		void change_remaining_task(int32_t changed_task);
		OmniStatus delete_plotted_file(size_t index);
		std::shared_ptr<uint8_t> get_random_data();

	private:
		PlotScheduler();
		~PlotScheduler();

		static PlotScheduler* file_store;
		uint32_t remaining_plot_size = 0;	// the size of task remained to plot
		std::mutex remaining_plot_size_mutex;	// mutex for remaining_plot_size
		std::shared_ptr<uint8_t> random_data = nullptr;
	};
}