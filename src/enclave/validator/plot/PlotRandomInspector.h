#pragma once
#include <string>
#include <algorithm>
#include <numeric>
#include <mutex>
#include "OmniStatus.h"

#include "global.h"
#include "Parameter.h"
#include "enclave_t.h"
#include "sgx_trts.h"
#include "metadata/IMetadata.h"
#include "fileStore/FileStore.h"
#include "plot/PlotScheduler.h"
#include "PlotValidator.h"

namespace omni {
	class PlotRandomInspector {
	public:
		static PlotRandomInspector* get_instance();
		OmniStatus random_inspect();
		OmniStatus validate_plotted_file(size_t index);
		bool get_validated_plot_proof();
		void clear_validated_plot_proof();
		void set_metadata(IMetadata* m) {
			metadata = m;
		};

	private:
		static PlotRandomInspector* file_random_inspector;
		bool validated_plot_proof = false; // generating plot proof will set this value to false
		std::mutex validated_plot_proof_mutex;	// mutex for validated_plot_proof
		IMetadata* metadata;
	};
}