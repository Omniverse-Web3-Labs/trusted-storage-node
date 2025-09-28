#include "enclave_u.h"
#include <errno.h>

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

static sgx_status_t SGX_CDECL enclave_say_hello(void* pms)
{
	if (pms != NULL) return SGX_ERROR_INVALID_PARAMETER;
	say_hello();
	return SGX_SUCCESS;
}

static sgx_status_t SGX_CDECL enclave_ocall_free_buffer(void* pms)
{
	ms_ocall_free_buffer_t* ms = SGX_CAST(ms_ocall_free_buffer_t*, pms);
	ms->ms_retval = ocall_free_buffer(ms->ms_buffer);

	return SGX_SUCCESS;
}

static sgx_status_t SGX_CDECL enclave_ocall_sleep(void* pms)
{
	ms_ocall_sleep_t* ms = SGX_CAST(ms_ocall_sleep_t*, pms);
	ocall_sleep(ms->ms_m_s);

	return SGX_SUCCESS;
}

static sgx_status_t SGX_CDECL enclave_ocall_fileUtils_create_directory(void* pms)
{
	ms_ocall_fileUtils_create_directory_t* ms = SGX_CAST(ms_ocall_fileUtils_create_directory_t*, pms);
	ms->ms_retval = ocall_fileUtils_create_directory(ms->ms_path);

	return SGX_SUCCESS;
}

static sgx_status_t SGX_CDECL enclave_ocall_fileUtils_write_file(void* pms)
{
	ms_ocall_fileUtils_write_file_t* ms = SGX_CAST(ms_ocall_fileUtils_write_file_t*, pms);
	ms->ms_retval = ocall_fileUtils_write_file(ms->ms_path, ms->ms_data, ms->ms_data_size);

	return SGX_SUCCESS;
}

static sgx_status_t SGX_CDECL enclave_ocall_fileUtils_get_file(void* pms)
{
	ms_ocall_fileUtils_get_file_t* ms = SGX_CAST(ms_ocall_fileUtils_get_file_t*, pms);
	ms->ms_retval = ocall_fileUtils_get_file(ms->ms_path, ms->ms_data, ms->ms_data_size);

	return SGX_SUCCESS;
}

static sgx_status_t SGX_CDECL enclave_ocall_fileUtils_remove_file(void* pms)
{
	ms_ocall_fileUtils_remove_file_t* ms = SGX_CAST(ms_ocall_fileUtils_remove_file_t*, pms);
	ms->ms_retval = ocall_fileUtils_remove_file(ms->ms_path);

	return SGX_SUCCESS;
}

static sgx_status_t SGX_CDECL enclave_ocall_fileUtils_remove_directory(void* pms)
{
	ms_ocall_fileUtils_remove_directory_t* ms = SGX_CAST(ms_ocall_fileUtils_remove_directory_t*, pms);
	ms->ms_retval = ocall_fileUtils_remove_directory(ms->ms_path);

	return SGX_SUCCESS;
}

static sgx_status_t SGX_CDECL enclave_ocall_fileUtils_rename(void* pms)
{
	ms_ocall_fileUtils_rename_t* ms = SGX_CAST(ms_ocall_fileUtils_rename_t*, pms);
	ms->ms_retval = ocall_fileUtils_rename(ms->ms_old_path, ms->ms_new_path);

	return SGX_SUCCESS;
}

static sgx_status_t SGX_CDECL enclave_ocall_ipfs_get_block(void* pms)
{
	ms_ocall_ipfs_get_block_t* ms = SGX_CAST(ms_ocall_ipfs_get_block_t*, pms);
	ms->ms_retval = ocall_ipfs_get_block(ms->ms_cid, ms->ms_data, ms->ms_size);

	return SGX_SUCCESS;
}

static sgx_status_t SGX_CDECL enclave_ocall_ipfs_del(void* pms)
{
	ms_ocall_ipfs_del_t* ms = SGX_CAST(ms_ocall_ipfs_del_t*, pms);
	ms->ms_retval = ocall_ipfs_del(ms->ms_cid);

	return SGX_SUCCESS;
}

