#include "enclave_t.h"

#include "sgx_trts.h" /* for sgx_ocalloc, sgx_is_outside_enclave */
#include "sgx_lfence.h" /* for sgx_lfence */

#include <errno.h>
#include <mbusafecrt.h> /* for memcpy_s etc */
#include <stdlib.h> /* for malloc/free etc */

#define CHECK_REF_POINTER(ptr, siz) do {	\
	if (!(ptr) || ! sgx_is_outside_enclave((ptr), (siz)))	\
		return SGX_ERROR_INVALID_PARAMETER;\
} while (0)

#define CHECK_UNIQUE_POINTER(ptr, siz) do {	\
	if ((ptr) && ! sgx_is_outside_enclave((ptr), (siz)))	\
		return SGX_ERROR_INVALID_PARAMETER;\
} while (0)

#define CHECK_ENCLAVE_POINTER(ptr, siz) do {	\
	if ((ptr) && ! sgx_is_within_enclave((ptr), (siz)))	\
		return SGX_ERROR_INVALID_PARAMETER;\
} while (0)

#define ADD_ASSIGN_OVERFLOW(a, b) (	\
	((a) += (b)) < (b)	\
)


typedef struct ms_ecall_metadata_initialize_t {
	OmniStatus ms_retval;
} ms_ecall_metadata_initialize_t;

typedef struct ms_ecall_fileStore_add_file_t {
	OmniStatus ms_retval;
	const char* ms_cid;
	size_t ms_cid_len;
} ms_ecall_fileStore_add_file_t;

typedef struct ms_ecall_fileStore_delete_file_t {
	OmniStatus ms_retval;
	const char* ms_cid;
	size_t ms_cid_len;
} ms_ecall_fileStore_delete_file_t;

typedef struct ms_ecall_dataSeal_deal_file_t {
	OmniStatus ms_retval;
	const char* ms_cid;
	size_t ms_cid_len;
} ms_ecall_dataSeal_deal_file_t;

typedef struct ms_ecall_config_set_file_path_t {
	const char* ms_path;
	size_t ms_path_len;
} ms_ecall_config_set_file_path_t;

typedef struct ms_ecall_config_set_profit_address_t {
	const char* ms_profit_address;
	size_t ms_profit_address_len;
} ms_ecall_config_set_profit_address_t;

typedef struct ms_ecall_log_error_t {
	OmniStatus ms_retval;
	const char* ms_format;
	size_t ms_format_len;
	const char* ms_param1;
	size_t ms_param1_len;
	int ms_param2;
	float ms_param3;
} ms_ecall_log_error_t;

typedef struct ms_ecall_log_warn_t {
	OmniStatus ms_retval;
	const char* ms_format;
	size_t ms_format_len;
	const char* ms_param1;
	size_t ms_param1_len;
	int ms_param2;
	float ms_param3;
} ms_ecall_log_warn_t;

typedef struct ms_ecall_log_info_t {
	OmniStatus ms_retval;
	const char* ms_format;
	size_t ms_format_len;
	const char* ms_param1;
	size_t ms_param1_len;
	int ms_param2;
	float ms_param3;
} ms_ecall_log_info_t;

typedef struct ms_ecall_log_debug_t {
	OmniStatus ms_retval;
	const char* ms_format;
	size_t ms_format_len;
	const char* ms_param1;
	size_t ms_param1_len;
	int ms_param2;
	float ms_param3;
} ms_ecall_log_debug_t;

typedef struct ms_ecall_storedFile_create_t {
	OmniStatus ms_retval;
	const char* ms_json_str;
	size_t ms_json_str_len;
	void** ms_p_stored_file;
} ms_ecall_storedFile_create_t;

typedef struct ms_ecall_storedFile_destroy_t {
	void** ms_p_stored_file;
} ms_ecall_storedFile_destroy_t;

typedef struct ms_ecall_storedFile_get_cid_t {
	void** ms_p_stored_file;
	char* ms_p_cid;
	size_t ms_len;
} ms_ecall_storedFile_get_cid_t;

typedef struct ms_ecall_storedFile_get_hash_t {
	void** ms_p_stored_file;
	char* ms_p_hash;
	size_t ms_len;
} ms_ecall_storedFile_get_hash_t;

typedef struct ms_ecall_storedFile_get_origin_size_t {
	void** ms_p_stored_file;
	size_t* ms_size;
} ms_ecall_storedFile_get_origin_size_t;

typedef struct ms_ecall_storedFile_get_sealed_size_t {
	void** ms_p_stored_file;
	size_t* ms_size;
} ms_ecall_storedFile_get_sealed_size_t;

typedef struct ms_ecall_fileRandomInspector_random_inspect_t {
	OmniStatus ms_retval;
} ms_ecall_fileRandomInspector_random_inspect_t;

typedef struct ms_ecall_fileRandomInspector_validate_file_t {
	OmniStatus ms_retval;
	const char* ms_cid;
	size_t ms_cid_len;
} ms_ecall_fileRandomInspector_validate_file_t;

typedef struct ms_ecall_fileValidator_validate_file_t {
	OmniStatus ms_retval;
	const char* ms_cid;
	size_t ms_cid_len;
} ms_ecall_fileValidator_validate_file_t;

typedef struct ms_ecall_fileValidator_validate_chunk_t {
	OmniStatus ms_retval;
	const char* ms_cid;
	size_t ms_cid_len;
	const char* ms_chunk_hash;
	size_t ms_chunk_hash_len;
} ms_ecall_fileValidator_validate_chunk_t;

typedef struct ms_ecall_fileValidator_validate_block_t {
	OmniStatus ms_retval;
	uint8_t* ms_block_data;
	uint32_t ms_block_size;
} ms_ecall_fileValidator_validate_block_t;

typedef struct ms_ecall_reporter_send_storage_proof_t {
	OmniStatus ms_retval;
	uint64_t ms_time_stamp;
} ms_ecall_reporter_send_storage_proof_t;

typedef struct ms_ecall_attester_enter_network_t {
	OmniStatus ms_retval;
} ms_ecall_attester_enter_network_t;

typedef struct ms_ecall_plotScheduler_plot_increase_t {
	OmniStatus ms_retval;
} ms_ecall_plotScheduler_plot_increase_t;

typedef struct ms_ecall_plotScheduler_set_remaining_plot_task_t {
	uint32_t ms_remaining_task;
} ms_ecall_plotScheduler_set_remaining_plot_task_t;

typedef struct ms_ecall_plotScheduler_change_plot_task_t {
	uint32_t ms_change_size;
} ms_ecall_plotScheduler_change_plot_task_t;

typedef struct ms_ocall_free_buffer_t {
	OmniStatus ms_retval;
	uint8_t** ms_buffer;
} ms_ocall_free_buffer_t;

typedef struct ms_ocall_sleep_t {
	uint32_t ms_m_s;
} ms_ocall_sleep_t;

typedef struct ms_ocall_fileUtils_create_directory_t {
	OmniStatus ms_retval;
	const char* ms_path;
} ms_ocall_fileUtils_create_directory_t;

typedef struct ms_ocall_fileUtils_write_file_t {
	OmniStatus ms_retval;
	const char* ms_path;
	uint8_t* ms_data;
	size_t ms_data_size;
} ms_ocall_fileUtils_write_file_t;

typedef struct ms_ocall_fileUtils_get_file_t {
	OmniStatus ms_retval;
	const char* ms_path;
	uint8_t** ms_data;
	uint32_t* ms_data_size;
} ms_ocall_fileUtils_get_file_t;

typedef struct ms_ocall_fileUtils_remove_file_t {
	OmniStatus ms_retval;
	const char* ms_path;
} ms_ocall_fileUtils_remove_file_t;

typedef struct ms_ocall_fileUtils_remove_directory_t {
	OmniStatus ms_retval;
	const char* ms_path;
} ms_ocall_fileUtils_remove_directory_t;

typedef struct ms_ocall_fileUtils_rename_t {
	OmniStatus ms_retval;
	const char* ms_old_path;
	const char* ms_new_path;
} ms_ocall_fileUtils_rename_t;

typedef struct ms_ocall_ipfs_get_block_t {
	OmniStatus ms_retval;
	const char* ms_cid;
	uint8_t** ms_data;
	uint32_t* ms_size;
} ms_ocall_ipfs_get_block_t;

typedef struct ms_ocall_ipfs_del_t {
	OmniStatus ms_retval;
	const char* ms_cid;
} ms_ocall_ipfs_del_t;

typedef struct ms_ocall_ipfs_is_online_t {
	int ms_retval;
} ms_ocall_ipfs_is_online_t;

typedef struct ms_ocall_database_put_t {
	OmniStatus ms_retval;
	const char* ms_key;
	uint8_t* ms_value;
	size_t ms_value_size;
} ms_ocall_database_put_t;

typedef struct ms_ocall_database_get_t {
	OmniStatus ms_retval;
	const char* ms_key;
	uint8_t** ms_data;
	size_t* ms_size;
} ms_ocall_database_get_t;

typedef struct ms_ocall_database_del_t {
	OmniStatus ms_retval;
	const char* ms_key;
} ms_ocall_database_del_t;

typedef struct ms_ocall_log_error_t {
	const char* ms_value;
} ms_ocall_log_error_t;

typedef struct ms_ocall_log_warn_t {
	const char* ms_value;
} ms_ocall_log_warn_t;

typedef struct ms_ocall_log_info_t {
	const char* ms_value;
} ms_ocall_log_info_t;

typedef struct ms_ocall_log_debug_t {
	const char* ms_value;
} ms_ocall_log_debug_t;

typedef struct ms_ocall_attester_send_register_message_t {
	OmniStatus ms_retval;
	const char* ms_register_info;
} ms_ocall_attester_send_register_message_t;

typedef struct ms_ocall_reporter_send_storage_proof_t {
	OmniStatus ms_retval;
	const char* ms_proof;
} ms_ocall_reporter_send_storage_proof_t;

typedef struct ms_ocall_plot_do_plot_t {
	OmniStatus ms_retval;
	uint32_t ms_plot_size;
} ms_ocall_plot_do_plot_t;

typedef struct ms_sgx_oc_cpuidex_t {
	int* ms_cpuinfo;
	int ms_leaf;
	int ms_subleaf;
} ms_sgx_oc_cpuidex_t;

typedef struct ms_sgx_thread_wait_untrusted_event_ocall_t {
	int ms_retval;
	const void* ms_self;
} ms_sgx_thread_wait_untrusted_event_ocall_t;

typedef struct ms_sgx_thread_set_untrusted_event_ocall_t {
	int ms_retval;
	const void* ms_waiter;
} ms_sgx_thread_set_untrusted_event_ocall_t;

typedef struct ms_sgx_thread_setwait_untrusted_events_ocall_t {
	int ms_retval;
	const void* ms_waiter;
	const void* ms_self;
} ms_sgx_thread_setwait_untrusted_events_ocall_t;

typedef struct ms_sgx_thread_set_multiple_untrusted_events_ocall_t {
	int ms_retval;
	const void** ms_waiters;
	size_t ms_total;
} ms_sgx_thread_set_multiple_untrusted_events_ocall_t;

#ifdef _MSC_VER
#pragma warning(push)
#pragma warning(disable: 4127)
#pragma warning(disable: 4200)
#endif

static sgx_status_t SGX_CDECL sgx_ecall_metadata_initialize(void* pms)
{
	CHECK_REF_POINTER(pms, sizeof(ms_ecall_metadata_initialize_t));
	//
	// fence after pointer checks
	//
	sgx_lfence();
	ms_ecall_metadata_initialize_t* ms = SGX_CAST(ms_ecall_metadata_initialize_t*, pms);
	sgx_status_t status = SGX_SUCCESS;



	ms->ms_retval = ecall_metadata_initialize();


	return status;
}

static sgx_status_t SGX_CDECL sgx_ecall_fileStore_add_file(void* pms)
{
	CHECK_REF_POINTER(pms, sizeof(ms_ecall_fileStore_add_file_t));
	//
	// fence after pointer checks
	//
	sgx_lfence();
	ms_ecall_fileStore_add_file_t* ms = SGX_CAST(ms_ecall_fileStore_add_file_t*, pms);
	sgx_status_t status = SGX_SUCCESS;
	const char* _tmp_cid = ms->ms_cid;
	size_t _len_cid = ms->ms_cid_len ;
	char* _in_cid = NULL;

	CHECK_UNIQUE_POINTER(_tmp_cid, _len_cid);

	//
	// fence after pointer checks
	//
	sgx_lfence();

	if (_tmp_cid != NULL && _len_cid != 0) {
		_in_cid = (char*)malloc(_len_cid);
		if (_in_cid == NULL) {
			status = SGX_ERROR_OUT_OF_MEMORY;
			goto err;
		}

		if (memcpy_s(_in_cid, _len_cid, _tmp_cid, _len_cid)) {
			status = SGX_ERROR_UNEXPECTED;
			goto err;
		}

		_in_cid[_len_cid - 1] = '\0';
		if (_len_cid != strlen(_in_cid) + 1)
		{
			status = SGX_ERROR_UNEXPECTED;
			goto err;
		}
	}

	ms->ms_retval = ecall_fileStore_add_file((const char*)_in_cid);

err:
	if (_in_cid) free(_in_cid);
	return status;
}

