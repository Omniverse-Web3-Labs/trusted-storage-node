#include "PlotScheduler.h"
#include "enclave_t.h"
#include "enclave/metadata/Metadata.h"
#include "enclave/ipfs/IPFS.h"
#include "enclave/utils/FileUtils.h"
#include "enclave/config/Config.h"
#include "Ploter.h"
#include "Resource.h"

namespace omni {
	PlotScheduler* PlotScheduler::file_store = NULL;

	/**
	* @decription: single instance class function
	* @return: PlotScheduler instance
	*/

	PlotScheduler* PlotScheduler::get_instance() {
		if (PlotScheduler::file_store == NULL) {
			PlotScheduler::file_store = new PlotScheduler();
		}

		return PlotScheduler::file_store;
	}

	PlotScheduler::PlotScheduler() {
		this->random_data = Utils::enc_malloc(PLOT_RANDOM_DATA_SIZE);
		if (nullptr == this->random_data) {
			// to be continued, it can be considered to throw
			Log::get_instance()->error("Plot scheduler get random data failed!\n");
		}
	}

	PlotScheduler::~PlotScheduler() {
		this->random_data = nullptr;
	}

	/**
	* @decription: do plot task per turn
	* @return: result status
	*/
	OmniStatus PlotScheduler::do_plot() {
		OmniStatus omni_status = OmniStatus::OMNI_SUCCESS;

		// get real size to be ploted
		uint32_t plot_size = 0;
		this->remaining_plot_size_mutex.lock();
		if (this->remaining_plot_size > PLOT_SIZE_PER_TURN) {
			plot_size = PLOT_SIZE_PER_TURN;
			this->remaining_plot_size -= PLOT_SIZE_PER_TURN;
		}
		else {
			plot_size = this->remaining_plot_size;
			this->remaining_plot_size = 0;
		}
		uint32_t remaining_size = this->remaining_plot_size;
		this->remaining_plot_size_mutex.unlock();

		// store remaining task
		omni_status = Database::get_instance()->put(PLOT_REMAINING_TASK, std::to_string(remaining_size));
		if (OmniStatus::OMNI_SUCCESS != omni_status) {
			Log::get_instance()->error("Store remaing plot task failed! Error code is %d\n", omni_status);
			return omni_status;
		}

		// do plot
		sgx_status_t sgx_status = ocall_plot_do_plot(&omni_status, plot_size);
		if (SGX_SUCCESS != sgx_status) {
			Log::get_instance()->error("Do plot failed! SGX error code is %#x\n", sgx_status);
			return OmniStatus::OMNI_UNEXPECTED_ERROR;
		}

		return omni_status;
	}

	/**
	* @decription: plot a file(1GB)
	* @return: result status
	*/
	OmniStatus PlotScheduler::plot_increase() {
		OmniStatus omni_status = OmniStatus::OMNI_SUCCESS;

		Ploter ploter;
		omni_status = ploter.plot();

		return omni_status;
	}

	/**
	* @decription: get random 1MB data
	* @return: data
	*/
	std::shared_ptr<uint8_t> PlotScheduler::get_random_data() {
		return this->random_data;
	}

	void PlotScheduler::set_remaining_task(uint32_t remaining_task) {
		this->remaining_plot_size_mutex.lock();
		this->remaining_plot_size = remaining_task;
		this->remaining_plot_size_mutex.unlock();
	}

	void PlotScheduler::change_remaining_task(int32_t changed_task) {
		this->remaining_plot_size_mutex.lock();
		this->remaining_plot_size += changed_task;
		this->remaining_plot_size_mutex.unlock();
	}

	OmniStatus PlotScheduler::delete_plotted_file(size_t index) {
		OmniStatus omni_status = OmniStatus::OMNI_SUCCESS;
		OmniStatus tmp_status = OmniStatus::OMNI_SUCCESS;

		// delete sealed data
		std::string hash = CryptoUtils::hexstring_safe(Metadata::get_instance()->get_plotted_file_by_index(index).get(), HASH_LENGTH);
		std::string sealed_file_directory = Config::get_instance()->get_plot_path() + "/" + hash;
		tmp_status = FileUtils::remove_directory(sealed_file_directory);
		if (OmniStatus::OMNI_SUCCESS != tmp_status) {
			omni_status = OmniStatus::OMNI_PLOT_DELETE_FILE_FAILED;
			Log::get_instance()->info("delete sealed plotted file directory failed: %s, status code: %d\n", sealed_file_directory.c_str(), tmp_status);
		}

		// delete file in metadata
		Metadata::get_instance()->delete_plotted_file(index);

		return omni_status;
	}
}