static sgx_status_t SGX_CDECL enclave_ocall_ipfs_is_online(void* pms)
{
	ms_ocall_ipfs_is_online_t* ms = SGX_CAST(ms_ocall_ipfs_is_online_t*, pms);
	ms->ms_retval = ocall_ipfs_is_online();

	return SGX_SUCCESS;
}

static sgx_status_t SGX_CDECL enclave_ocall_database_put(void* pms)
{
	ms_ocall_database_put_t* ms = SGX_CAST(ms_ocall_database_put_t*, pms);
	ms->ms_retval = ocall_database_put(ms->ms_key, ms->ms_value, ms->ms_value_size);

	return SGX_SUCCESS;
}

static sgx_status_t SGX_CDECL enclave_ocall_database_get(void* pms)
{
	ms_ocall_database_get_t* ms = SGX_CAST(ms_ocall_database_get_t*, pms);
	ms->ms_retval = ocall_database_get(ms->ms_key, ms->ms_data, ms->ms_size);

	return SGX_SUCCESS;
}

static sgx_status_t SGX_CDECL enclave_ocall_database_del(void* pms)
{
	ms_ocall_database_del_t* ms = SGX_CAST(ms_ocall_database_del_t*, pms);
	ms->ms_retval = ocall_database_del(ms->ms_key);

	return SGX_SUCCESS;
}

static sgx_status_t SGX_CDECL enclave_ocall_log_error(void* pms)
{
	ms_ocall_log_error_t* ms = SGX_CAST(ms_ocall_log_error_t*, pms);
	ocall_log_error(ms->ms_value);

	return SGX_SUCCESS;
}

static sgx_status_t SGX_CDECL enclave_ocall_log_warn(void* pms)
{
	ms_ocall_log_warn_t* ms = SGX_CAST(ms_ocall_log_warn_t*, pms);
	ocall_log_warn(ms->ms_value);

	return SGX_SUCCESS;
}

static sgx_status_t SGX_CDECL enclave_ocall_log_info(void* pms)
{
	ms_ocall_log_info_t* ms = SGX_CAST(ms_ocall_log_info_t*, pms);
	ocall_log_info(ms->ms_value);

	return SGX_SUCCESS;
}

static sgx_status_t SGX_CDECL enclave_ocall_log_debug(void* pms)
{
	ms_ocall_log_debug_t* ms = SGX_CAST(ms_ocall_log_debug_t*, pms);
	ocall_log_debug(ms->ms_value);

	return SGX_SUCCESS;
}

static sgx_status_t SGX_CDECL enclave_ocall_attester_send_register_message(void* pms)
{
	ms_ocall_attester_send_register_message_t* ms = SGX_CAST(ms_ocall_attester_send_register_message_t*, pms);
	ms->ms_retval = ocall_attester_send_register_message(ms->ms_register_info);

	return SGX_SUCCESS;
}

static sgx_status_t SGX_CDECL enclave_ocall_reporter_send_storage_proof(void* pms)
{
	ms_ocall_reporter_send_storage_proof_t* ms = SGX_CAST(ms_ocall_reporter_send_storage_proof_t*, pms);
	ms->ms_retval = ocall_reporter_send_storage_proof(ms->ms_proof);

	return SGX_SUCCESS;
}

static sgx_status_t SGX_CDECL enclave_ocall_plot_do_plot(void* pms)
{
	ms_ocall_plot_do_plot_t* ms = SGX_CAST(ms_ocall_plot_do_plot_t*, pms);
	ms->ms_retval = ocall_plot_do_plot(ms->ms_plot_size);

	return SGX_SUCCESS;
}

static sgx_status_t SGX_CDECL enclave_sgx_oc_cpuidex(void* pms)
{
	ms_sgx_oc_cpuidex_t* ms = SGX_CAST(ms_sgx_oc_cpuidex_t*, pms);
	sgx_oc_cpuidex(ms->ms_cpuinfo, ms->ms_leaf, ms->ms_subleaf);

	return SGX_SUCCESS;
}

static sgx_status_t SGX_CDECL enclave_sgx_thread_wait_untrusted_event_ocall(void* pms)
{
	ms_sgx_thread_wait_untrusted_event_ocall_t* ms = SGX_CAST(ms_sgx_thread_wait_untrusted_event_ocall_t*, pms);
	ms->ms_retval = sgx_thread_wait_untrusted_event_ocall(ms->ms_self);

	return SGX_SUCCESS;
}