static sgx_status_t SGX_CDECL sgx_ecall_fileStore_delete_file(void* pms)
{
	CHECK_REF_POINTER(pms, sizeof(ms_ecall_fileStore_delete_file_t));
	//
	// fence after pointer checks
	//
	sgx_lfence();
	ms_ecall_fileStore_delete_file_t* ms = SGX_CAST(ms_ecall_fileStore_delete_file_t*, pms);
	sgx_status_t status = SGX_SUCCESS;
	const char* _tmp_cid = ms->ms_cid;
	size_t _len_cid = ms->ms_cid_len ;
	char* _in_cid = NULL;

	CHECK_UNIQUE_POINTER(_tmp_cid, _len_cid);

	//
	// fence after pointer checks
	//
	sgx_lfence();

	if (_tmp_cid != NULL && _len_cid != 0) {
		_in_cid = (char*)malloc(_len_cid);
		if (_in_cid == NULL) {
			status = SGX_ERROR_OUT_OF_MEMORY;
			goto err;
		}

		if (memcpy_s(_in_cid, _len_cid, _tmp_cid, _len_cid)) {
			status = SGX_ERROR_UNEXPECTED;
			goto err;
		}

		_in_cid[_len_cid - 1] = '\0';
		if (_len_cid != strlen(_in_cid) + 1)
		{
			status = SGX_ERROR_UNEXPECTED;
			goto err;
		}
	}

	ms->ms_retval = ecall_fileStore_delete_file((const char*)_in_cid);

err:
	if (_in_cid) free(_in_cid);
	return status;
}

static sgx_status_t SGX_CDECL sgx_ecall_dataSeal_deal_file(void* pms)
{
	CHECK_REF_POINTER(pms, sizeof(ms_ecall_dataSeal_deal_file_t));
	//
	// fence after pointer checks
	//
	sgx_lfence();
	ms_ecall_dataSeal_deal_file_t* ms = SGX_CAST(ms_ecall_dataSeal_deal_file_t*, pms);
	sgx_status_t status = SGX_SUCCESS;
	const char* _tmp_cid = ms->ms_cid;
	size_t _len_cid = ms->ms_cid_len ;
	char* _in_cid = NULL;

	CHECK_UNIQUE_POINTER(_tmp_cid, _len_cid);

	//
	// fence after pointer checks
	//
	sgx_lfence();

	if (_tmp_cid != NULL && _len_cid != 0) {
		_in_cid = (char*)malloc(_len_cid);
		if (_in_cid == NULL) {
			status = SGX_ERROR_OUT_OF_MEMORY;
			goto err;
		}

		if (memcpy_s(_in_cid, _len_cid, _tmp_cid, _len_cid)) {
			status = SGX_ERROR_UNEXPECTED;
			goto err;
		}

		_in_cid[_len_cid - 1] = '\0';
		if (_len_cid != strlen(_in_cid) + 1)
		{
			status = SGX_ERROR_UNEXPECTED;
			goto err;
		}
	}

	ms->ms_retval = ecall_dataSeal_deal_file((const char*)_in_cid);

err:
	if (_in_cid) free(_in_cid);
	return status;
}

static sgx_status_t SGX_CDECL sgx_ecall_config_set_file_path(void* pms)
{
	CHECK_REF_POINTER(pms, sizeof(ms_ecall_config_set_file_path_t));
	//
	// fence after pointer checks
	//
	sgx_lfence();
	ms_ecall_config_set_file_path_t* ms = SGX_CAST(ms_ecall_config_set_file_path_t*, pms);
	sgx_status_t status = SGX_SUCCESS;
	const char* _tmp_path = ms->ms_path;
	size_t _len_path = ms->ms_path_len ;
	char* _in_path = NULL;

	CHECK_UNIQUE_POINTER(_tmp_path, _len_path);

	//
	// fence after pointer checks
	//
	sgx_lfence();

	if (_tmp_path != NULL && _len_path != 0) {
		_in_path = (char*)malloc(_len_path);
		if (_in_path == NULL) {
			status = SGX_ERROR_OUT_OF_MEMORY;
			goto err;
		}

		if (memcpy_s(_in_path, _len_path, _tmp_path, _len_path)) {
			status = SGX_ERROR_UNEXPECTED;
			goto err;
		}

		_in_path[_len_path - 1] = '\0';
		if (_len_path != strlen(_in_path) + 1)
		{
			status = SGX_ERROR_UNEXPECTED;
			goto err;
		}
	}

	ecall_config_set_file_path((const char*)_in_path);

err:
	if (_in_path) free(_in_path);
	return status;
}

static sgx_status_t SGX_CDECL sgx_ecall_config_set_profit_address(void* pms)
{
	CHECK_REF_POINTER(pms, sizeof(ms_ecall_config_set_profit_address_t));
	//
	// fence after pointer checks
	//
	sgx_lfence();
	ms_ecall_config_set_profit_address_t* ms = SGX_CAST(ms_ecall_config_set_profit_address_t*, pms);
	sgx_status_t status = SGX_SUCCESS;
	const char* _tmp_profit_address = ms->ms_profit_address;
	size_t _len_profit_address = ms->ms_profit_address_len ;
	char* _in_profit_address = NULL;

	CHECK_UNIQUE_POINTER(_tmp_profit_address, _len_profit_address);

	//
	// fence after pointer checks
	//
	sgx_lfence();

	if (_tmp_profit_address != NULL && _len_profit_address != 0) {
		_in_profit_address = (char*)malloc(_len_profit_address);
		if (_in_profit_address == NULL) {
			status = SGX_ERROR_OUT_OF_MEMORY;
			goto err;
		}

		if (memcpy_s(_in_profit_address, _len_profit_address, _tmp_profit_address, _len_profit_address)) {
			status = SGX_ERROR_UNEXPECTED;
			goto err;
		}

		_in_profit_address[_len_profit_address - 1] = '\0';
		if (_len_profit_address != strlen(_in_profit_address) + 1)
		{
			status = SGX_ERROR_UNEXPECTED;
			goto err;
		}
	}

	ecall_config_set_profit_address((const char*)_in_profit_address);

err:
	if (_in_profit_address) free(_in_profit_address);
	return status;
}

static sgx_status_t SGX_CDECL sgx_ecall_log_error(void* pms)
{
	CHECK_REF_POINTER(pms, sizeof(ms_ecall_log_error_t));
	//
	// fence after pointer checks
	//
	sgx_lfence();
	ms_ecall_log_error_t* ms = SGX_CAST(ms_ecall_log_error_t*, pms);
	sgx_status_t status = SGX_SUCCESS;
	const char* _tmp_format = ms->ms_format;
	size_t _len_format = ms->ms_format_len ;
	char* _in_format = NULL;
	const char* _tmp_param1 = ms->ms_param1;
	size_t _len_param1 = ms->ms_param1_len ;
	char* _in_param1 = NULL;

	CHECK_UNIQUE_POINTER(_tmp_format, _len_format);
	CHECK_UNIQUE_POINTER(_tmp_param1, _len_param1);

	//
	// fence after pointer checks
	//
	sgx_lfence();

	if (_tmp_format != NULL && _len_format != 0) {
		_in_format = (char*)malloc(_len_format);
		if (_in_format == NULL) {
			status = SGX_ERROR_OUT_OF_MEMORY;
			goto err;
		}

		if (memcpy_s(_in_format, _len_format, _tmp_format, _len_format)) {
			status = SGX_ERROR_UNEXPECTED;
			goto err;
		}

		_in_format[_len_format - 1] = '\0';
		if (_len_format != strlen(_in_format) + 1)
		{
			status = SGX_ERROR_UNEXPECTED;
			goto err;
		}
	}
	if (_tmp_param1 != NULL && _len_param1 != 0) {
		_in_param1 = (char*)malloc(_len_param1);
		if (_in_param1 == NULL) {
			status = SGX_ERROR_OUT_OF_MEMORY;
			goto err;
		}

		if (memcpy_s(_in_param1, _len_param1, _tmp_param1, _len_param1)) {
			status = SGX_ERROR_UNEXPECTED;
			goto err;
		}

		_in_param1[_len_param1 - 1] = '\0';
		if (_len_param1 != strlen(_in_param1) + 1)
		{
			status = SGX_ERROR_UNEXPECTED;
			goto err;
		}
	}

	ms->ms_retval = ecall_log_error((const char*)_in_format, (const char*)_in_param1, ms->ms_param2, ms->ms_param3);

err:
	if (_in_format) free(_in_format);
	if (_in_param1) free(_in_param1);
	return status;
}

static sgx_status_t SGX_CDECL sgx_ecall_log_warn(void* pms)
{
	CHECK_REF_POINTER(pms, sizeof(ms_ecall_log_warn_t));
	//
	// fence after pointer checks
	//
	sgx_lfence();
	ms_ecall_log_warn_t* ms = SGX_CAST(ms_ecall_log_warn_t*, pms);
	sgx_status_t status = SGX_SUCCESS;
	const char* _tmp_format = ms->ms_format;
	size_t _len_format = ms->ms_format_len ;
	char* _in_format = NULL;
	const char* _tmp_param1 = ms->ms_param1;
	size_t _len_param1 = ms->ms_param1_len ;
	char* _in_param1 = NULL;

	CHECK_UNIQUE_POINTER(_tmp_format, _len_format);
	CHECK_UNIQUE_POINTER(_tmp_param1, _len_param1);

	//
	// fence after pointer checks
	//
	sgx_lfence();

	if (_tmp_format != NULL && _len_format != 0) {
		_in_format = (char*)malloc(_len_format);
		if (_in_format == NULL) {
			status = SGX_ERROR_OUT_OF_MEMORY;
			goto err;
		}

		if (memcpy_s(_in_format, _len_format, _tmp_format, _len_format)) {
			status = SGX_ERROR_UNEXPECTED;
			goto err;
		}

		_in_format[_len_format - 1] = '\0';
		if (_len_format != strlen(_in_format) + 1)
		{
			status = SGX_ERROR_UNEXPECTED;
			goto err;
		}
	}
	if (_tmp_param1 != NULL && _len_param1 != 0) {
		_in_param1 = (char*)malloc(_len_param1);
		if (_in_param1 == NULL) {
			status = SGX_ERROR_OUT_OF_MEMORY;
			goto err;
		}

		if (memcpy_s(_in_param1, _len_param1, _tmp_param1, _len_param1)) {
			status = SGX_ERROR_UNEXPECTED;
			goto err;
		}

		_in_param1[_len_param1 - 1] = '\0';
		if (_len_param1 != strlen(_in_param1) + 1)
		{
			status = SGX_ERROR_UNEXPECTED;
			goto err;
		}
	}

	ms->ms_retval = ecall_log_warn((const char*)_in_format, (const char*)_in_param1, ms->ms_param2, ms->ms_param3);

err:
	if (_in_format) free(_in_format);
	if (_in_param1) free(_in_param1);
	return status;
}

static sgx_status_t SGX_CDECL sgx_ecall_log_info(void* pms)
{
	CHECK_REF_POINTER(pms, sizeof(ms_ecall_log_info_t));
	//
	// fence after pointer checks
	//
	sgx_lfence();
	ms_ecall_log_info_t* ms = SGX_CAST(ms_ecall_log_info_t*, pms);
	sgx_status_t status = SGX_SUCCESS;
	const char* _tmp_format = ms->ms_format;
	size_t _len_format = ms->ms_format_len ;
	char* _in_format = NULL;
	const char* _tmp_param1 = ms->ms_param1;
	size_t _len_param1 = ms->ms_param1_len ;
	char* _in_param1 = NULL;

	CHECK_UNIQUE_POINTER(_tmp_format, _len_format);
	CHECK_UNIQUE_POINTER(_tmp_param1, _len_param1);

	//
	// fence after pointer checks
	//
	sgx_lfence();

	if (_tmp_format != NULL && _len_format != 0) {
		_in_format = (char*)malloc(_len_format);
		if (_in_format == NULL) {
			status = SGX_ERROR_OUT_OF_MEMORY;
			goto err;
		}

		if (memcpy_s(_in_format, _len_format, _tmp_format, _len_format)) {
			status = SGX_ERROR_UNEXPECTED;
			goto err;
		}

		_in_format[_len_format - 1] = '\0';
		if (_len_format != strlen(_in_format) + 1)
		{
			status = SGX_ERROR_UNEXPECTED;
			goto err;
		}
	}
	if (_tmp_param1 != NULL && _len_param1 != 0) {
		_in_param1 = (char*)malloc(_len_param1);
		if (_in_param1 == NULL) {
			status = SGX_ERROR_OUT_OF_MEMORY;
			goto err;
		}

		if (memcpy_s(_in_param1, _len_param1, _tmp_param1, _len_param1)) {
			status = SGX_ERROR_UNEXPECTED;
			goto err;
		}

		_in_param1[_len_param1 - 1] = '\0';
		if (_len_param1 != strlen(_in_param1) + 1)
		{
			status = SGX_ERROR_UNEXPECTED;
			goto err;
		}
	}

	ms->ms_retval = ecall_log_info((const char*)_in_format, (const char*)_in_param1, ms->ms_param2, ms->ms_param3);

err:
	if (_in_format) free(_in_format);
	if (_in_param1) free(_in_param1);
	return status;
}

static sgx_status_t SGX_CDECL sgx_ecall_log_debug(void* pms)
{
	CHECK_REF_POINTER(pms, sizeof(ms_ecall_log_debug_t));
	//
	// fence after pointer checks
	//
	sgx_lfence();
	ms_ecall_log_debug_t* ms = SGX_CAST(ms_ecall_log_debug_t*, pms);
	sgx_status_t status = SGX_SUCCESS;
	const char* _tmp_format = ms->ms_format;
	size_t _len_format = ms->ms_format_len ;
	char* _in_format = NULL;
	const char* _tmp_param1 = ms->ms_param1;
	size_t _len_param1 = ms->ms_param1_len ;
	char* _in_param1 = NULL;

	CHECK_UNIQUE_POINTER(_tmp_format, _len_format);
	CHECK_UNIQUE_POINTER(_tmp_param1, _len_param1);

	//
	// fence after pointer checks
	//
	sgx_lfence();

	if (_tmp_format != NULL && _len_format != 0) {
		_in_format = (char*)malloc(_len_format);
		if (_in_format == NULL) {
			status = SGX_ERROR_OUT_OF_MEMORY;
			goto err;
		}

		if (memcpy_s(_in_format, _len_format, _tmp_format, _len_format)) {
			status = SGX_ERROR_UNEXPECTED;
			goto err;
		}

		_in_format[_len_format - 1] = '\0';
		if (_len_format != strlen(_in_format) + 1)
		{
			status = SGX_ERROR_UNEXPECTED;
			goto err;
		}
	}
	if (_tmp_param1 != NULL && _len_param1 != 0) {
		_in_param1 = (char*)malloc(_len_param1);
		if (_in_param1 == NULL) {
			status = SGX_ERROR_OUT_OF_MEMORY;
			goto err;
		}

		if (memcpy_s(_in_param1, _len_param1, _tmp_param1, _len_param1)) {
			status = SGX_ERROR_UNEXPECTED;
			goto err;
		}

		_in_param1[_len_param1 - 1] = '\0';
		if (_len_param1 != strlen(_in_param1) + 1)
		{
			status = SGX_ERROR_UNEXPECTED;
			goto err;
		}
	}

	ms->ms_retval = ecall_log_debug((const char*)_in_format, (const char*)_in_param1, ms->ms_param2, ms->ms_param3);

err:
	if (_in_format) free(_in_format);
	if (_in_param1) free(_in_param1);
	return status;
}

