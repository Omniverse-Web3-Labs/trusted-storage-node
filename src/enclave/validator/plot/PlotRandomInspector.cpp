#include <algorithm>
#include "PlotRandomInspector.h"
#include "enclave_t.h"

namespace omni {
	PlotRandomInspector* PlotRandomInspector::file_random_inspector = NULL;

	/**
	* @decription: single instance class function
	* @return: PlotRandomInspector instance
	*/

	PlotRandomInspector* PlotRandomInspector::get_instance() {
		if (PlotRandomInspector::file_random_inspector == NULL) {
			PlotRandomInspector::file_random_inspector = new PlotRandomInspector();
		}

		return PlotRandomInspector::file_random_inspector;
	}

	OmniStatus PlotRandomInspector::random_inspect() {
		OmniStatus omni_status = OmniStatus::OMNI_SUCCESS;

		// get the size of ploted files needed to be inspected
		size_t plotted_file_size = Metadata::get_instance()->get_plot_size();
		size_t inspect_plotted_size = std::max((int)(plotted_file_size * PLOTVALIDATOR_INSPECT_RATIO), PLOTVALIDATOR_INSPECT_MIN_NUM);
		Log::get_instance()->debug("plot file size:%lld, inspect plot size:%lld\n", plotted_file_size, inspect_plotted_size);
		// get plotted files needed to be inspected
		std::vector<size_t> inspect_plotted_index_vector;
		if (inspect_plotted_size >= plotted_file_size) {
			inspect_plotted_index_vector.resize(plotted_file_size);
			std::iota(inspect_plotted_index_vector.begin(), inspect_plotted_index_vector.end(), 0);
		}
		else {
			uint32_t rand_val;
			size_t rand_index = 0;
			std::vector<size_t>::iterator it;
			std::vector<size_t> tmp_plotted_index_vector(plotted_file_size);
			std::iota(tmp_plotted_index_vector.begin(), tmp_plotted_index_vector.end(), 0);
			for (size_t i = 0; i < inspect_plotted_size; i++) {
				sgx_read_rand((unsigned char*)&rand_val, sizeof(rand_val));
				rand_index = rand_val % tmp_plotted_index_vector.size();
				inspect_plotted_index_vector.push_back(tmp_plotted_index_vector[rand_index]);
				it = tmp_plotted_index_vector.begin() + rand_index;
				tmp_plotted_index_vector.erase(it);
			}
		}
		Log::get_instance()->debug("real inspect plotted file size:%lld\n", inspect_plotted_index_vector.size());

		// validate each chosen plotted file
		std::vector<size_t> to_be_deleted_index_vector;
		for (size_t i = 0; i < inspect_plotted_index_vector.size(); i++) {
			size_t index = inspect_plotted_index_vector[i];
			omni_status = this->validate_plotted_file(index);
			if (OmniStatus::OMNI_SUCCESS != omni_status) {
				Log::get_instance()->info("validate file failed\n");
				to_be_deleted_index_vector.push_back(index);
			}
		}

		// delete files that is validated failed
		sort(to_be_deleted_index_vector.rbegin(), to_be_deleted_index_vector.rend());
		for (int i = 0; i < to_be_deleted_index_vector.size(); i++) {
			size_t index = to_be_deleted_index_vector[i];
			OmniStatus tmp_status = PlotScheduler::get_instance()->delete_plotted_file(index);
			if (OmniStatus::OMNI_SUCCESS != tmp_status) {
				Log::get_instance()->error("Delete plotted file failed! Error code is %d\n", tmp_status);
			}
		}

		// update validated file proof
		this->validated_plot_proof_mutex.lock();
		this->validated_plot_proof = true;
		this->validated_plot_proof_mutex.unlock();

		return omni_status;
	}

	bool PlotRandomInspector::get_validated_plot_proof() {
		this->validated_plot_proof_mutex.lock();
		bool ret = this->validated_plot_proof;
		this->validated_plot_proof_mutex.unlock();
		return ret;
	}

	void PlotRandomInspector::clear_validated_plot_proof() {
		this->validated_plot_proof_mutex.lock();
		this->validated_plot_proof = false;
		this->validated_plot_proof_mutex.unlock();
	}

	OmniStatus PlotRandomInspector::validate_plotted_file(size_t index) {
		OmniStatus omni_status = OmniStatus::OMNI_SUCCESS;

		std::shared_ptr<PlotValidator> plot_validator(new PlotValidator());
		if (nullptr == plot_validator) {
			return OmniStatus::OMNI_UNEXPECTED_ERROR;
		}

		omni_status = plot_validator->validate_plotted_file(index);
		if (OmniStatus::OMNI_SUCCESS != omni_status) {
			return omni_status;
		}

		return omni_status;
	}
}