static sgx_status_t SGX_CDECL enclave_sgx_thread_set_untrusted_event_ocall(void* pms)
{
	ms_sgx_thread_set_untrusted_event_ocall_t* ms = SGX_CAST(ms_sgx_thread_set_untrusted_event_ocall_t*, pms);
	ms->ms_retval = sgx_thread_set_untrusted_event_ocall(ms->ms_waiter);

	return SGX_SUCCESS;
}

static sgx_status_t SGX_CDECL enclave_sgx_thread_setwait_untrusted_events_ocall(void* pms)
{
	ms_sgx_thread_setwait_untrusted_events_ocall_t* ms = SGX_CAST(ms_sgx_thread_setwait_untrusted_events_ocall_t*, pms);
	ms->ms_retval = sgx_thread_setwait_untrusted_events_ocall(ms->ms_waiter, ms->ms_self);

	return SGX_SUCCESS;
}

static sgx_status_t SGX_CDECL enclave_sgx_thread_set_multiple_untrusted_events_ocall(void* pms)
{
	ms_sgx_thread_set_multiple_untrusted_events_ocall_t* ms = SGX_CAST(ms_sgx_thread_set_multiple_untrusted_events_ocall_t*, pms);
	ms->ms_retval = sgx_thread_set_multiple_untrusted_events_ocall(ms->ms_waiters, ms->ms_total);

	return SGX_SUCCESS;
}

static const struct {
	size_t nr_ocall;
	void * func_addr[27];
} ocall_table_enclave = {
	27,
	{
		(void*)(uintptr_t)enclave_say_hello,
		(void*)(uintptr_t)enclave_ocall_free_buffer,
		(void*)(uintptr_t)enclave_ocall_sleep,
		(void*)(uintptr_t)enclave_ocall_fileUtils_create_directory,
		(void*)(uintptr_t)enclave_ocall_fileUtils_write_file,
		(void*)(uintptr_t)enclave_ocall_fileUtils_get_file,
		(void*)(uintptr_t)enclave_ocall_fileUtils_remove_file,
		(void*)(uintptr_t)enclave_ocall_fileUtils_remove_directory,
		(void*)(uintptr_t)enclave_ocall_fileUtils_rename,
		(void*)(uintptr_t)enclave_ocall_ipfs_get_block,
		(void*)(uintptr_t)enclave_ocall_ipfs_del,
		(void*)(uintptr_t)enclave_ocall_ipfs_is_online,
		(void*)(uintptr_t)enclave_ocall_database_put,
		(void*)(uintptr_t)enclave_ocall_database_get,
		(void*)(uintptr_t)enclave_ocall_database_del,
		(void*)(uintptr_t)enclave_ocall_log_error,
		(void*)(uintptr_t)enclave_ocall_log_warn,
		(void*)(uintptr_t)enclave_ocall_log_info,
		(void*)(uintptr_t)enclave_ocall_log_debug,
		(void*)(uintptr_t)enclave_ocall_attester_send_register_message,
		(void*)(uintptr_t)enclave_ocall_reporter_send_storage_proof,
		(void*)(uintptr_t)enclave_ocall_plot_do_plot,
		(void*)(uintptr_t)enclave_sgx_oc_cpuidex,
		(void*)(uintptr_t)enclave_sgx_thread_wait_untrusted_event_ocall,
		(void*)(uintptr_t)enclave_sgx_thread_set_untrusted_event_ocall,
		(void*)(uintptr_t)enclave_sgx_thread_setwait_untrusted_events_ocall,
		(void*)(uintptr_t)enclave_sgx_thread_set_multiple_untrusted_events_ocall,
	}
};

sgx_status_t ecall_metadata_initialize(sgx_enclave_id_t eid, OmniStatus* retval)
{
	sgx_status_t status;
	ms_ecall_metadata_initialize_t ms;
	status = sgx_ecall(eid, 0, &ocall_table_enclave, &ms);
	if (status == SGX_SUCCESS && retval) *retval = ms.ms_retval;
	return status;
}