static sgx_status_t SGX_CDECL sgx_ecall_storedFile_create(void* pms)
{
	CHECK_REF_POINTER(pms, sizeof(ms_ecall_storedFile_create_t));
	//
	// fence after pointer checks
	//
	sgx_lfence();
	ms_ecall_storedFile_create_t* ms = SGX_CAST(ms_ecall_storedFile_create_t*, pms);
	sgx_status_t status = SGX_SUCCESS;
	const char* _tmp_json_str = ms->ms_json_str;
	size_t _len_json_str = ms->ms_json_str_len ;
	char* _in_json_str = NULL;
	void** _tmp_p_stored_file = ms->ms_p_stored_file;
	size_t _len_p_stored_file = sizeof(void*);
	void** _in_p_stored_file = NULL;

	CHECK_UNIQUE_POINTER(_tmp_json_str, _len_json_str);
	CHECK_UNIQUE_POINTER(_tmp_p_stored_file, _len_p_stored_file);

	//
	// fence after pointer checks
	//
	sgx_lfence();

	if (_tmp_json_str != NULL && _len_json_str != 0) {
		_in_json_str = (char*)malloc(_len_json_str);
		if (_in_json_str == NULL) {
			status = SGX_ERROR_OUT_OF_MEMORY;
			goto err;
		}

		if (memcpy_s(_in_json_str, _len_json_str, _tmp_json_str, _len_json_str)) {
			status = SGX_ERROR_UNEXPECTED;
			goto err;
		}

		_in_json_str[_len_json_str - 1] = '\0';
		if (_len_json_str != strlen(_in_json_str) + 1)
		{
			status = SGX_ERROR_UNEXPECTED;
			goto err;
		}
	}
	if (_tmp_p_stored_file != NULL && _len_p_stored_file != 0) {
		if ( _len_p_stored_file % sizeof(*_tmp_p_stored_file) != 0)
		{
			status = SGX_ERROR_INVALID_PARAMETER;
			goto err;
		}
		if ((_in_p_stored_file = (void**)malloc(_len_p_stored_file)) == NULL) {
			status = SGX_ERROR_OUT_OF_MEMORY;
			goto err;
		}

		memset((void*)_in_p_stored_file, 0, _len_p_stored_file);
	}

	ms->ms_retval = ecall_storedFile_create((const char*)_in_json_str, _in_p_stored_file);
	if (_in_p_stored_file) {
		if (memcpy_s(_tmp_p_stored_file, _len_p_stored_file, _in_p_stored_file, _len_p_stored_file)) {
			status = SGX_ERROR_UNEXPECTED;
			goto err;
		}
	}

err:
	if (_in_json_str) free(_in_json_str);
	if (_in_p_stored_file) free(_in_p_stored_file);
	return status;
}

static sgx_status_t SGX_CDECL sgx_ecall_storedFile_destroy(void* pms)
{
	CHECK_REF_POINTER(pms, sizeof(ms_ecall_storedFile_destroy_t));
	//
	// fence after pointer checks
	//
	sgx_lfence();
	ms_ecall_storedFile_destroy_t* ms = SGX_CAST(ms_ecall_storedFile_destroy_t*, pms);
	sgx_status_t status = SGX_SUCCESS;
	void** _tmp_p_stored_file = ms->ms_p_stored_file;
	size_t _len_p_stored_file = sizeof(void*);
	void** _in_p_stored_file = NULL;

	CHECK_UNIQUE_POINTER(_tmp_p_stored_file, _len_p_stored_file);

	//
	// fence after pointer checks
	//
	sgx_lfence();

	if (_tmp_p_stored_file != NULL && _len_p_stored_file != 0) {
		if ( _len_p_stored_file % sizeof(*_tmp_p_stored_file) != 0)
		{
			status = SGX_ERROR_INVALID_PARAMETER;
			goto err;
		}
		_in_p_stored_file = (void**)malloc(_len_p_stored_file);
		if (_in_p_stored_file == NULL) {
			status = SGX_ERROR_OUT_OF_MEMORY;
			goto err;
		}

		if (memcpy_s(_in_p_stored_file, _len_p_stored_file, _tmp_p_stored_file, _len_p_stored_file)) {
			status = SGX_ERROR_UNEXPECTED;
			goto err;
		}

	}

	ecall_storedFile_destroy(_in_p_stored_file);

err:
	if (_in_p_stored_file) free(_in_p_stored_file);
	return status;
}

static sgx_status_t SGX_CDECL sgx_ecall_storedFile_get_cid(void* pms)
{
	CHECK_REF_POINTER(pms, sizeof(ms_ecall_storedFile_get_cid_t));
	//
	// fence after pointer checks
	//
	sgx_lfence();
	ms_ecall_storedFile_get_cid_t* ms = SGX_CAST(ms_ecall_storedFile_get_cid_t*, pms);
	sgx_status_t status = SGX_SUCCESS;
	void** _tmp_p_stored_file = ms->ms_p_stored_file;
	size_t _len_p_stored_file = sizeof(void*);
	void** _in_p_stored_file = NULL;
	char* _tmp_p_cid = ms->ms_p_cid;
	size_t _tmp_len = ms->ms_len;
	size_t _len_p_cid = _tmp_len;
	char* _in_p_cid = NULL;

	CHECK_UNIQUE_POINTER(_tmp_p_stored_file, _len_p_stored_file);
	CHECK_UNIQUE_POINTER(_tmp_p_cid, _len_p_cid);

	//
	// fence after pointer checks
	//
	sgx_lfence();

	if (_tmp_p_stored_file != NULL && _len_p_stored_file != 0) {
		if ( _len_p_stored_file % sizeof(*_tmp_p_stored_file) != 0)
		{
			status = SGX_ERROR_INVALID_PARAMETER;
			goto err;
		}
		_in_p_stored_file = (void**)malloc(_len_p_stored_file);
		if (_in_p_stored_file == NULL) {
			status = SGX_ERROR_OUT_OF_MEMORY;
			goto err;
		}

		if (memcpy_s(_in_p_stored_file, _len_p_stored_file, _tmp_p_stored_file, _len_p_stored_file)) {
			status = SGX_ERROR_UNEXPECTED;
			goto err;
		}

	}
	if (_tmp_p_cid != NULL && _len_p_cid != 0) {
		if ( _len_p_cid % sizeof(*_tmp_p_cid) != 0)
		{
			status = SGX_ERROR_INVALID_PARAMETER;
			goto err;
		}
		if ((_in_p_cid = (char*)malloc(_len_p_cid)) == NULL) {
			status = SGX_ERROR_OUT_OF_MEMORY;
			goto err;
		}

		memset((void*)_in_p_cid, 0, _len_p_cid);
	}

	ecall_storedFile_get_cid(_in_p_stored_file, _in_p_cid, _tmp_len);
	if (_in_p_cid) {
		if (memcpy_s(_tmp_p_cid, _len_p_cid, _in_p_cid, _len_p_cid)) {
			status = SGX_ERROR_UNEXPECTED;
			goto err;
		}
	}

err:
	if (_in_p_stored_file) free(_in_p_stored_file);
	if (_in_p_cid) free(_in_p_cid);
	return status;
}

static sgx_status_t SGX_CDECL sgx_ecall_storedFile_get_hash(void* pms)
{
	CHECK_REF_POINTER(pms, sizeof(ms_ecall_storedFile_get_hash_t));
	//
	// fence after pointer checks
	//
	sgx_lfence();
	ms_ecall_storedFile_get_hash_t* ms = SGX_CAST(ms_ecall_storedFile_get_hash_t*, pms);
	sgx_status_t status = SGX_SUCCESS;
	void** _tmp_p_stored_file = ms->ms_p_stored_file;
	size_t _len_p_stored_file = sizeof(void*);
	void** _in_p_stored_file = NULL;
	char* _tmp_p_hash = ms->ms_p_hash;
	size_t _tmp_len = ms->ms_len;
	size_t _len_p_hash = _tmp_len;
	char* _in_p_hash = NULL;

	CHECK_UNIQUE_POINTER(_tmp_p_stored_file, _len_p_stored_file);
	CHECK_UNIQUE_POINTER(_tmp_p_hash, _len_p_hash);

	//
	// fence after pointer checks
	//
	sgx_lfence();

	if (_tmp_p_stored_file != NULL && _len_p_stored_file != 0) {
		if ( _len_p_stored_file % sizeof(*_tmp_p_stored_file) != 0)
		{
			status = SGX_ERROR_INVALID_PARAMETER;
			goto err;
		}
		_in_p_stored_file = (void**)malloc(_len_p_stored_file);
		if (_in_p_stored_file == NULL) {
			status = SGX_ERROR_OUT_OF_MEMORY;
			goto err;
		}

		if (memcpy_s(_in_p_stored_file, _len_p_stored_file, _tmp_p_stored_file, _len_p_stored_file)) {
			status = SGX_ERROR_UNEXPECTED;
			goto err;
		}

	}
	if (_tmp_p_hash != NULL && _len_p_hash != 0) {
		if ( _len_p_hash % sizeof(*_tmp_p_hash) != 0)
		{
			status = SGX_ERROR_INVALID_PARAMETER;
			goto err;
		}
		if ((_in_p_hash = (char*)malloc(_len_p_hash)) == NULL) {
			status = SGX_ERROR_OUT_OF_MEMORY;
			goto err;
		}

		memset((void*)_in_p_hash, 0, _len_p_hash);
	}

	ecall_storedFile_get_hash(_in_p_stored_file, _in_p_hash, _tmp_len);
	if (_in_p_hash) {
		if (memcpy_s(_tmp_p_hash, _len_p_hash, _in_p_hash, _len_p_hash)) {
			status = SGX_ERROR_UNEXPECTED;
			goto err;
		}
	}

err:
	if (_in_p_stored_file) free(_in_p_stored_file);
	if (_in_p_hash) free(_in_p_hash);
	return status;
}

static sgx_status_t SGX_CDECL sgx_ecall_storedFile_get_origin_size(void* pms)
{
	CHECK_REF_POINTER(pms, sizeof(ms_ecall_storedFile_get_origin_size_t));
	//
	// fence after pointer checks
	//
	sgx_lfence();
	ms_ecall_storedFile_get_origin_size_t* ms = SGX_CAST(ms_ecall_storedFile_get_origin_size_t*, pms);
	sgx_status_t status = SGX_SUCCESS;
	void** _tmp_p_stored_file = ms->ms_p_stored_file;
	size_t _len_p_stored_file = sizeof(void*);
	void** _in_p_stored_file = NULL;
	size_t* _tmp_size = ms->ms_size;
	size_t _len_size = sizeof(size_t);
	size_t* _in_size = NULL;

	CHECK_UNIQUE_POINTER(_tmp_p_stored_file, _len_p_stored_file);
	CHECK_UNIQUE_POINTER(_tmp_size, _len_size);

	//
	// fence after pointer checks
	//
	sgx_lfence();

	if (_tmp_p_stored_file != NULL && _len_p_stored_file != 0) {
		if ( _len_p_stored_file % sizeof(*_tmp_p_stored_file) != 0)
		{
			status = SGX_ERROR_INVALID_PARAMETER;
			goto err;
		}
		_in_p_stored_file = (void**)malloc(_len_p_stored_file);
		if (_in_p_stored_file == NULL) {
			status = SGX_ERROR_OUT_OF_MEMORY;
			goto err;
		}

		if (memcpy_s(_in_p_stored_file, _len_p_stored_file, _tmp_p_stored_file, _len_p_stored_file)) {
			status = SGX_ERROR_UNEXPECTED;
			goto err;
		}

	}
	if (_tmp_size != NULL && _len_size != 0) {
		if ( _len_size % sizeof(*_tmp_size) != 0)
		{
			status = SGX_ERROR_INVALID_PARAMETER;
			goto err;
		}
		if ((_in_size = (size_t*)malloc(_len_size)) == NULL) {
			status = SGX_ERROR_OUT_OF_MEMORY;
			goto err;
		}

		memset((void*)_in_size, 0, _len_size);
	}

	ecall_storedFile_get_origin_size(_in_p_stored_file, _in_size);
	if (_in_size) {
		if (memcpy_s(_tmp_size, _len_size, _in_size, _len_size)) {
			status = SGX_ERROR_UNEXPECTED;
			goto err;
		}
	}

err:
	if (_in_p_stored_file) free(_in_p_stored_file);
	if (_in_size) free(_in_size);
	return status;
}

static sgx_status_t SGX_CDECL sgx_ecall_storedFile_get_sealed_size(void* pms)
{
	CHECK_REF_POINTER(pms, sizeof(ms_ecall_storedFile_get_sealed_size_t));
	//
	// fence after pointer checks
	//
	sgx_lfence();
	ms_ecall_storedFile_get_sealed_size_t* ms = SGX_CAST(ms_ecall_storedFile_get_sealed_size_t*, pms);
	sgx_status_t status = SGX_SUCCESS;
	void** _tmp_p_stored_file = ms->ms_p_stored_file;
	size_t _len_p_stored_file = sizeof(void*);
	void** _in_p_stored_file = NULL;
	size_t* _tmp_size = ms->ms_size;
	size_t _len_size = sizeof(size_t);
	size_t* _in_size = NULL;

	CHECK_UNIQUE_POINTER(_tmp_p_stored_file, _len_p_stored_file);
	CHECK_UNIQUE_POINTER(_tmp_size, _len_size);

	//
	// fence after pointer checks
	//
	sgx_lfence();

	if (_tmp_p_stored_file != NULL && _len_p_stored_file != 0) {
		if ( _len_p_stored_file % sizeof(*_tmp_p_stored_file) != 0)
		{
			status = SGX_ERROR_INVALID_PARAMETER;
			goto err;
		}
		_in_p_stored_file = (void**)malloc(_len_p_stored_file);
		if (_in_p_stored_file == NULL) {
			status = SGX_ERROR_OUT_OF_MEMORY;
			goto err;
		}

		if (memcpy_s(_in_p_stored_file, _len_p_stored_file, _tmp_p_stored_file, _len_p_stored_file)) {
			status = SGX_ERROR_UNEXPECTED;
			goto err;
		}

	}
	if (_tmp_size != NULL && _len_size != 0) {
		if ( _len_size % sizeof(*_tmp_size) != 0)
		{
			status = SGX_ERROR_INVALID_PARAMETER;
			goto err;
		}
		if ((_in_size = (size_t*)malloc(_len_size)) == NULL) {
			status = SGX_ERROR_OUT_OF_MEMORY;
			goto err;
		}

		memset((void*)_in_size, 0, _len_size);
	}

	ecall_storedFile_get_sealed_size(_in_p_stored_file, _in_size);
	if (_in_size) {
		if (memcpy_s(_tmp_size, _len_size, _in_size, _len_size)) {
			status = SGX_ERROR_UNEXPECTED;
			goto err;
		}
	}

err:
	if (_in_p_stored_file) free(_in_p_stored_file);
	if (_in_size) free(_in_size);
	return status;
}

static sgx_status_t SGX_CDECL sgx_ecall_validator_validation_task(void* pms)
{
	sgx_status_t status = SGX_SUCCESS;
	if (pms != NULL) return SGX_ERROR_INVALID_PARAMETER;
	ecall_validator_validation_task();
	return status;
}

static sgx_status_t SGX_CDECL sgx_ecall_fileRandomInspector_random_inspect(void* pms)
{
	CHECK_REF_POINTER(pms, sizeof(ms_ecall_fileRandomInspector_random_inspect_t));
	//
	// fence after pointer checks
	//
	sgx_lfence();
	ms_ecall_fileRandomInspector_random_inspect_t* ms = SGX_CAST(ms_ecall_fileRandomInspector_random_inspect_t*, pms);
	sgx_status_t status = SGX_SUCCESS;



	ms->ms_retval = ecall_fileRandomInspector_random_inspect();


	return status;
}

static sgx_status_t SGX_CDECL sgx_ecall_fileRandomInspector_validate_file(void* pms)
{
	CHECK_REF_POINTER(pms, sizeof(ms_ecall_fileRandomInspector_validate_file_t));
	//
	// fence after pointer checks
	//
	sgx_lfence();
	ms_ecall_fileRandomInspector_validate_file_t* ms = SGX_CAST(ms_ecall_fileRandomInspector_validate_file_t*, pms);
	sgx_status_t status = SGX_SUCCESS;
	const char* _tmp_cid = ms->ms_cid;
	size_t _len_cid = ms->ms_cid_len ;
	char* _in_cid = NULL;

	CHECK_UNIQUE_POINTER(_tmp_cid, _len_cid);

	//
	// fence after pointer checks
	//
	sgx_lfence();

	if (_tmp_cid != NULL && _len_cid != 0) {
		_in_cid = (char*)malloc(_len_cid);
		if (_in_cid == NULL) {
			status = SGX_ERROR_OUT_OF_MEMORY;
			goto err;
		}

		if (memcpy_s(_in_cid, _len_cid, _tmp_cid, _len_cid)) {
			status = SGX_ERROR_UNEXPECTED;
			goto err;
		}

		_in_cid[_len_cid - 1] = '\0';
		if (_len_cid != strlen(_in_cid) + 1)
		{
			status = SGX_ERROR_UNEXPECTED;
			goto err;
		}
	}

	ms->ms_retval = ecall_fileRandomInspector_validate_file((const char*)_in_cid);

err:
	if (_in_cid) free(_in_cid);
	return status;
}

static sgx_status_t SGX_CDECL sgx_ecall_fileValidator_validate_file(void* pms)
{
	CHECK_REF_POINTER(pms, sizeof(ms_ecall_fileValidator_validate_file_t));
	//
	// fence after pointer checks
	//
	sgx_lfence();
	ms_ecall_fileValidator_validate_file_t* ms = SGX_CAST(ms_ecall_fileValidator_validate_file_t*, pms);
	sgx_status_t status = SGX_SUCCESS;
	const char* _tmp_cid = ms->ms_cid;
	size_t _len_cid = ms->ms_cid_len ;
	char* _in_cid = NULL;

	CHECK_UNIQUE_POINTER(_tmp_cid, _len_cid);

	//
	// fence after pointer checks
	//
	sgx_lfence();

	if (_tmp_cid != NULL && _len_cid != 0) {
		_in_cid = (char*)malloc(_len_cid);
		if (_in_cid == NULL) {
			status = SGX_ERROR_OUT_OF_MEMORY;
			goto err;
		}

		if (memcpy_s(_in_cid, _len_cid, _tmp_cid, _len_cid)) {
			status = SGX_ERROR_UNEXPECTED;
			goto err;
		}

		_in_cid[_len_cid - 1] = '\0';
		if (_len_cid != strlen(_in_cid) + 1)
		{
			status = SGX_ERROR_UNEXPECTED;
			goto err;
		}
	}

	ms->ms_retval = ecall_fileValidator_validate_file((const char*)_in_cid);

err:
	if (_in_cid) free(_in_cid);
	return status;
}

static sgx_status_t SGX_CDECL sgx_ecall_fileValidator_validate_chunk(void* pms)
{
	CHECK_REF_POINTER(pms, sizeof(ms_ecall_fileValidator_validate_chunk_t));
	//
	// fence after pointer checks
	//
	sgx_lfence();
	ms_ecall_fileValidator_validate_chunk_t* ms = SGX_CAST(ms_ecall_fileValidator_validate_chunk_t*, pms);
	sgx_status_t status = SGX_SUCCESS;
	const char* _tmp_cid = ms->ms_cid;
	size_t _len_cid = ms->ms_cid_len ;
	char* _in_cid = NULL;
	const char* _tmp_chunk_hash = ms->ms_chunk_hash;
	size_t _len_chunk_hash = ms->ms_chunk_hash_len ;
	char* _in_chunk_hash = NULL;

	CHECK_UNIQUE_POINTER(_tmp_cid, _len_cid);
	CHECK_UNIQUE_POINTER(_tmp_chunk_hash, _len_chunk_hash);

	//
	// fence after pointer checks
	//
	sgx_lfence();

	if (_tmp_cid != NULL && _len_cid != 0) {
		_in_cid = (char*)malloc(_len_cid);
		if (_in_cid == NULL) {
			status = SGX_ERROR_OUT_OF_MEMORY;
			goto err;
		}

		if (memcpy_s(_in_cid, _len_cid, _tmp_cid, _len_cid)) {
			status = SGX_ERROR_UNEXPECTED;
			goto err;
		}

		_in_cid[_len_cid - 1] = '\0';
		if (_len_cid != strlen(_in_cid) + 1)
		{
			status = SGX_ERROR_UNEXPECTED;
			goto err;
		}
	}
	if (_tmp_chunk_hash != NULL && _len_chunk_hash != 0) {
		_in_chunk_hash = (char*)malloc(_len_chunk_hash);
		if (_in_chunk_hash == NULL) {
			status = SGX_ERROR_OUT_OF_MEMORY;
			goto err;
		}

		if (memcpy_s(_in_chunk_hash, _len_chunk_hash, _tmp_chunk_hash, _len_chunk_hash)) {
			status = SGX_ERROR_UNEXPECTED;
			goto err;
		}

		_in_chunk_hash[_len_chunk_hash - 1] = '\0';
		if (_len_chunk_hash != strlen(_in_chunk_hash) + 1)
		{
			status = SGX_ERROR_UNEXPECTED;
			goto err;
		}
	}

	ms->ms_retval = ecall_fileValidator_validate_chunk((const char*)_in_cid, (const char*)_in_chunk_hash);

err:
	if (_in_cid) free(_in_cid);
	if (_in_chunk_hash) free(_in_chunk_hash);
	return status;
}

static sgx_status_t SGX_CDECL sgx_ecall_fileValidator_validate_block(void* pms)
{
	CHECK_REF_POINTER(pms, sizeof(ms_ecall_fileValidator_validate_block_t));
	//
	// fence after pointer checks
	//
	sgx_lfence();
	ms_ecall_fileValidator_validate_block_t* ms = SGX_CAST(ms_ecall_fileValidator_validate_block_t*, pms);
	sgx_status_t status = SGX_SUCCESS;
	uint8_t* _tmp_block_data = ms->ms_block_data;
	uint32_t _tmp_block_size = ms->ms_block_size;
	size_t _len_block_data = _tmp_block_size;
	uint8_t* _in_block_data = NULL;

	CHECK_UNIQUE_POINTER(_tmp_block_data, _len_block_data);

	//
	// fence after pointer checks
	//
	sgx_lfence();

	if (_tmp_block_data != NULL && _len_block_data != 0) {
		if ( _len_block_data % sizeof(*_tmp_block_data) != 0)
		{
			status = SGX_ERROR_INVALID_PARAMETER;
			goto err;
		}
		_in_block_data = (uint8_t*)malloc(_len_block_data);
		if (_in_block_data == NULL) {
			status = SGX_ERROR_OUT_OF_MEMORY;
			goto err;
		}

		if (memcpy_s(_in_block_data, _len_block_data, _tmp_block_data, _len_block_data)) {
			status = SGX_ERROR_UNEXPECTED;
			goto err;
		}

	}

	ms->ms_retval = ecall_fileValidator_validate_block(_in_block_data, _tmp_block_size);

err:
	if (_in_block_data) free(_in_block_data);
	return status;
}

static sgx_status_t SGX_CDECL sgx_ecall_reporter_send_storage_proof(void* pms)
{
	CHECK_REF_POINTER(pms, sizeof(ms_ecall_reporter_send_storage_proof_t));
	//
	// fence after pointer checks
	//
	sgx_lfence();
	ms_ecall_reporter_send_storage_proof_t* ms = SGX_CAST(ms_ecall_reporter_send_storage_proof_t*, pms);
	sgx_status_t status = SGX_SUCCESS;



	ms->ms_retval = ecall_reporter_send_storage_proof(ms->ms_time_stamp);


	return status;
}

static sgx_status_t SGX_CDECL sgx_ecall_attester_enter_network(void* pms)
{
	CHECK_REF_POINTER(pms, sizeof(ms_ecall_attester_enter_network_t));
	//
	// fence after pointer checks
	//
	sgx_lfence();
	ms_ecall_attester_enter_network_t* ms = SGX_CAST(ms_ecall_attester_enter_network_t*, pms);
	sgx_status_t status = SGX_SUCCESS;



	ms->ms_retval = ecall_attester_enter_network();


	return status;
}

static sgx_status_t SGX_CDECL sgx_ecall_plotScheduler_plot_increase(void* pms)
{
	CHECK_REF_POINTER(pms, sizeof(ms_ecall_plotScheduler_plot_increase_t));
	//
	// fence after pointer checks
	//
	sgx_lfence();
	ms_ecall_plotScheduler_plot_increase_t* ms = SGX_CAST(ms_ecall_plotScheduler_plot_increase_t*, pms);
	sgx_status_t status = SGX_SUCCESS;



	ms->ms_retval = ecall_plotScheduler_plot_increase();


	return status;
}

static sgx_status_t SGX_CDECL sgx_ecall_plotScheduler_set_remaining_plot_task(void* pms)
{
	CHECK_REF_POINTER(pms, sizeof(ms_ecall_plotScheduler_set_remaining_plot_task_t));
	//
	// fence after pointer checks
	//
	sgx_lfence();
	ms_ecall_plotScheduler_set_remaining_plot_task_t* ms = SGX_CAST(ms_ecall_plotScheduler_set_remaining_plot_task_t*, pms);
	sgx_status_t status = SGX_SUCCESS;



	ecall_plotScheduler_set_remaining_plot_task(ms->ms_remaining_task);


	return status;
}

static sgx_status_t SGX_CDECL sgx_ecall_plotScheduler_change_plot_task(void* pms)
{
	CHECK_REF_POINTER(pms, sizeof(ms_ecall_plotScheduler_change_plot_task_t));
	//
	// fence after pointer checks
	//
	sgx_lfence();
	ms_ecall_plotScheduler_change_plot_task_t* ms = SGX_CAST(ms_ecall_plotScheduler_change_plot_task_t*, pms);
	sgx_status_t status = SGX_SUCCESS;



	ecall_plotScheduler_change_plot_task(ms->ms_change_size);


	return status;
}