sgx_status_t ecall_fileStore_add_file(sgx_enclave_id_t eid, OmniStatus* retval, const char* cid)
{
	sgx_status_t status;
	ms_ecall_fileStore_add_file_t ms;
	ms.ms_cid = cid;
	ms.ms_cid_len = cid ? strlen(cid) + 1 : 0;
	status = sgx_ecall(eid, 1, &ocall_table_enclave, &ms);
	if (status == SGX_SUCCESS && retval) *retval = ms.ms_retval;
	return status;
}

sgx_status_t ecall_fileStore_delete_file(sgx_enclave_id_t eid, OmniStatus* retval, const char* cid)
{
	sgx_status_t status;
	ms_ecall_fileStore_delete_file_t ms;
	ms.ms_cid = cid;
	ms.ms_cid_len = cid ? strlen(cid) + 1 : 0;
	status = sgx_ecall(eid, 2, &ocall_table_enclave, &ms);
	if (status == SGX_SUCCESS && retval) *retval = ms.ms_retval;
	return status;
}

sgx_status_t ecall_dataSeal_deal_file(sgx_enclave_id_t eid, OmniStatus* retval, const char* cid)
{
	sgx_status_t status;
	ms_ecall_dataSeal_deal_file_t ms;
	ms.ms_cid = cid;
	ms.ms_cid_len = cid ? strlen(cid) + 1 : 0;
	status = sgx_ecall(eid, 3, &ocall_table_enclave, &ms);
	if (status == SGX_SUCCESS && retval) *retval = ms.ms_retval;
	return status;
}

sgx_status_t ecall_config_set_file_path(sgx_enclave_id_t eid, const char* path)
{
	sgx_status_t status;
	ms_ecall_config_set_file_path_t ms;
	ms.ms_path = path;
	ms.ms_path_len = path ? strlen(path) + 1 : 0;
	status = sgx_ecall(eid, 4, &ocall_table_enclave, &ms);
	return status;
}

sgx_status_t ecall_config_set_profit_address(sgx_enclave_id_t eid, const char* profit_address)
{
	sgx_status_t status;
	ms_ecall_config_set_profit_address_t ms;
	ms.ms_profit_address = profit_address;
	ms.ms_profit_address_len = profit_address ? strlen(profit_address) + 1 : 0;
	status = sgx_ecall(eid, 5, &ocall_table_enclave, &ms);
	return status;
}

sgx_status_t ecall_log_error(sgx_enclave_id_t eid, OmniStatus* retval, const char* format, const char* param1, int param2, float param3)
{
	sgx_status_t status;
	ms_ecall_log_error_t ms;
	ms.ms_format = format;
	ms.ms_format_len = format ? strlen(format) + 1 : 0;
	ms.ms_param1 = param1;
	ms.ms_param1_len = param1 ? strlen(param1) + 1 : 0;
	ms.ms_param2 = param2;
	ms.ms_param3 = param3;
	status = sgx_ecall(eid, 6, &ocall_table_enclave, &ms);
	if (status == SGX_SUCCESS && retval) *retval = ms.ms_retval;
	return status;
}

sgx_status_t ecall_log_warn(sgx_enclave_id_t eid, OmniStatus* retval, const char* format, const char* param1, int param2, float param3)
{
	sgx_status_t status;
	ms_ecall_log_warn_t ms;
	ms.ms_format = format;
	ms.ms_format_len = format ? strlen(format) + 1 : 0;
	ms.ms_param1 = param1;
	ms.ms_param1_len = param1 ? strlen(param1) + 1 : 0;
	ms.ms_param2 = param2;
	ms.ms_param3 = param3;
	status = sgx_ecall(eid, 7, &ocall_table_enclave, &ms);
	if (status == SGX_SUCCESS && retval) *retval = ms.ms_retval;
	return status;
}

sgx_status_t ecall_log_info(sgx_enclave_id_t eid, OmniStatus* retval, const char* format, const char* param1, int param2, float param3)
{
	sgx_status_t status;
	ms_ecall_log_info_t ms;
	ms.ms_format = format;
	ms.ms_format_len = format ? strlen(format) + 1 : 0;
	ms.ms_param1 = param1;
	ms.ms_param1_len = param1 ? strlen(param1) + 1 : 0;
	ms.ms_param2 = param2;
	ms.ms_param3 = param3;
	status = sgx_ecall(eid, 8, &ocall_table_enclave, &ms);
	if (status == SGX_SUCCESS && retval) *retval = ms.ms_retval;
	return status;
}

sgx_status_t ecall_log_debug(sgx_enclave_id_t eid, OmniStatus* retval, const char* format, const char* param1, int param2, float param3)
{
	sgx_status_t status;
	ms_ecall_log_debug_t ms;
	ms.ms_format = format;
	ms.ms_format_len = format ? strlen(format) + 1 : 0;
	ms.ms_param1 = param1;
	ms.ms_param1_len = param1 ? strlen(param1) + 1 : 0;
	ms.ms_param2 = param2;
	ms.ms_param3 = param3;
	status = sgx_ecall(eid, 9, &ocall_table_enclave, &ms);
	if (status == SGX_SUCCESS && retval) *retval = ms.ms_retval;
	return status;
}

sgx_status_t ecall_storedFile_create(sgx_enclave_id_t eid, OmniStatus* retval, const char* json_str, void** p_stored_file)
{
	sgx_status_t status;
	ms_ecall_storedFile_create_t ms;
	ms.ms_json_str = json_str;
	ms.ms_json_str_len = json_str ? strlen(json_str) + 1 : 0;
	ms.ms_p_stored_file = p_stored_file;
	status = sgx_ecall(eid, 10, &ocall_table_enclave, &ms);
	if (status == SGX_SUCCESS && retval) *retval = ms.ms_retval;
	return status;
}

sgx_status_t ecall_storedFile_destroy(sgx_enclave_id_t eid, void** p_stored_file)
{
	sgx_status_t status;
	ms_ecall_storedFile_destroy_t ms;
	ms.ms_p_stored_file = p_stored_file;
	status = sgx_ecall(eid, 11, &ocall_table_enclave, &ms);
	return status;
}

sgx_status_t ecall_storedFile_get_cid(sgx_enclave_id_t eid, void** p_stored_file, char* p_cid, size_t len)
{
	sgx_status_t status;
	ms_ecall_storedFile_get_cid_t ms;
	ms.ms_p_stored_file = p_stored_file;
	ms.ms_p_cid = p_cid;
	ms.ms_len = len;
	status = sgx_ecall(eid, 12, &ocall_table_enclave, &ms);
	return status;
}

sgx_status_t ecall_storedFile_get_hash(sgx_enclave_id_t eid, void** p_stored_file, char* p_hash, size_t len)
{
	sgx_status_t status;
	ms_ecall_storedFile_get_hash_t ms;
	ms.ms_p_stored_file = p_stored_file;
	ms.ms_p_hash = p_hash;
	ms.ms_len = len;
	status = sgx_ecall(eid, 13, &ocall_table_enclave, &ms);
	return status;
}

sgx_status_t ecall_storedFile_get_origin_size(sgx_enclave_id_t eid, void** p_stored_file, size_t* size)
{
	sgx_status_t status;
	ms_ecall_storedFile_get_origin_size_t ms;
	ms.ms_p_stored_file = p_stored_file;
	ms.ms_size = size;
	status = sgx_ecall(eid, 14, &ocall_table_enclave, &ms);
	return status;
}

sgx_status_t ecall_storedFile_get_sealed_size(sgx_enclave_id_t eid, void** p_stored_file, size_t* size)
{
	sgx_status_t status;
	ms_ecall_storedFile_get_sealed_size_t ms;
	ms.ms_p_stored_file = p_stored_file;
	ms.ms_size = size;
	status = sgx_ecall(eid, 15, &ocall_table_enclave, &ms);
	return status;
}

sgx_status_t ecall_validator_validation_task(sgx_enclave_id_t eid)
{
	sgx_status_t status;
	status = sgx_ecall(eid, 16, &ocall_table_enclave, NULL);
	return status;
}

sgx_status_t ecall_fileRandomInspector_random_inspect(sgx_enclave_id_t eid, OmniStatus* retval)
{
	sgx_status_t status;
	ms_ecall_fileRandomInspector_random_inspect_t ms;
	status = sgx_ecall(eid, 17, &ocall_table_enclave, &ms);
	if (status == SGX_SUCCESS && retval) *retval = ms.ms_retval;
	return status;
}