SGX_EXTERNC const struct {
	size_t nr_ecall;
	struct {void* call_addr; uint8_t is_priv; uint8_t is_switchless;} ecall_table[27];
} g_ecall_table = {
	27,
	{
		{(void*)(uintptr_t)sgx_ecall_metadata_initialize, 0, 0},
		{(void*)(uintptr_t)sgx_ecall_fileStore_add_file, 0, 0},
		{(void*)(uintptr_t)sgx_ecall_fileStore_delete_file, 0, 0},
		{(void*)(uintptr_t)sgx_ecall_dataSeal_deal_file, 0, 0},
		{(void*)(uintptr_t)sgx_ecall_config_set_file_path, 0, 0},
		{(void*)(uintptr_t)sgx_ecall_config_set_profit_address, 0, 0},
		{(void*)(uintptr_t)sgx_ecall_log_error, 0, 0},
		{(void*)(uintptr_t)sgx_ecall_log_warn, 0, 0},
		{(void*)(uintptr_t)sgx_ecall_log_info, 0, 0},
		{(void*)(uintptr_t)sgx_ecall_log_debug, 0, 0},
		{(void*)(uintptr_t)sgx_ecall_storedFile_create, 0, 0},
		{(void*)(uintptr_t)sgx_ecall_storedFile_destroy, 0, 0},
		{(void*)(uintptr_t)sgx_ecall_storedFile_get_cid, 0, 0},
		{(void*)(uintptr_t)sgx_ecall_storedFile_get_hash, 0, 0},
		{(void*)(uintptr_t)sgx_ecall_storedFile_get_origin_size, 0, 0},
		{(void*)(uintptr_t)sgx_ecall_storedFile_get_sealed_size, 0, 0},
		{(void*)(uintptr_t)sgx_ecall_validator_validation_task, 0, 0},
		{(void*)(uintptr_t)sgx_ecall_fileRandomInspector_random_inspect, 0, 0},
		{(void*)(uintptr_t)sgx_ecall_fileRandomInspector_validate_file, 0, 0},
		{(void*)(uintptr_t)sgx_ecall_fileValidator_validate_file, 0, 0},
		{(void*)(uintptr_t)sgx_ecall_fileValidator_validate_chunk, 0, 0},
		{(void*)(uintptr_t)sgx_ecall_fileValidator_validate_block, 0, 0},
		{(void*)(uintptr_t)sgx_ecall_reporter_send_storage_proof, 0, 0},
		{(void*)(uintptr_t)sgx_ecall_attester_enter_network, 0, 0},
		{(void*)(uintptr_t)sgx_ecall_plotScheduler_plot_increase, 0, 0},
		{(void*)(uintptr_t)sgx_ecall_plotScheduler_set_remaining_plot_task, 0, 0},
		{(void*)(uintptr_t)sgx_ecall_plotScheduler_change_plot_task, 0, 0},
	}
};

SGX_EXTERNC const struct {
	size_t nr_ocall;
	uint8_t entry_table[27][27];
} g_dyn_entry_table = {
	27,
	{
		{0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, },
		{0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, },
		{0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, },
		{0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, },
		{0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, },
		{0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, },
		{0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, },
		{0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, },
		{0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, },
		{0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, },
		{0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, },
		{0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, },
		{0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, },
		{0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, },
		{0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, },
		{0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, },
		{0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, },
		{0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, },
		{0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, },
		{0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, },
		{0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, },
		{0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, },
		{0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, },
		{0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, },
		{0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, },
		{0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, },
		{0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, },
	}
};


sgx_status_t SGX_CDECL say_hello(void)
{
	sgx_status_t status = SGX_SUCCESS;
	status = sgx_ocall(0, NULL);

	return status;
}
sgx_status_t SGX_CDECL ocall_free_buffer(OmniStatus* retval, uint8_t** buffer)
{
	sgx_status_t status = SGX_SUCCESS;
	size_t _len_buffer = sizeof(uint8_t*);

	ms_ocall_free_buffer_t* ms = NULL;
	size_t ocalloc_size = sizeof(ms_ocall_free_buffer_t);
	void *__tmp = NULL;


	CHECK_ENCLAVE_POINTER(buffer, _len_buffer);

	if (ADD_ASSIGN_OVERFLOW(ocalloc_size, (buffer != NULL) ? _len_buffer : 0))
		return SGX_ERROR_INVALID_PARAMETER;

	__tmp = sgx_ocalloc(ocalloc_size);
	if (__tmp == NULL) {
		sgx_ocfree();
		return SGX_ERROR_UNEXPECTED;
	}
	ms = (ms_ocall_free_buffer_t*)__tmp;
	__tmp = (void *)((size_t)__tmp + sizeof(ms_ocall_free_buffer_t));
	ocalloc_size -= sizeof(ms_ocall_free_buffer_t);

	if (buffer != NULL) {
		ms->ms_buffer = (uint8_t**)__tmp;
		if (_len_buffer % sizeof(*buffer) != 0) {
			sgx_ocfree();
			return SGX_ERROR_INVALID_PARAMETER;
		}
		if (memcpy_s(__tmp, ocalloc_size, buffer, _len_buffer)) {
			sgx_ocfree();
			return SGX_ERROR_UNEXPECTED;
		}
		__tmp = (void *)((size_t)__tmp + _len_buffer);
		ocalloc_size -= _len_buffer;
	} else {
		ms->ms_buffer = NULL;
	}
	
	status = sgx_ocall(1, ms);

	if (status == SGX_SUCCESS) {
		if (retval) *retval = ms->ms_retval;
	}
	sgx_ocfree();
	return status;
}

sgx_status_t SGX_CDECL ocall_sleep(uint32_t m_s)
{
	sgx_status_t status = SGX_SUCCESS;

	ms_ocall_sleep_t* ms = NULL;
	size_t ocalloc_size = sizeof(ms_ocall_sleep_t);
	void *__tmp = NULL;


	__tmp = sgx_ocalloc(ocalloc_size);
	if (__tmp == NULL) {
		sgx_ocfree();
		return SGX_ERROR_UNEXPECTED;
	}
	ms = (ms_ocall_sleep_t*)__tmp;
	__tmp = (void *)((size_t)__tmp + sizeof(ms_ocall_sleep_t));
	ocalloc_size -= sizeof(ms_ocall_sleep_t);

	ms->ms_m_s = m_s;
	status = sgx_ocall(2, ms);

	if (status == SGX_SUCCESS) {
	}
	sgx_ocfree();
	return status;
}

sgx_status_t SGX_CDECL ocall_fileUtils_create_directory(OmniStatus* retval, const char* path)
{
	sgx_status_t status = SGX_SUCCESS;
	size_t _len_path = path ? strlen(path) + 1 : 0;

	ms_ocall_fileUtils_create_directory_t* ms = NULL;
	size_t ocalloc_size = sizeof(ms_ocall_fileUtils_create_directory_t);
	void *__tmp = NULL;


	CHECK_ENCLAVE_POINTER(path, _len_path);

	if (ADD_ASSIGN_OVERFLOW(ocalloc_size, (path != NULL) ? _len_path : 0))
		return SGX_ERROR_INVALID_PARAMETER;

	__tmp = sgx_ocalloc(ocalloc_size);
	if (__tmp == NULL) {
		sgx_ocfree();
		return SGX_ERROR_UNEXPECTED;
	}
	ms = (ms_ocall_fileUtils_create_directory_t*)__tmp;
	__tmp = (void *)((size_t)__tmp + sizeof(ms_ocall_fileUtils_create_directory_t));
	ocalloc_size -= sizeof(ms_ocall_fileUtils_create_directory_t);

	if (path != NULL) {
		ms->ms_path = (const char*)__tmp;
		if (_len_path % sizeof(*path) != 0) {
			sgx_ocfree();
			return SGX_ERROR_INVALID_PARAMETER;
		}
		if (memcpy_s(__tmp, ocalloc_size, path, _len_path)) {
			sgx_ocfree();
			return SGX_ERROR_UNEXPECTED;
		}
		__tmp = (void *)((size_t)__tmp + _len_path);
		ocalloc_size -= _len_path;
	} else {
		ms->ms_path = NULL;
	}
	
	status = sgx_ocall(3, ms);

	if (status == SGX_SUCCESS) {
		if (retval) *retval = ms->ms_retval;
	}
	sgx_ocfree();
	return status;
}

sgx_status_t SGX_CDECL ocall_fileUtils_write_file(OmniStatus* retval, const char* path, uint8_t* data, size_t data_size)
{
	sgx_status_t status = SGX_SUCCESS;
	size_t _len_path = path ? strlen(path) + 1 : 0;
	size_t _len_data = data_size;

	ms_ocall_fileUtils_write_file_t* ms = NULL;
	size_t ocalloc_size = sizeof(ms_ocall_fileUtils_write_file_t);
	void *__tmp = NULL;


	CHECK_ENCLAVE_POINTER(path, _len_path);
	CHECK_ENCLAVE_POINTER(data, _len_data);

	if (ADD_ASSIGN_OVERFLOW(ocalloc_size, (path != NULL) ? _len_path : 0))
		return SGX_ERROR_INVALID_PARAMETER;
	if (ADD_ASSIGN_OVERFLOW(ocalloc_size, (data != NULL) ? _len_data : 0))
		return SGX_ERROR_INVALID_PARAMETER;

	__tmp = sgx_ocalloc(ocalloc_size);
	if (__tmp == NULL) {
		sgx_ocfree();
		return SGX_ERROR_UNEXPECTED;
	}
	ms = (ms_ocall_fileUtils_write_file_t*)__tmp;
	__tmp = (void *)((size_t)__tmp + sizeof(ms_ocall_fileUtils_write_file_t));
	ocalloc_size -= sizeof(ms_ocall_fileUtils_write_file_t);

	if (path != NULL) {
		ms->ms_path = (const char*)__tmp;
		if (_len_path % sizeof(*path) != 0) {
			sgx_ocfree();
			return SGX_ERROR_INVALID_PARAMETER;
		}
		if (memcpy_s(__tmp, ocalloc_size, path, _len_path)) {
			sgx_ocfree();
			return SGX_ERROR_UNEXPECTED;
		}
		__tmp = (void *)((size_t)__tmp + _len_path);
		ocalloc_size -= _len_path;
	} else {
		ms->ms_path = NULL;
	}
	
	if (data != NULL) {
		ms->ms_data = (uint8_t*)__tmp;
		if (_len_data % sizeof(*data) != 0) {
			sgx_ocfree();
			return SGX_ERROR_INVALID_PARAMETER;
		}
		if (memcpy_s(__tmp, ocalloc_size, data, _len_data)) {
			sgx_ocfree();
			return SGX_ERROR_UNEXPECTED;
		}
		__tmp = (void *)((size_t)__tmp + _len_data);
		ocalloc_size -= _len_data;
	} else {
		ms->ms_data = NULL;
	}
	
	ms->ms_data_size = data_size;
	status = sgx_ocall(4, ms);

	if (status == SGX_SUCCESS) {
		if (retval) *retval = ms->ms_retval;
	}
	sgx_ocfree();
	return status;
}

sgx_status_t SGX_CDECL ocall_fileUtils_get_file(OmniStatus* retval, const char* path, uint8_t** data, uint32_t* data_size)
{
	sgx_status_t status = SGX_SUCCESS;
	size_t _len_path = path ? strlen(path) + 1 : 0;
	size_t _len_data = sizeof(uint8_t*);
	size_t _len_data_size = sizeof(uint32_t);

	ms_ocall_fileUtils_get_file_t* ms = NULL;
	size_t ocalloc_size = sizeof(ms_ocall_fileUtils_get_file_t);
	void *__tmp = NULL;

	void *__tmp_data = NULL;
	void *__tmp_data_size = NULL;

	CHECK_ENCLAVE_POINTER(path, _len_path);
	CHECK_ENCLAVE_POINTER(data, _len_data);
	CHECK_ENCLAVE_POINTER(data_size, _len_data_size);

	if (ADD_ASSIGN_OVERFLOW(ocalloc_size, (path != NULL) ? _len_path : 0))
		return SGX_ERROR_INVALID_PARAMETER;
	if (ADD_ASSIGN_OVERFLOW(ocalloc_size, (data != NULL) ? _len_data : 0))
		return SGX_ERROR_INVALID_PARAMETER;
	if (ADD_ASSIGN_OVERFLOW(ocalloc_size, (data_size != NULL) ? _len_data_size : 0))
		return SGX_ERROR_INVALID_PARAMETER;

	__tmp = sgx_ocalloc(ocalloc_size);
	if (__tmp == NULL) {
		sgx_ocfree();
		return SGX_ERROR_UNEXPECTED;
	}
	ms = (ms_ocall_fileUtils_get_file_t*)__tmp;
	__tmp = (void *)((size_t)__tmp + sizeof(ms_ocall_fileUtils_get_file_t));
	ocalloc_size -= sizeof(ms_ocall_fileUtils_get_file_t);

	if (path != NULL) {
		ms->ms_path = (const char*)__tmp;
		if (_len_path % sizeof(*path) != 0) {
			sgx_ocfree();
			return SGX_ERROR_INVALID_PARAMETER;
		}
		if (memcpy_s(__tmp, ocalloc_size, path, _len_path)) {
			sgx_ocfree();
			return SGX_ERROR_UNEXPECTED;
		}
		__tmp = (void *)((size_t)__tmp + _len_path);
		ocalloc_size -= _len_path;
	} else {
		ms->ms_path = NULL;
	}
	
	if (data != NULL) {
		ms->ms_data = (uint8_t**)__tmp;
		__tmp_data = __tmp;
		if (_len_data % sizeof(*data) != 0) {
			sgx_ocfree();
			return SGX_ERROR_INVALID_PARAMETER;
		}
		memset(__tmp_data, 0, _len_data);
		__tmp = (void *)((size_t)__tmp + _len_data);
		ocalloc_size -= _len_data;
	} else {
		ms->ms_data = NULL;
	}
	
	if (data_size != NULL) {
		ms->ms_data_size = (uint32_t*)__tmp;
		__tmp_data_size = __tmp;
		if (_len_data_size % sizeof(*data_size) != 0) {
			sgx_ocfree();
			return SGX_ERROR_INVALID_PARAMETER;
		}
		memset(__tmp_data_size, 0, _len_data_size);
		__tmp = (void *)((size_t)__tmp + _len_data_size);
		ocalloc_size -= _len_data_size;
	} else {
		ms->ms_data_size = NULL;
	}
	
	status = sgx_ocall(5, ms);

	if (status == SGX_SUCCESS) {
		if (retval) *retval = ms->ms_retval;
		if (data) {
			if (memcpy_s((void*)data, _len_data, __tmp_data, _len_data)) {
				sgx_ocfree();
				return SGX_ERROR_UNEXPECTED;
			}
		}
		if (data_size) {
			if (memcpy_s((void*)data_size, _len_data_size, __tmp_data_size, _len_data_size)) {
				sgx_ocfree();
				return SGX_ERROR_UNEXPECTED;
			}
		}
	}
	sgx_ocfree();
	return status;
}

sgx_status_t SGX_CDECL ocall_fileUtils_remove_file(OmniStatus* retval, const char* path)
{
	sgx_status_t status = SGX_SUCCESS;
	size_t _len_path = path ? strlen(path) + 1 : 0;

	ms_ocall_fileUtils_remove_file_t* ms = NULL;
	size_t ocalloc_size = sizeof(ms_ocall_fileUtils_remove_file_t);
	void *__tmp = NULL;


	CHECK_ENCLAVE_POINTER(path, _len_path);

	if (ADD_ASSIGN_OVERFLOW(ocalloc_size, (path != NULL) ? _len_path : 0))
		return SGX_ERROR_INVALID_PARAMETER;

	__tmp = sgx_ocalloc(ocalloc_size);
	if (__tmp == NULL) {
		sgx_ocfree();
		return SGX_ERROR_UNEXPECTED;
	}
	ms = (ms_ocall_fileUtils_remove_file_t*)__tmp;
	__tmp = (void *)((size_t)__tmp + sizeof(ms_ocall_fileUtils_remove_file_t));
	ocalloc_size -= sizeof(ms_ocall_fileUtils_remove_file_t);

	if (path != NULL) {
		ms->ms_path = (const char*)__tmp;
		if (_len_path % sizeof(*path) != 0) {
			sgx_ocfree();
			return SGX_ERROR_INVALID_PARAMETER;
		}
		if (memcpy_s(__tmp, ocalloc_size, path, _len_path)) {
			sgx_ocfree();
			return SGX_ERROR_UNEXPECTED;
		}
		__tmp = (void *)((size_t)__tmp + _len_path);
		ocalloc_size -= _len_path;
	} else {
		ms->ms_path = NULL;
	}
	
	status = sgx_ocall(6, ms);

	if (status == SGX_SUCCESS) {
		if (retval) *retval = ms->ms_retval;
	}
	sgx_ocfree();
	return status;
}

sgx_status_t SGX_CDECL ocall_fileUtils_remove_directory(OmniStatus* retval, const char* path)
{
	sgx_status_t status = SGX_SUCCESS;
	size_t _len_path = path ? strlen(path) + 1 : 0;

	ms_ocall_fileUtils_remove_directory_t* ms = NULL;
	size_t ocalloc_size = sizeof(ms_ocall_fileUtils_remove_directory_t);
	void *__tmp = NULL;


	CHECK_ENCLAVE_POINTER(path, _len_path);

	if (ADD_ASSIGN_OVERFLOW(ocalloc_size, (path != NULL) ? _len_path : 0))
		return SGX_ERROR_INVALID_PARAMETER;

	__tmp = sgx_ocalloc(ocalloc_size);
	if (__tmp == NULL) {
		sgx_ocfree();
		return SGX_ERROR_UNEXPECTED;
	}
	ms = (ms_ocall_fileUtils_remove_directory_t*)__tmp;
	__tmp = (void *)((size_t)__tmp + sizeof(ms_ocall_fileUtils_remove_directory_t));
	ocalloc_size -= sizeof(ms_ocall_fileUtils_remove_directory_t);

	if (path != NULL) {
		ms->ms_path = (const char*)__tmp;
		if (_len_path % sizeof(*path) != 0) {
			sgx_ocfree();
			return SGX_ERROR_INVALID_PARAMETER;
		}
		if (memcpy_s(__tmp, ocalloc_size, path, _len_path)) {
			sgx_ocfree();
			return SGX_ERROR_UNEXPECTED;
		}
		__tmp = (void *)((size_t)__tmp + _len_path);
		ocalloc_size -= _len_path;
	} else {
		ms->ms_path = NULL;
	}
	
	status = sgx_ocall(7, ms);

	if (status == SGX_SUCCESS) {
		if (retval) *retval = ms->ms_retval;
	}
	sgx_ocfree();
	return status;
}

sgx_status_t SGX_CDECL ocall_fileUtils_rename(OmniStatus* retval, const char* old_path, const char* new_path)
{
	sgx_status_t status = SGX_SUCCESS;
	size_t _len_old_path = old_path ? strlen(old_path) + 1 : 0;
	size_t _len_new_path = new_path ? strlen(new_path) + 1 : 0;

	ms_ocall_fileUtils_rename_t* ms = NULL;
	size_t ocalloc_size = sizeof(ms_ocall_fileUtils_rename_t);
	void *__tmp = NULL;


	CHECK_ENCLAVE_POINTER(old_path, _len_old_path);
	CHECK_ENCLAVE_POINTER(new_path, _len_new_path);

	if (ADD_ASSIGN_OVERFLOW(ocalloc_size, (old_path != NULL) ? _len_old_path : 0))
		return SGX_ERROR_INVALID_PARAMETER;
	if (ADD_ASSIGN_OVERFLOW(ocalloc_size, (new_path != NULL) ? _len_new_path : 0))
		return SGX_ERROR_INVALID_PARAMETER;

	__tmp = sgx_ocalloc(ocalloc_size);
	if (__tmp == NULL) {
		sgx_ocfree();
		return SGX_ERROR_UNEXPECTED;
	}
	ms = (ms_ocall_fileUtils_rename_t*)__tmp;
	__tmp = (void *)((size_t)__tmp + sizeof(ms_ocall_fileUtils_rename_t));
	ocalloc_size -= sizeof(ms_ocall_fileUtils_rename_t);

	if (old_path != NULL) {
		ms->ms_old_path = (const char*)__tmp;
		if (_len_old_path % sizeof(*old_path) != 0) {
			sgx_ocfree();
			return SGX_ERROR_INVALID_PARAMETER;
		}
		if (memcpy_s(__tmp, ocalloc_size, old_path, _len_old_path)) {
			sgx_ocfree();
			return SGX_ERROR_UNEXPECTED;
		}
		__tmp = (void *)((size_t)__tmp + _len_old_path);
		ocalloc_size -= _len_old_path;
	} else {
		ms->ms_old_path = NULL;
	}
	
	if (new_path != NULL) {
		ms->ms_new_path = (const char*)__tmp;
		if (_len_new_path % sizeof(*new_path) != 0) {
			sgx_ocfree();
			return SGX_ERROR_INVALID_PARAMETER;
		}
		if (memcpy_s(__tmp, ocalloc_size, new_path, _len_new_path)) {
			sgx_ocfree();
			return SGX_ERROR_UNEXPECTED;
		}
		__tmp = (void *)((size_t)__tmp + _len_new_path);
		ocalloc_size -= _len_new_path;
	} else {
		ms->ms_new_path = NULL;
	}
	
	status = sgx_ocall(8, ms);

	if (status == SGX_SUCCESS) {
		if (retval) *retval = ms->ms_retval;
	}
	sgx_ocfree();
	return status;
}

sgx_status_t SGX_CDECL ocall_ipfs_get_block(OmniStatus* retval, const char* cid, uint8_t** data, uint32_t* size)
{
	sgx_status_t status = SGX_SUCCESS;
	size_t _len_cid = cid ? strlen(cid) + 1 : 0;
	size_t _len_data = sizeof(uint8_t*);
	size_t _len_size = sizeof(uint32_t);

	ms_ocall_ipfs_get_block_t* ms = NULL;
	size_t ocalloc_size = sizeof(ms_ocall_ipfs_get_block_t);
	void *__tmp = NULL;

	void *__tmp_data = NULL;
	void *__tmp_size = NULL;

	CHECK_ENCLAVE_POINTER(cid, _len_cid);
	CHECK_ENCLAVE_POINTER(data, _len_data);
	CHECK_ENCLAVE_POINTER(size, _len_size);

	if (ADD_ASSIGN_OVERFLOW(ocalloc_size, (cid != NULL) ? _len_cid : 0))
		return SGX_ERROR_INVALID_PARAMETER;
	if (ADD_ASSIGN_OVERFLOW(ocalloc_size, (data != NULL) ? _len_data : 0))
		return SGX_ERROR_INVALID_PARAMETER;
	if (ADD_ASSIGN_OVERFLOW(ocalloc_size, (size != NULL) ? _len_size : 0))
		return SGX_ERROR_INVALID_PARAMETER;

	__tmp = sgx_ocalloc(ocalloc_size);
	if (__tmp == NULL) {
		sgx_ocfree();
		return SGX_ERROR_UNEXPECTED;
	}
	ms = (ms_ocall_ipfs_get_block_t*)__tmp;
	__tmp = (void *)((size_t)__tmp + sizeof(ms_ocall_ipfs_get_block_t));
	ocalloc_size -= sizeof(ms_ocall_ipfs_get_block_t);

	if (cid != NULL) {
		ms->ms_cid = (const char*)__tmp;
		if (_len_cid % sizeof(*cid) != 0) {
			sgx_ocfree();
			return SGX_ERROR_INVALID_PARAMETER;
		}
		if (memcpy_s(__tmp, ocalloc_size, cid, _len_cid)) {
			sgx_ocfree();
			return SGX_ERROR_UNEXPECTED;
		}
		__tmp = (void *)((size_t)__tmp + _len_cid);
		ocalloc_size -= _len_cid;
	} else {
		ms->ms_cid = NULL;
	}
	
	if (data != NULL) {
		ms->ms_data = (uint8_t**)__tmp;
		__tmp_data = __tmp;
		if (_len_data % sizeof(*data) != 0) {
			sgx_ocfree();
			return SGX_ERROR_INVALID_PARAMETER;
		}
		memset(__tmp_data, 0, _len_data);
		__tmp = (void *)((size_t)__tmp + _len_data);
		ocalloc_size -= _len_data;
	} else {
		ms->ms_data = NULL;
	}
	
	if (size != NULL) {
		ms->ms_size = (uint32_t*)__tmp;
		__tmp_size = __tmp;
		if (_len_size % sizeof(*size) != 0) {
			sgx_ocfree();
			return SGX_ERROR_INVALID_PARAMETER;
		}
		memset(__tmp_size, 0, _len_size);
		__tmp = (void *)((size_t)__tmp + _len_size);
		ocalloc_size -= _len_size;
	} else {
		ms->ms_size = NULL;
	}
	
	status = sgx_ocall(9, ms);

	if (status == SGX_SUCCESS) {
		if (retval) *retval = ms->ms_retval;
		if (data) {
			if (memcpy_s((void*)data, _len_data, __tmp_data, _len_data)) {
				sgx_ocfree();
				return SGX_ERROR_UNEXPECTED;
			}
		}
		if (size) {
			if (memcpy_s((void*)size, _len_size, __tmp_size, _len_size)) {
				sgx_ocfree();
				return SGX_ERROR_UNEXPECTED;
			}
		}
	}
	sgx_ocfree();
	return status;
}

sgx_status_t SGX_CDECL ocall_ipfs_del(OmniStatus* retval, const char* cid)
{
	sgx_status_t status = SGX_SUCCESS;
	size_t _len_cid = cid ? strlen(cid) + 1 : 0;

	ms_ocall_ipfs_del_t* ms = NULL;
	size_t ocalloc_size = sizeof(ms_ocall_ipfs_del_t);
	void *__tmp = NULL;


	CHECK_ENCLAVE_POINTER(cid, _len_cid);

	if (ADD_ASSIGN_OVERFLOW(ocalloc_size, (cid != NULL) ? _len_cid : 0))
		return SGX_ERROR_INVALID_PARAMETER;

	__tmp = sgx_ocalloc(ocalloc_size);
	if (__tmp == NULL) {
		sgx_ocfree();
		return SGX_ERROR_UNEXPECTED;
	}
	ms = (ms_ocall_ipfs_del_t*)__tmp;
	__tmp = (void *)((size_t)__tmp + sizeof(ms_ocall_ipfs_del_t));
	ocalloc_size -= sizeof(ms_ocall_ipfs_del_t);

	if (cid != NULL) {
		ms->ms_cid = (const char*)__tmp;
		if (_len_cid % sizeof(*cid) != 0) {
			sgx_ocfree();
			return SGX_ERROR_INVALID_PARAMETER;
		}
		if (memcpy_s(__tmp, ocalloc_size, cid, _len_cid)) {
			sgx_ocfree();
			return SGX_ERROR_UNEXPECTED;
		}
		__tmp = (void *)((size_t)__tmp + _len_cid);
		ocalloc_size -= _len_cid;
	} else {
		ms->ms_cid = NULL;
	}
	
	status = sgx_ocall(10, ms);

	if (status == SGX_SUCCESS) {
		if (retval) *retval = ms->ms_retval;
	}
	sgx_ocfree();
	return status;
}

sgx_status_t SGX_CDECL ocall_ipfs_is_online(int* retval)
{
	sgx_status_t status = SGX_SUCCESS;

	ms_ocall_ipfs_is_online_t* ms = NULL;
	size_t ocalloc_size = sizeof(ms_ocall_ipfs_is_online_t);
	void *__tmp = NULL;


	__tmp = sgx_ocalloc(ocalloc_size);
	if (__tmp == NULL) {
		sgx_ocfree();
		return SGX_ERROR_UNEXPECTED;
	}
	ms = (ms_ocall_ipfs_is_online_t*)__tmp;
	__tmp = (void *)((size_t)__tmp + sizeof(ms_ocall_ipfs_is_online_t));
	ocalloc_size -= sizeof(ms_ocall_ipfs_is_online_t);

	status = sgx_ocall(11, ms);

	if (status == SGX_SUCCESS) {
		if (retval) *retval = ms->ms_retval;
	}
	sgx_ocfree();
	return status;
}