sgx_status_t ecall_fileRandomInspector_validate_file(sgx_enclave_id_t eid, OmniStatus* retval, const char* cid)
{
	sgx_status_t status;
	ms_ecall_fileRandomInspector_validate_file_t ms;
	ms.ms_cid = cid;
	ms.ms_cid_len = cid ? strlen(cid) + 1 : 0;
	status = sgx_ecall(eid, 18, &ocall_table_enclave, &ms);
	if (status == SGX_SUCCESS && retval) *retval = ms.ms_retval;
	return status;
}

sgx_status_t ecall_fileValidator_validate_file(sgx_enclave_id_t eid, OmniStatus* retval, const char* cid)
{
	sgx_status_t status;
	ms_ecall_fileValidator_validate_file_t ms;
	ms.ms_cid = cid;
	ms.ms_cid_len = cid ? strlen(cid) + 1 : 0;
	status = sgx_ecall(eid, 19, &ocall_table_enclave, &ms);
	if (status == SGX_SUCCESS && retval) *retval = ms.ms_retval;
	return status;
}

sgx_status_t ecall_fileValidator_validate_chunk(sgx_enclave_id_t eid, OmniStatus* retval, const char* cid, const char* chunk_hash)
{
	sgx_status_t status;
	ms_ecall_fileValidator_validate_chunk_t ms;
	ms.ms_cid = cid;
	ms.ms_cid_len = cid ? strlen(cid) + 1 : 0;
	ms.ms_chunk_hash = chunk_hash;
	ms.ms_chunk_hash_len = chunk_hash ? strlen(chunk_hash) + 1 : 0;
	status = sgx_ecall(eid, 20, &ocall_table_enclave, &ms);
	if (status == SGX_SUCCESS && retval) *retval = ms.ms_retval;
	return status;
}

sgx_status_t ecall_fileValidator_validate_block(sgx_enclave_id_t eid, OmniStatus* retval, uint8_t* block_data, uint32_t block_size)
{
	sgx_status_t status;
	ms_ecall_fileValidator_validate_block_t ms;
	ms.ms_block_data = block_data;
	ms.ms_block_size = block_size;
	status = sgx_ecall(eid, 21, &ocall_table_enclave, &ms);
	if (status == SGX_SUCCESS && retval) *retval = ms.ms_retval;
	return status;
}

sgx_status_t ecall_reporter_send_storage_proof(sgx_enclave_id_t eid, OmniStatus* retval, uint64_t time_stamp)
{
	sgx_status_t status;
	ms_ecall_reporter_send_storage_proof_t ms;
	ms.ms_time_stamp = time_stamp;
	status = sgx_ecall(eid, 22, &ocall_table_enclave, &ms);
	if (status == SGX_SUCCESS && retval) *retval = ms.ms_retval;
	return status;
}

sgx_status_t ecall_attester_enter_network(sgx_enclave_id_t eid, OmniStatus* retval)
{
	sgx_status_t status;
	ms_ecall_attester_enter_network_t ms;
	status = sgx_ecall(eid, 23, &ocall_table_enclave, &ms);
	if (status == SGX_SUCCESS && retval) *retval = ms.ms_retval;
	return status;
}

sgx_status_t ecall_plotScheduler_plot_increase(sgx_enclave_id_t eid, OmniStatus* retval)
{
	sgx_status_t status;
	ms_ecall_plotScheduler_plot_increase_t ms;
	status = sgx_ecall(eid, 24, &ocall_table_enclave, &ms);
	if (status == SGX_SUCCESS && retval) *retval = ms.ms_retval;
	return status;
}

sgx_status_t ecall_plotScheduler_set_remaining_plot_task(sgx_enclave_id_t eid, uint32_t remaining_task)
{
	sgx_status_t status;
	ms_ecall_plotScheduler_set_remaining_plot_task_t ms;
	ms.ms_remaining_task = remaining_task;
	status = sgx_ecall(eid, 25, &ocall_table_enclave, &ms);
	return status;
}

sgx_status_t ecall_plotScheduler_change_plot_task(sgx_enclave_id_t eid, uint32_t change_size)
{
	sgx_status_t status;
	ms_ecall_plotScheduler_change_plot_task_t ms;
	ms.ms_change_size = change_size;
	status = sgx_ecall(eid, 26, &ocall_table_enclave, &ms);
	return status;
}