sgx_status_t SGX_CDECL ocall_database_put(OmniStatus* retval, const char* key, uint8_t* value, size_t value_size)
{
	sgx_status_t status = SGX_SUCCESS;
	size_t _len_key = key ? strlen(key) + 1 : 0;
	size_t _len_value = value_size;

	ms_ocall_database_put_t* ms = NULL;
	size_t ocalloc_size = sizeof(ms_ocall_database_put_t);
	void *__tmp = NULL;


	CHECK_ENCLAVE_POINTER(key, _len_key);
	CHECK_ENCLAVE_POINTER(value, _len_value);

	if (ADD_ASSIGN_OVERFLOW(ocalloc_size, (key != NULL) ? _len_key : 0))
		return SGX_ERROR_INVALID_PARAMETER;
	if (ADD_ASSIGN_OVERFLOW(ocalloc_size, (value != NULL) ? _len_value : 0))
		return SGX_ERROR_INVALID_PARAMETER;

	__tmp = sgx_ocalloc(ocalloc_size);
	if (__tmp == NULL) {
		sgx_ocfree();
		return SGX_ERROR_UNEXPECTED;
	}
	ms = (ms_ocall_database_put_t*)__tmp;
	__tmp = (void *)((size_t)__tmp + sizeof(ms_ocall_database_put_t));
	ocalloc_size -= sizeof(ms_ocall_database_put_t);

	if (key != NULL) {
		ms->ms_key = (const char*)__tmp;
		if (_len_key % sizeof(*key) != 0) {
			sgx_ocfree();
			return SGX_ERROR_INVALID_PARAMETER;
		}
		if (memcpy_s(__tmp, ocalloc_size, key, _len_key)) {
			sgx_ocfree();
			return SGX_ERROR_UNEXPECTED;
		}
		__tmp = (void *)((size_t)__tmp + _len_key);
		ocalloc_size -= _len_key;
	} else {
		ms->ms_key = NULL;
	}
	
	if (value != NULL) {
		ms->ms_value = (uint8_t*)__tmp;
		if (_len_value % sizeof(*value) != 0) {
			sgx_ocfree();
			return SGX_ERROR_INVALID_PARAMETER;
		}
		if (memcpy_s(__tmp, ocalloc_size, value, _len_value)) {
			sgx_ocfree();
			return SGX_ERROR_UNEXPECTED;
		}
		__tmp = (void *)((size_t)__tmp + _len_value);
		ocalloc_size -= _len_value;
	} else {
		ms->ms_value = NULL;
	}
	
	ms->ms_value_size = value_size;
	status = sgx_ocall(12, ms);

	if (status == SGX_SUCCESS) {
		if (retval) *retval = ms->ms_retval;
	}
	sgx_ocfree();
	return status;
}

sgx_status_t SGX_CDECL ocall_database_get(OmniStatus* retval, const char* key, uint8_t** data, size_t* size)
{
	sgx_status_t status = SGX_SUCCESS;
	size_t _len_key = key ? strlen(key) + 1 : 0;
	size_t _len_data = sizeof(uint8_t*);
	size_t _len_size = sizeof(size_t);

	ms_ocall_database_get_t* ms = NULL;
	size_t ocalloc_size = sizeof(ms_ocall_database_get_t);
	void *__tmp = NULL;

	void *__tmp_data = NULL;
	void *__tmp_size = NULL;

	CHECK_ENCLAVE_POINTER(key, _len_key);
	CHECK_ENCLAVE_POINTER(data, _len_data);
	CHECK_ENCLAVE_POINTER(size, _len_size);

	if (ADD_ASSIGN_OVERFLOW(ocalloc_size, (key != NULL) ? _len_key : 0))
		return SGX_ERROR_INVALID_PARAMETER;
	if (ADD_ASSIGN_OVERFLOW(ocalloc_size, (data != NULL) ? _len_data : 0))
		return SGX_ERROR_INVALID_PARAMETER;
	if (ADD_ASSIGN_OVERFLOW(ocalloc_size, (size != NULL) ? _len_size : 0))
		return SGX_ERROR_INVALID_PARAMETER;

	__tmp = sgx_ocalloc(ocalloc_size);
	if (__tmp == NULL) {
		sgx_ocfree();
		return SGX_ERROR_UNEXPECTED;
	}
	ms = (ms_ocall_database_get_t*)__tmp;
	__tmp = (void *)((size_t)__tmp + sizeof(ms_ocall_database_get_t));
	ocalloc_size -= sizeof(ms_ocall_database_get_t);

	if (key != NULL) {
		ms->ms_key = (const char*)__tmp;
		if (_len_key % sizeof(*key) != 0) {
			sgx_ocfree();
			return SGX_ERROR_INVALID_PARAMETER;
		}
		if (memcpy_s(__tmp, ocalloc_size, key, _len_key)) {
			sgx_ocfree();
			return SGX_ERROR_UNEXPECTED;
		}
		__tmp = (void *)((size_t)__tmp + _len_key);
		ocalloc_size -= _len_key;
	} else {
		ms->ms_key = NULL;
	}
	
	if (data != NULL) {
		ms->ms_data = (uint8_t**)__tmp;
		__tmp_data = __tmp;
		if (_len_data % sizeof(*data) != 0) {
			sgx_ocfree();
			return SGX_ERROR_INVALID_PARAMETER;
		}
		memset(__tmp_data, 0, _len_data);
		__tmp = (void *)((size_t)__tmp + _len_data);
		ocalloc_size -= _len_data;
	} else {
		ms->ms_data = NULL;
	}
	
	if (size != NULL) {
		ms->ms_size = (size_t*)__tmp;
		__tmp_size = __tmp;
		if (_len_size % sizeof(*size) != 0) {
			sgx_ocfree();
			return SGX_ERROR_INVALID_PARAMETER;
		}
		memset(__tmp_size, 0, _len_size);
		__tmp = (void *)((size_t)__tmp + _len_size);
		ocalloc_size -= _len_size;
	} else {
		ms->ms_size = NULL;
	}
	
	status = sgx_ocall(13, ms);

	if (status == SGX_SUCCESS) {
		if (retval) *retval = ms->ms_retval;
		if (data) {
			if (memcpy_s((void*)data, _len_data, __tmp_data, _len_data)) {
				sgx_ocfree();
				return SGX_ERROR_UNEXPECTED;
			}
		}
		if (size) {
			if (memcpy_s((void*)size, _len_size, __tmp_size, _len_size)) {
				sgx_ocfree();
				return SGX_ERROR_UNEXPECTED;
			}
		}
	}
	sgx_ocfree();
	return status;
}

sgx_status_t SGX_CDECL ocall_database_del(OmniStatus* retval, const char* key)
{
	sgx_status_t status = SGX_SUCCESS;
	size_t _len_key = key ? strlen(key) + 1 : 0;

	ms_ocall_database_del_t* ms = NULL;
	size_t ocalloc_size = sizeof(ms_ocall_database_del_t);
	void *__tmp = NULL;


	CHECK_ENCLAVE_POINTER(key, _len_key);

	if (ADD_ASSIGN_OVERFLOW(ocalloc_size, (key != NULL) ? _len_key : 0))
		return SGX_ERROR_INVALID_PARAMETER;

	__tmp = sgx_ocalloc(ocalloc_size);
	if (__tmp == NULL) {
		sgx_ocfree();
		return SGX_ERROR_UNEXPECTED;
	}
	ms = (ms_ocall_database_del_t*)__tmp;
	__tmp = (void *)((size_t)__tmp + sizeof(ms_ocall_database_del_t));
	ocalloc_size -= sizeof(ms_ocall_database_del_t);

	if (key != NULL) {
		ms->ms_key = (const char*)__tmp;
		if (_len_key % sizeof(*key) != 0) {
			sgx_ocfree();
			return SGX_ERROR_INVALID_PARAMETER;
		}
		if (memcpy_s(__tmp, ocalloc_size, key, _len_key)) {
			sgx_ocfree();
			return SGX_ERROR_UNEXPECTED;
		}
		__tmp = (void *)((size_t)__tmp + _len_key);
		ocalloc_size -= _len_key;
	} else {
		ms->ms_key = NULL;
	}
	
	status = sgx_ocall(14, ms);

	if (status == SGX_SUCCESS) {
		if (retval) *retval = ms->ms_retval;
	}
	sgx_ocfree();
	return status;
}

sgx_status_t SGX_CDECL ocall_log_error(const char* value)
{
	sgx_status_t status = SGX_SUCCESS;
	size_t _len_value = value ? strlen(value) + 1 : 0;

	ms_ocall_log_error_t* ms = NULL;
	size_t ocalloc_size = sizeof(ms_ocall_log_error_t);
	void *__tmp = NULL;


	CHECK_ENCLAVE_POINTER(value, _len_value);

	if (ADD_ASSIGN_OVERFLOW(ocalloc_size, (value != NULL) ? _len_value : 0))
		return SGX_ERROR_INVALID_PARAMETER;

	__tmp = sgx_ocalloc(ocalloc_size);
	if (__tmp == NULL) {
		sgx_ocfree();
		return SGX_ERROR_UNEXPECTED;
	}
	ms = (ms_ocall_log_error_t*)__tmp;
	__tmp = (void *)((size_t)__tmp + sizeof(ms_ocall_log_error_t));
	ocalloc_size -= sizeof(ms_ocall_log_error_t);

	if (value != NULL) {
		ms->ms_value = (const char*)__tmp;
		if (_len_value % sizeof(*value) != 0) {
			sgx_ocfree();
			return SGX_ERROR_INVALID_PARAMETER;
		}
		if (memcpy_s(__tmp, ocalloc_size, value, _len_value)) {
			sgx_ocfree();
			return SGX_ERROR_UNEXPECTED;
		}
		__tmp = (void *)((size_t)__tmp + _len_value);
		ocalloc_size -= _len_value;
	} else {
		ms->ms_value = NULL;
	}
	
	status = sgx_ocall(15, ms);

	if (status == SGX_SUCCESS) {
	}
	sgx_ocfree();
	return status;
}

sgx_status_t SGX_CDECL ocall_log_warn(const char* value)
{
	sgx_status_t status = SGX_SUCCESS;
	size_t _len_value = value ? strlen(value) + 1 : 0;

	ms_ocall_log_warn_t* ms = NULL;
	size_t ocalloc_size = sizeof(ms_ocall_log_warn_t);
	void *__tmp = NULL;


	CHECK_ENCLAVE_POINTER(value, _len_value);

	if (ADD_ASSIGN_OVERFLOW(ocalloc_size, (value != NULL) ? _len_value : 0))
		return SGX_ERROR_INVALID_PARAMETER;

	__tmp = sgx_ocalloc(ocalloc_size);
	if (__tmp == NULL) {
		sgx_ocfree();
		return SGX_ERROR_UNEXPECTED;
	}
	ms = (ms_ocall_log_warn_t*)__tmp;
	__tmp = (void *)((size_t)__tmp + sizeof(ms_ocall_log_warn_t));
	ocalloc_size -= sizeof(ms_ocall_log_warn_t);

	if (value != NULL) {
		ms->ms_value = (const char*)__tmp;
		if (_len_value % sizeof(*value) != 0) {
			sgx_ocfree();
			return SGX_ERROR_INVALID_PARAMETER;
		}
		if (memcpy_s(__tmp, ocalloc_size, value, _len_value)) {
			sgx_ocfree();
			return SGX_ERROR_UNEXPECTED;
		}
		__tmp = (void *)((size_t)__tmp + _len_value);
		ocalloc_size -= _len_value;
	} else {
		ms->ms_value = NULL;
	}
	
	status = sgx_ocall(16, ms);

	if (status == SGX_SUCCESS) {
	}
	sgx_ocfree();
	return status;
}

sgx_status_t SGX_CDECL ocall_log_info(const char* value)
{
	sgx_status_t status = SGX_SUCCESS;
	size_t _len_value = value ? strlen(value) + 1 : 0;

	ms_ocall_log_info_t* ms = NULL;
	size_t ocalloc_size = sizeof(ms_ocall_log_info_t);
	void *__tmp = NULL;


	CHECK_ENCLAVE_POINTER(value, _len_value);

	if (ADD_ASSIGN_OVERFLOW(ocalloc_size, (value != NULL) ? _len_value : 0))
		return SGX_ERROR_INVALID_PARAMETER;

	__tmp = sgx_ocalloc(ocalloc_size);
	if (__tmp == NULL) {
		sgx_ocfree();
		return SGX_ERROR_UNEXPECTED;
	}
	ms = (ms_ocall_log_info_t*)__tmp;
	__tmp = (void *)((size_t)__tmp + sizeof(ms_ocall_log_info_t));
	ocalloc_size -= sizeof(ms_ocall_log_info_t);

	if (value != NULL) {
		ms->ms_value = (const char*)__tmp;
		if (_len_value % sizeof(*value) != 0) {
			sgx_ocfree();
			return SGX_ERROR_INVALID_PARAMETER;
		}
		if (memcpy_s(__tmp, ocalloc_size, value, _len_value)) {
			sgx_ocfree();
			return SGX_ERROR_UNEXPECTED;
		}
		__tmp = (void *)((size_t)__tmp + _len_value);
		ocalloc_size -= _len_value;
	} else {
		ms->ms_value = NULL;
	}
	
	status = sgx_ocall(17, ms);

	if (status == SGX_SUCCESS) {
	}
	sgx_ocfree();
	return status;
}

sgx_status_t SGX_CDECL ocall_log_debug(const char* value)
{
	sgx_status_t status = SGX_SUCCESS;
	size_t _len_value = value ? strlen(value) + 1 : 0;

	ms_ocall_log_debug_t* ms = NULL;
	size_t ocalloc_size = sizeof(ms_ocall_log_debug_t);
	void *__tmp = NULL;


	CHECK_ENCLAVE_POINTER(value, _len_value);

	if (ADD_ASSIGN_OVERFLOW(ocalloc_size, (value != NULL) ? _len_value : 0))
		return SGX_ERROR_INVALID_PARAMETER;

	__tmp = sgx_ocalloc(ocalloc_size);
	if (__tmp == NULL) {
		sgx_ocfree();
		return SGX_ERROR_UNEXPECTED;
	}
	ms = (ms_ocall_log_debug_t*)__tmp;
	__tmp = (void *)((size_t)__tmp + sizeof(ms_ocall_log_debug_t));
	ocalloc_size -= sizeof(ms_ocall_log_debug_t);

	if (value != NULL) {
		ms->ms_value = (const char*)__tmp;
		if (_len_value % sizeof(*value) != 0) {
			sgx_ocfree();
			return SGX_ERROR_INVALID_PARAMETER;
		}
		if (memcpy_s(__tmp, ocalloc_size, value, _len_value)) {
			sgx_ocfree();
			return SGX_ERROR_UNEXPECTED;
		}
		__tmp = (void *)((size_t)__tmp + _len_value);
		ocalloc_size -= _len_value;
	} else {
		ms->ms_value = NULL;
	}
	
	status = sgx_ocall(18, ms);

	if (status == SGX_SUCCESS) {
	}
	sgx_ocfree();
	return status;
}

sgx_status_t SGX_CDECL ocall_attester_send_register_message(OmniStatus* retval, const char* register_info)
{
	sgx_status_t status = SGX_SUCCESS;
	size_t _len_register_info = register_info ? strlen(register_info) + 1 : 0;

	ms_ocall_attester_send_register_message_t* ms = NULL;
	size_t ocalloc_size = sizeof(ms_ocall_attester_send_register_message_t);
	void *__tmp = NULL;


	CHECK_ENCLAVE_POINTER(register_info, _len_register_info);

	if (ADD_ASSIGN_OVERFLOW(ocalloc_size, (register_info != NULL) ? _len_register_info : 0))
		return SGX_ERROR_INVALID_PARAMETER;

	__tmp = sgx_ocalloc(ocalloc_size);
	if (__tmp == NULL) {
		sgx_ocfree();
		return SGX_ERROR_UNEXPECTED;
	}
	ms = (ms_ocall_attester_send_register_message_t*)__tmp;
	__tmp = (void *)((size_t)__tmp + sizeof(ms_ocall_attester_send_register_message_t));
	ocalloc_size -= sizeof(ms_ocall_attester_send_register_message_t);

	if (register_info != NULL) {
		ms->ms_register_info = (const char*)__tmp;
		if (_len_register_info % sizeof(*register_info) != 0) {
			sgx_ocfree();
			return SGX_ERROR_INVALID_PARAMETER;
		}
		if (memcpy_s(__tmp, ocalloc_size, register_info, _len_register_info)) {
			sgx_ocfree();
			return SGX_ERROR_UNEXPECTED;
		}
		__tmp = (void *)((size_t)__tmp + _len_register_info);
		ocalloc_size -= _len_register_info;
	} else {
		ms->ms_register_info = NULL;
	}
	
	status = sgx_ocall(19, ms);

	if (status == SGX_SUCCESS) {
		if (retval) *retval = ms->ms_retval;
	}
	sgx_ocfree();
	return status;
}

sgx_status_t SGX_CDECL ocall_reporter_send_storage_proof(OmniStatus* retval, const char* proof)
{
	sgx_status_t status = SGX_SUCCESS;
	size_t _len_proof = proof ? strlen(proof) + 1 : 0;

	ms_ocall_reporter_send_storage_proof_t* ms = NULL;
	size_t ocalloc_size = sizeof(ms_ocall_reporter_send_storage_proof_t);
	void *__tmp = NULL;


	CHECK_ENCLAVE_POINTER(proof, _len_proof);

	if (ADD_ASSIGN_OVERFLOW(ocalloc_size, (proof != NULL) ? _len_proof : 0))
		return SGX_ERROR_INVALID_PARAMETER;

	__tmp = sgx_ocalloc(ocalloc_size);
	if (__tmp == NULL) {
		sgx_ocfree();
		return SGX_ERROR_UNEXPECTED;
	}
	ms = (ms_ocall_reporter_send_storage_proof_t*)__tmp;
	__tmp = (void *)((size_t)__tmp + sizeof(ms_ocall_reporter_send_storage_proof_t));
	ocalloc_size -= sizeof(ms_ocall_reporter_send_storage_proof_t);

	if (proof != NULL) {
		ms->ms_proof = (const char*)__tmp;
		if (_len_proof % sizeof(*proof) != 0) {
			sgx_ocfree();
			return SGX_ERROR_INVALID_PARAMETER;
		}
		if (memcpy_s(__tmp, ocalloc_size, proof, _len_proof)) {
			sgx_ocfree();
			return SGX_ERROR_UNEXPECTED;
		}
		__tmp = (void *)((size_t)__tmp + _len_proof);
		ocalloc_size -= _len_proof;
	} else {
		ms->ms_proof = NULL;
	}
	
	status = sgx_ocall(20, ms);

	if (status == SGX_SUCCESS) {
		if (retval) *retval = ms->ms_retval;
	}
	sgx_ocfree();
	return status;
}

sgx_status_t SGX_CDECL ocall_plot_do_plot(OmniStatus* retval, uint32_t plot_size)
{
	sgx_status_t status = SGX_SUCCESS;

	ms_ocall_plot_do_plot_t* ms = NULL;
	size_t ocalloc_size = sizeof(ms_ocall_plot_do_plot_t);
	void *__tmp = NULL;


	__tmp = sgx_ocalloc(ocalloc_size);
	if (__tmp == NULL) {
		sgx_ocfree();
		return SGX_ERROR_UNEXPECTED;
	}
	ms = (ms_ocall_plot_do_plot_t*)__tmp;
	__tmp = (void *)((size_t)__tmp + sizeof(ms_ocall_plot_do_plot_t));
	ocalloc_size -= sizeof(ms_ocall_plot_do_plot_t);

	ms->ms_plot_size = plot_size;
	status = sgx_ocall(21, ms);

	if (status == SGX_SUCCESS) {
		if (retval) *retval = ms->ms_retval;
	}
	sgx_ocfree();
	return status;
}

sgx_status_t SGX_CDECL sgx_oc_cpuidex(int cpuinfo[4], int leaf, int subleaf)
{
	sgx_status_t status = SGX_SUCCESS;
	size_t _len_cpuinfo = 4 * sizeof(int);

	ms_sgx_oc_cpuidex_t* ms = NULL;
	size_t ocalloc_size = sizeof(ms_sgx_oc_cpuidex_t);
	void *__tmp = NULL;

	void *__tmp_cpuinfo = NULL;

	CHECK_ENCLAVE_POINTER(cpuinfo, _len_cpuinfo);

	if (ADD_ASSIGN_OVERFLOW(ocalloc_size, (cpuinfo != NULL) ? _len_cpuinfo : 0))
		return SGX_ERROR_INVALID_PARAMETER;

	__tmp = sgx_ocalloc(ocalloc_size);
	if (__tmp == NULL) {
		sgx_ocfree();
		return SGX_ERROR_UNEXPECTED;
	}
	ms = (ms_sgx_oc_cpuidex_t*)__tmp;
	__tmp = (void *)((size_t)__tmp + sizeof(ms_sgx_oc_cpuidex_t));
	ocalloc_size -= sizeof(ms_sgx_oc_cpuidex_t);

	if (cpuinfo != NULL) {
		ms->ms_cpuinfo = (int*)__tmp;
		__tmp_cpuinfo = __tmp;
		if (_len_cpuinfo % sizeof(*cpuinfo) != 0) {
			sgx_ocfree();
			return SGX_ERROR_INVALID_PARAMETER;
		}
		memset(__tmp_cpuinfo, 0, _len_cpuinfo);
		__tmp = (void *)((size_t)__tmp + _len_cpuinfo);
		ocalloc_size -= _len_cpuinfo;
	} else {
		ms->ms_cpuinfo = NULL;
	}
	
	ms->ms_leaf = leaf;
	ms->ms_subleaf = subleaf;
	status = sgx_ocall(22, ms);

	if (status == SGX_SUCCESS) {
		if (cpuinfo) {
			if (memcpy_s((void*)cpuinfo, _len_cpuinfo, __tmp_cpuinfo, _len_cpuinfo)) {
				sgx_ocfree();
				return SGX_ERROR_UNEXPECTED;
			}
		}
	}
	sgx_ocfree();
	return status;
}

sgx_status_t SGX_CDECL sgx_thread_wait_untrusted_event_ocall(int* retval, const void* self)
{
	sgx_status_t status = SGX_SUCCESS;

	ms_sgx_thread_wait_untrusted_event_ocall_t* ms = NULL;
	size_t ocalloc_size = sizeof(ms_sgx_thread_wait_untrusted_event_ocall_t);
	void *__tmp = NULL;


	__tmp = sgx_ocalloc(ocalloc_size);
	if (__tmp == NULL) {
		sgx_ocfree();
		return SGX_ERROR_UNEXPECTED;
	}
	ms = (ms_sgx_thread_wait_untrusted_event_ocall_t*)__tmp;
	__tmp = (void *)((size_t)__tmp + sizeof(ms_sgx_thread_wait_untrusted_event_ocall_t));
	ocalloc_size -= sizeof(ms_sgx_thread_wait_untrusted_event_ocall_t);

	ms->ms_self = self;
	status = sgx_ocall(23, ms);

	if (status == SGX_SUCCESS) {
		if (retval) *retval = ms->ms_retval;
	}
	sgx_ocfree();
	return status;
}

sgx_status_t SGX_CDECL sgx_thread_set_untrusted_event_ocall(int* retval, const void* waiter)
{
	sgx_status_t status = SGX_SUCCESS;

	ms_sgx_thread_set_untrusted_event_ocall_t* ms = NULL;
	size_t ocalloc_size = sizeof(ms_sgx_thread_set_untrusted_event_ocall_t);
	void *__tmp = NULL;


	__tmp = sgx_ocalloc(ocalloc_size);
	if (__tmp == NULL) {
		sgx_ocfree();
		return SGX_ERROR_UNEXPECTED;
	}
	ms = (ms_sgx_thread_set_untrusted_event_ocall_t*)__tmp;
	__tmp = (void *)((size_t)__tmp + sizeof(ms_sgx_thread_set_untrusted_event_ocall_t));
	ocalloc_size -= sizeof(ms_sgx_thread_set_untrusted_event_ocall_t);

	ms->ms_waiter = waiter;
	status = sgx_ocall(24, ms);

	if (status == SGX_SUCCESS) {
		if (retval) *retval = ms->ms_retval;
	}
	sgx_ocfree();
	return status;
}

sgx_status_t SGX_CDECL sgx_thread_setwait_untrusted_events_ocall(int* retval, const void* waiter, const void* self)
{
	sgx_status_t status = SGX_SUCCESS;

	ms_sgx_thread_setwait_untrusted_events_ocall_t* ms = NULL;
	size_t ocalloc_size = sizeof(ms_sgx_thread_setwait_untrusted_events_ocall_t);
	void *__tmp = NULL;


	__tmp = sgx_ocalloc(ocalloc_size);
	if (__tmp == NULL) {
		sgx_ocfree();
		return SGX_ERROR_UNEXPECTED;
	}
	ms = (ms_sgx_thread_setwait_untrusted_events_ocall_t*)__tmp;
	__tmp = (void *)((size_t)__tmp + sizeof(ms_sgx_thread_setwait_untrusted_events_ocall_t));
	ocalloc_size -= sizeof(ms_sgx_thread_setwait_untrusted_events_ocall_t);

	ms->ms_waiter = waiter;
	ms->ms_self = self;
	status = sgx_ocall(25, ms);

	if (status == SGX_SUCCESS) {
		if (retval) *retval = ms->ms_retval;
	}
	sgx_ocfree();
	return status;
}

sgx_status_t SGX_CDECL sgx_thread_set_multiple_untrusted_events_ocall(int* retval, const void** waiters, size_t total)
{
	sgx_status_t status = SGX_SUCCESS;
	size_t _len_waiters = total * sizeof(void*);

	ms_sgx_thread_set_multiple_untrusted_events_ocall_t* ms = NULL;
	size_t ocalloc_size = sizeof(ms_sgx_thread_set_multiple_untrusted_events_ocall_t);
	void *__tmp = NULL;


	CHECK_ENCLAVE_POINTER(waiters, _len_waiters);

	if (ADD_ASSIGN_OVERFLOW(ocalloc_size, (waiters != NULL) ? _len_waiters : 0))
		return SGX_ERROR_INVALID_PARAMETER;

	__tmp = sgx_ocalloc(ocalloc_size);
	if (__tmp == NULL) {
		sgx_ocfree();
		return SGX_ERROR_UNEXPECTED;
	}
	ms = (ms_sgx_thread_set_multiple_untrusted_events_ocall_t*)__tmp;
	__tmp = (void *)((size_t)__tmp + sizeof(ms_sgx_thread_set_multiple_untrusted_events_ocall_t));
	ocalloc_size -= sizeof(ms_sgx_thread_set_multiple_untrusted_events_ocall_t);

	if (waiters != NULL) {
		ms->ms_waiters = (const void**)__tmp;
		if (_len_waiters % sizeof(*waiters) != 0) {
			sgx_ocfree();
			return SGX_ERROR_INVALID_PARAMETER;
		}
		if (memcpy_s(__tmp, ocalloc_size, waiters, _len_waiters)) {
			sgx_ocfree();
			return SGX_ERROR_UNEXPECTED;
		}
		__tmp = (void *)((size_t)__tmp + _len_waiters);
		ocalloc_size -= _len_waiters;
	} else {
		ms->ms_waiters = NULL;
	}
	
	ms->ms_total = total;
	status = sgx_ocall(26, ms);

	if (status == SGX_SUCCESS) {
		if (retval) *retval = ms->ms_retval;
	}
	sgx_ocfree();
	return status;
}

#ifdef _MSC_VER
#pragma warning(pop)
#endif
