#include "enclave_test_t.h"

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

typedef struct ms_ecall_metadata_restore_metadata_t {
	OmniStatus ms_retval;
} ms_ecall_metadata_restore_metadata_t;

typedef struct ms_ecall_metadata_create_metadata_t {
	OmniStatus ms_retval;
} ms_ecall_metadata_create_metadata_t;

typedef struct ms_ecall_metadata_generate_keypair_t {
	OmniStatus ms_retval;
} ms_ecall_metadata_generate_keypair_t;

typedef struct ms_ecall_metadata_store_metadata_t {
	OmniStatus ms_retval;
} ms_ecall_metadata_store_metadata_t;

typedef struct ms_ecall_metadata_add_file_stored_t {
	OmniStatus ms_retval;
	const char* ms_json_str;
	size_t ms_json_str_len;
} ms_ecall_metadata_add_file_stored_t;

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

typedef struct ms_ecall_fileStore_check_file_store_status_t {
	OmniStatus ms_retval;
	const char* ms_cid;
	size_t ms_cid_len;
} ms_ecall_fileStore_check_file_store_status_t;

typedef struct ms_ecall_dataSeal_deal_file_t {
	OmniStatus ms_retval;
	const char* ms_cid;
	size_t ms_cid_len;
} ms_ecall_dataSeal_deal_file_t;

typedef struct ms_ecall_dataSeal_deal_block_t {
	OmniStatus ms_retval;
	const char* ms_cid;
	size_t ms_cid_len;
} ms_ecall_dataSeal_deal_block_t;

typedef struct ms_ecall_dataSeal_seal_chunk_t {
	OmniStatus ms_retval;
} ms_ecall_dataSeal_seal_chunk_t;

typedef struct ms_ecall_dataSeal_compute_root_hash_t {
	OmniStatus ms_retval;
} ms_ecall_dataSeal_compute_root_hash_t;

typedef struct ms_ecall_fileUtils_rm_dir_t {
	OmniStatus ms_retval;
	const char* ms_path;
	size_t ms_path_len;
} ms_ecall_fileUtils_rm_dir_t;

typedef struct ms_ecall_fileUtils_rm_file_t {
	OmniStatus ms_retval;
	const char* ms_path;
	size_t ms_path_len;
} ms_ecall_fileUtils_rm_file_t;

typedef struct ms_ecall_fileUtils_create_directory_t {
	OmniStatus ms_retval;
	const char* ms_path;
	size_t ms_path_len;
} ms_ecall_fileUtils_create_directory_t;

typedef struct ms_ecall_fileUtils_write_file_t {
	OmniStatus ms_retval;
	const char* ms_path;
	size_t ms_path_len;
	unsigned char* ms_data;
	size_t ms_data_size;
} ms_ecall_fileUtils_write_file_t;

typedef struct ms_ecall_fileUtils_get_file_t {
	OmniStatus ms_retval;
	const char* ms_path;
	size_t ms_path_len;
} ms_ecall_fileUtils_get_file_t;

typedef struct ms_ecall_Utils_seal_data_mrsigner_t {
	OmniStatus ms_retval;
	uint8_t* ms_src;
	size_t ms_src_size;
} ms_ecall_Utils_seal_data_mrsigner_t;

typedef struct ms_ecall_cryptoUtils_hexstring_safe_t {
	const void* ms_vsrc;
	size_t ms_len;
} ms_ecall_cryptoUtils_hexstring_safe_t;

typedef struct ms_ecall_cryptoUtils_hash_to_cid_t {
	uint8_t* ms_hash;
	size_t ms_hash_size;
} ms_ecall_cryptoUtils_hash_to_cid_t;

typedef struct ms_ecall_cryptoUtils_char_to_int_t {
	char ms_a;
	int* ms_b;
} ms_ecall_cryptoUtils_char_to_int_t;

typedef struct ms_ecall_cryptoUtils_hex_string_to_bytes_t {
	const char* ms_data;
	size_t ms_data_size;
} ms_ecall_cryptoUtils_hex_string_to_bytes_t;

typedef struct ms_ecall_ipfs_is_online_t {
	int ms_retval;
} ms_ecall_ipfs_is_online_t;

typedef struct ms_ecall_ipfs_get_block_t {
	OmniStatus ms_retval;
	char* ms_cid;
	size_t ms_cid_len;
} ms_ecall_ipfs_get_block_t;

typedef struct ms_ecall_ipfs_del_t {
	OmniStatus ms_retval;
	char* ms_cid;
	size_t ms_cid_len;
} ms_ecall_ipfs_del_t;

typedef struct ms_ecall_config_set_profit_address_t {
	const char* ms_profit_address;
	size_t ms_profit_address_len;
} ms_ecall_config_set_profit_address_t;

typedef struct ms_ecall_config_set_file_path_t {
	const char* ms_path;
	size_t ms_path_len;
} ms_ecall_config_set_file_path_t;

typedef struct ms_ecall_database_put_t {
	OmniStatus ms_retval;
	const char* ms_key;
	size_t ms_key_len;
	const char* ms_value;
	size_t ms_value_len;
} ms_ecall_database_put_t;

typedef struct ms_ecall_database_get_t {
	OmniStatus ms_retval;
	const char* ms_key;
	size_t ms_key_len;
} ms_ecall_database_get_t;

typedef struct ms_ecall_database_del_t {
	OmniStatus ms_retval;
	const char* ms_key;
	size_t ms_key_len;
} ms_ecall_database_del_t;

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
	size_t ms_block_size;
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

typedef struct ms_ocall_free_buffer_t {
	OmniStatus ms_retval;
	uint8_t** ms_buffer;
} ms_ocall_free_buffer_t;

typedef struct ms_ocall_sleep_t {
	uint64_t ms_m_s;
} ms_ocall_sleep_t;

typedef struct ms_ocall_cryptoUtils_hexstring_safe_result_t {
	const char* ms_hexstring;
} ms_ocall_cryptoUtils_hexstring_safe_result_t;

typedef struct ms_ocall_cryptoUtils_hash_to_cid_result_t {
	const char* ms_cid;
} ms_ocall_cryptoUtils_hash_to_cid_result_t;

typedef struct ms_ocall_cryptoUtils_hex_string_to_bytes_result_t {
	uint8_t* ms_data;
	size_t ms_data_size;
} ms_ocall_cryptoUtils_hex_string_to_bytes_result_t;

typedef struct ms_ocall_config_get_file_path_result_t {
	const char* ms_path;
} ms_ocall_config_get_file_path_result_t;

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

typedef struct ms_ocall_fileUtils_get_file_result_t {
	OmniStatus ms_retval;
	uint8_t* ms_data;
	uint32_t ms_data_size;
} ms_ocall_fileUtils_get_file_result_t;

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

typedef struct ms_ocall_ipfs_get_block_result_t {
	uint8_t* ms_data;
	uint32_t ms_data_size;
} ms_ocall_ipfs_get_block_result_t;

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

typedef struct ms_ocall_database_get_result_t {
	const char* ms_value;
} ms_ocall_database_get_result_t;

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

static sgx_status_t SGX_CDECL sgx_ecall_metadata_restore_metadata(void* pms)
{
	CHECK_REF_POINTER(pms, sizeof(ms_ecall_metadata_restore_metadata_t));
	//
	// fence after pointer checks
	//
	sgx_lfence();
	ms_ecall_metadata_restore_metadata_t* ms = SGX_CAST(ms_ecall_metadata_restore_metadata_t*, pms);
	sgx_status_t status = SGX_SUCCESS;



	ms->ms_retval = ecall_metadata_restore_metadata();


	return status;
}

static sgx_status_t SGX_CDECL sgx_ecall_metadata_create_metadata(void* pms)
{
	CHECK_REF_POINTER(pms, sizeof(ms_ecall_metadata_create_metadata_t));
	//
	// fence after pointer checks
	//
	sgx_lfence();
	ms_ecall_metadata_create_metadata_t* ms = SGX_CAST(ms_ecall_metadata_create_metadata_t*, pms);
	sgx_status_t status = SGX_SUCCESS;



	ms->ms_retval = ecall_metadata_create_metadata();


	return status;
}

static sgx_status_t SGX_CDECL sgx_ecall_metadata_generate_keypair(void* pms)
{
	CHECK_REF_POINTER(pms, sizeof(ms_ecall_metadata_generate_keypair_t));
	//
	// fence after pointer checks
	//
	sgx_lfence();
	ms_ecall_metadata_generate_keypair_t* ms = SGX_CAST(ms_ecall_metadata_generate_keypair_t*, pms);
	sgx_status_t status = SGX_SUCCESS;



	ms->ms_retval = ecall_metadata_generate_keypair();


	return status;
}

static sgx_status_t SGX_CDECL sgx_ecall_metadata_store_metadata(void* pms)
{
	CHECK_REF_POINTER(pms, sizeof(ms_ecall_metadata_store_metadata_t));
	//
	// fence after pointer checks
	//
	sgx_lfence();
	ms_ecall_metadata_store_metadata_t* ms = SGX_CAST(ms_ecall_metadata_store_metadata_t*, pms);
	sgx_status_t status = SGX_SUCCESS;



	ms->ms_retval = ecall_metadata_store_metadata();


	return status;
}

static sgx_status_t SGX_CDECL sgx_ecall_metadata_add_file_stored(void* pms)
{
	CHECK_REF_POINTER(pms, sizeof(ms_ecall_metadata_add_file_stored_t));
	//
	// fence after pointer checks
	//
	sgx_lfence();
	ms_ecall_metadata_add_file_stored_t* ms = SGX_CAST(ms_ecall_metadata_add_file_stored_t*, pms);
	sgx_status_t status = SGX_SUCCESS;
	const char* _tmp_json_str = ms->ms_json_str;
	size_t _len_json_str = ms->ms_json_str_len ;
	char* _in_json_str = NULL;

	CHECK_UNIQUE_POINTER(_tmp_json_str, _len_json_str);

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

	ms->ms_retval = ecall_metadata_add_file_stored((const char*)_in_json_str);

err:
	if (_in_json_str) free(_in_json_str);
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

static sgx_status_t SGX_CDECL sgx_ecall_fileStore_check_file_store_status(void* pms)
{
	CHECK_REF_POINTER(pms, sizeof(ms_ecall_fileStore_check_file_store_status_t));
	//
	// fence after pointer checks
	//
	sgx_lfence();
	ms_ecall_fileStore_check_file_store_status_t* ms = SGX_CAST(ms_ecall_fileStore_check_file_store_status_t*, pms);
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

	ms->ms_retval = ecall_fileStore_check_file_store_status((const char*)_in_cid);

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

static sgx_status_t SGX_CDECL sgx_ecall_dataSeal_deal_block(void* pms)
{
	CHECK_REF_POINTER(pms, sizeof(ms_ecall_dataSeal_deal_block_t));
	//
	// fence after pointer checks
	//
	sgx_lfence();
	ms_ecall_dataSeal_deal_block_t* ms = SGX_CAST(ms_ecall_dataSeal_deal_block_t*, pms);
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

	ms->ms_retval = ecall_dataSeal_deal_block((const char*)_in_cid);

err:
	if (_in_cid) free(_in_cid);
	return status;
}

static sgx_status_t SGX_CDECL sgx_ecall_dataSeal_seal_chunk(void* pms)
{
	CHECK_REF_POINTER(pms, sizeof(ms_ecall_dataSeal_seal_chunk_t));
	//
	// fence after pointer checks
	//
	sgx_lfence();
	ms_ecall_dataSeal_seal_chunk_t* ms = SGX_CAST(ms_ecall_dataSeal_seal_chunk_t*, pms);
	sgx_status_t status = SGX_SUCCESS;



	ms->ms_retval = ecall_dataSeal_seal_chunk();


	return status;
}

static sgx_status_t SGX_CDECL sgx_ecall_dataSeal_compute_root_hash(void* pms)
{
	CHECK_REF_POINTER(pms, sizeof(ms_ecall_dataSeal_compute_root_hash_t));
	//
	// fence after pointer checks
	//
	sgx_lfence();
	ms_ecall_dataSeal_compute_root_hash_t* ms = SGX_CAST(ms_ecall_dataSeal_compute_root_hash_t*, pms);
	sgx_status_t status = SGX_SUCCESS;



	ms->ms_retval = ecall_dataSeal_compute_root_hash();


	return status;
}

static sgx_status_t SGX_CDECL sgx_ecall_fileUtils_rm_dir(void* pms)
{
	CHECK_REF_POINTER(pms, sizeof(ms_ecall_fileUtils_rm_dir_t));
	//
	// fence after pointer checks
	//
	sgx_lfence();
	ms_ecall_fileUtils_rm_dir_t* ms = SGX_CAST(ms_ecall_fileUtils_rm_dir_t*, pms);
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

	ms->ms_retval = ecall_fileUtils_rm_dir((const char*)_in_path);

err:
	if (_in_path) free(_in_path);
	return status;
}

static sgx_status_t SGX_CDECL sgx_ecall_fileUtils_rm_file(void* pms)
{
	CHECK_REF_POINTER(pms, sizeof(ms_ecall_fileUtils_rm_file_t));
	//
	// fence after pointer checks
	//
	sgx_lfence();
	ms_ecall_fileUtils_rm_file_t* ms = SGX_CAST(ms_ecall_fileUtils_rm_file_t*, pms);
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

	ms->ms_retval = ecall_fileUtils_rm_file((const char*)_in_path);

err:
	if (_in_path) free(_in_path);
	return status;
}

static sgx_status_t SGX_CDECL sgx_ecall_fileUtils_create_directory(void* pms)
{
	CHECK_REF_POINTER(pms, sizeof(ms_ecall_fileUtils_create_directory_t));
	//
	// fence after pointer checks
	//
	sgx_lfence();
	ms_ecall_fileUtils_create_directory_t* ms = SGX_CAST(ms_ecall_fileUtils_create_directory_t*, pms);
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

	ms->ms_retval = ecall_fileUtils_create_directory((const char*)_in_path);

err:
	if (_in_path) free(_in_path);
	return status;
}

static sgx_status_t SGX_CDECL sgx_ecall_fileUtils_write_file(void* pms)
{
	CHECK_REF_POINTER(pms, sizeof(ms_ecall_fileUtils_write_file_t));
	//
	// fence after pointer checks
	//
	sgx_lfence();
	ms_ecall_fileUtils_write_file_t* ms = SGX_CAST(ms_ecall_fileUtils_write_file_t*, pms);
	sgx_status_t status = SGX_SUCCESS;
	const char* _tmp_path = ms->ms_path;
	size_t _len_path = ms->ms_path_len ;
	char* _in_path = NULL;
	unsigned char* _tmp_data = ms->ms_data;
	size_t _tmp_data_size = ms->ms_data_size;
	size_t _len_data = _tmp_data_size;
	unsigned char* _in_data = NULL;

	CHECK_UNIQUE_POINTER(_tmp_path, _len_path);
	CHECK_UNIQUE_POINTER(_tmp_data, _len_data);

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
	if (_tmp_data != NULL && _len_data != 0) {
		if ( _len_data % sizeof(*_tmp_data) != 0)
		{
			status = SGX_ERROR_INVALID_PARAMETER;
			goto err;
		}
		_in_data = (unsigned char*)malloc(_len_data);
		if (_in_data == NULL) {
			status = SGX_ERROR_OUT_OF_MEMORY;
			goto err;
		}

		if (memcpy_s(_in_data, _len_data, _tmp_data, _len_data)) {
			status = SGX_ERROR_UNEXPECTED;
			goto err;
		}

	}

	ms->ms_retval = ecall_fileUtils_write_file((const char*)_in_path, _in_data, _tmp_data_size);

err:
	if (_in_path) free(_in_path);
	if (_in_data) free(_in_data);
	return status;
}

static sgx_status_t SGX_CDECL sgx_ecall_fileUtils_get_file(void* pms)
{
	CHECK_REF_POINTER(pms, sizeof(ms_ecall_fileUtils_get_file_t));
	//
	// fence after pointer checks
	//
	sgx_lfence();
	ms_ecall_fileUtils_get_file_t* ms = SGX_CAST(ms_ecall_fileUtils_get_file_t*, pms);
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

	ms->ms_retval = ecall_fileUtils_get_file((const char*)_in_path);

err:
	if (_in_path) free(_in_path);
	return status;
}

static sgx_status_t SGX_CDECL sgx_ecall_Utils_seal_data_mrsigner(void* pms)
{
	CHECK_REF_POINTER(pms, sizeof(ms_ecall_Utils_seal_data_mrsigner_t));
	//
	// fence after pointer checks
	//
	sgx_lfence();
	ms_ecall_Utils_seal_data_mrsigner_t* ms = SGX_CAST(ms_ecall_Utils_seal_data_mrsigner_t*, pms);
	sgx_status_t status = SGX_SUCCESS;
	uint8_t* _tmp_src = ms->ms_src;
	size_t _tmp_src_size = ms->ms_src_size;
	size_t _len_src = _tmp_src_size;
	uint8_t* _in_src = NULL;

	CHECK_UNIQUE_POINTER(_tmp_src, _len_src);

	//
	// fence after pointer checks
	//
	sgx_lfence();

	if (_tmp_src != NULL && _len_src != 0) {
		if ( _len_src % sizeof(*_tmp_src) != 0)
		{
			status = SGX_ERROR_INVALID_PARAMETER;
			goto err;
		}
		_in_src = (uint8_t*)malloc(_len_src);
		if (_in_src == NULL) {
			status = SGX_ERROR_OUT_OF_MEMORY;
			goto err;
		}

		if (memcpy_s(_in_src, _len_src, _tmp_src, _len_src)) {
			status = SGX_ERROR_UNEXPECTED;
			goto err;
		}

	}

	ms->ms_retval = ecall_Utils_seal_data_mrsigner(_in_src, _tmp_src_size);

err:
	if (_in_src) free(_in_src);
	return status;
}

static sgx_status_t SGX_CDECL sgx_ecall_cryptoUtils_hexstring_safe(void* pms)
{
	CHECK_REF_POINTER(pms, sizeof(ms_ecall_cryptoUtils_hexstring_safe_t));
	//
	// fence after pointer checks
	//
	sgx_lfence();
	ms_ecall_cryptoUtils_hexstring_safe_t* ms = SGX_CAST(ms_ecall_cryptoUtils_hexstring_safe_t*, pms);
	sgx_status_t status = SGX_SUCCESS;
	const void* _tmp_vsrc = ms->ms_vsrc;
	size_t _tmp_len = ms->ms_len;
	size_t _len_vsrc = _tmp_len;
	void* _in_vsrc = NULL;

	CHECK_UNIQUE_POINTER(_tmp_vsrc, _len_vsrc);

	//
	// fence after pointer checks
	//
	sgx_lfence();

	if (_tmp_vsrc != NULL && _len_vsrc != 0) {
		_in_vsrc = (void*)malloc(_len_vsrc);
		if (_in_vsrc == NULL) {
			status = SGX_ERROR_OUT_OF_MEMORY;
			goto err;
		}

		if (memcpy_s(_in_vsrc, _len_vsrc, _tmp_vsrc, _len_vsrc)) {
			status = SGX_ERROR_UNEXPECTED;
			goto err;
		}

	}

	ecall_cryptoUtils_hexstring_safe((const void*)_in_vsrc, _tmp_len);

err:
	if (_in_vsrc) free(_in_vsrc);
	return status;
}

static sgx_status_t SGX_CDECL sgx_ecall_cryptoUtils_hash_to_cid(void* pms)
{
	CHECK_REF_POINTER(pms, sizeof(ms_ecall_cryptoUtils_hash_to_cid_t));
	//
	// fence after pointer checks
	//
	sgx_lfence();
	ms_ecall_cryptoUtils_hash_to_cid_t* ms = SGX_CAST(ms_ecall_cryptoUtils_hash_to_cid_t*, pms);
	sgx_status_t status = SGX_SUCCESS;
	uint8_t* _tmp_hash = ms->ms_hash;
	size_t _tmp_hash_size = ms->ms_hash_size;
	size_t _len_hash = _tmp_hash_size;
	uint8_t* _in_hash = NULL;

	CHECK_UNIQUE_POINTER(_tmp_hash, _len_hash);

	//
	// fence after pointer checks
	//
	sgx_lfence();

	if (_tmp_hash != NULL && _len_hash != 0) {
		if ( _len_hash % sizeof(*_tmp_hash) != 0)
		{
			status = SGX_ERROR_INVALID_PARAMETER;
			goto err;
		}
		_in_hash = (uint8_t*)malloc(_len_hash);
		if (_in_hash == NULL) {
			status = SGX_ERROR_OUT_OF_MEMORY;
			goto err;
		}

		if (memcpy_s(_in_hash, _len_hash, _tmp_hash, _len_hash)) {
			status = SGX_ERROR_UNEXPECTED;
			goto err;
		}

	}

	ecall_cryptoUtils_hash_to_cid(_in_hash, _tmp_hash_size);

err:
	if (_in_hash) free(_in_hash);
	return status;
}

static sgx_status_t SGX_CDECL sgx_ecall_cryptoUtils_char_to_int(void* pms)
{
	CHECK_REF_POINTER(pms, sizeof(ms_ecall_cryptoUtils_char_to_int_t));
	//
	// fence after pointer checks
	//
	sgx_lfence();
	ms_ecall_cryptoUtils_char_to_int_t* ms = SGX_CAST(ms_ecall_cryptoUtils_char_to_int_t*, pms);
	sgx_status_t status = SGX_SUCCESS;
	int* _tmp_b = ms->ms_b;
	size_t _len_b = sizeof(int);
	int* _in_b = NULL;

	CHECK_UNIQUE_POINTER(_tmp_b, _len_b);

	//
	// fence after pointer checks
	//
	sgx_lfence();

	if (_tmp_b != NULL && _len_b != 0) {
		if ( _len_b % sizeof(*_tmp_b) != 0)
		{
			status = SGX_ERROR_INVALID_PARAMETER;
			goto err;
		}
		if ((_in_b = (int*)malloc(_len_b)) == NULL) {
			status = SGX_ERROR_OUT_OF_MEMORY;
			goto err;
		}

		memset((void*)_in_b, 0, _len_b);
	}

	ecall_cryptoUtils_char_to_int(ms->ms_a, _in_b);
	if (_in_b) {
		if (memcpy_s(_tmp_b, _len_b, _in_b, _len_b)) {
			status = SGX_ERROR_UNEXPECTED;
			goto err;
		}
	}

err:
	if (_in_b) free(_in_b);
	return status;
}

static sgx_status_t SGX_CDECL sgx_ecall_cryptoUtils_hex_string_to_bytes(void* pms)
{
	CHECK_REF_POINTER(pms, sizeof(ms_ecall_cryptoUtils_hex_string_to_bytes_t));
	//
	// fence after pointer checks
	//
	sgx_lfence();
	ms_ecall_cryptoUtils_hex_string_to_bytes_t* ms = SGX_CAST(ms_ecall_cryptoUtils_hex_string_to_bytes_t*, pms);
	sgx_status_t status = SGX_SUCCESS;
	const char* _tmp_data = ms->ms_data;
	size_t _tmp_data_size = ms->ms_data_size;
	size_t _len_data = _tmp_data_size;
	char* _in_data = NULL;

	CHECK_UNIQUE_POINTER(_tmp_data, _len_data);

	//
	// fence after pointer checks
	//
	sgx_lfence();

	if (_tmp_data != NULL && _len_data != 0) {
		if ( _len_data % sizeof(*_tmp_data) != 0)
		{
			status = SGX_ERROR_INVALID_PARAMETER;
			goto err;
		}
		_in_data = (char*)malloc(_len_data);
		if (_in_data == NULL) {
			status = SGX_ERROR_OUT_OF_MEMORY;
			goto err;
		}

		if (memcpy_s(_in_data, _len_data, _tmp_data, _len_data)) {
			status = SGX_ERROR_UNEXPECTED;
			goto err;
		}

	}

	ecall_cryptoUtils_hex_string_to_bytes((const char*)_in_data, _tmp_data_size);

err:
	if (_in_data) free(_in_data);
	return status;
}

static sgx_status_t SGX_CDECL sgx_ecall_ipfs_is_online(void* pms)
{
	CHECK_REF_POINTER(pms, sizeof(ms_ecall_ipfs_is_online_t));
	//
	// fence after pointer checks
	//
	sgx_lfence();
	ms_ecall_ipfs_is_online_t* ms = SGX_CAST(ms_ecall_ipfs_is_online_t*, pms);
	sgx_status_t status = SGX_SUCCESS;



	ms->ms_retval = ecall_ipfs_is_online();


	return status;
}

static sgx_status_t SGX_CDECL sgx_ecall_ipfs_get_block(void* pms)
{
	CHECK_REF_POINTER(pms, sizeof(ms_ecall_ipfs_get_block_t));
	//
	// fence after pointer checks
	//
	sgx_lfence();
	ms_ecall_ipfs_get_block_t* ms = SGX_CAST(ms_ecall_ipfs_get_block_t*, pms);
	sgx_status_t status = SGX_SUCCESS;
	char* _tmp_cid = ms->ms_cid;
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

	ms->ms_retval = ecall_ipfs_get_block(_in_cid);

err:
	if (_in_cid) free(_in_cid);
	return status;
}

static sgx_status_t SGX_CDECL sgx_ecall_ipfs_del(void* pms)
{
	CHECK_REF_POINTER(pms, sizeof(ms_ecall_ipfs_del_t));
	//
	// fence after pointer checks
	//
	sgx_lfence();
	ms_ecall_ipfs_del_t* ms = SGX_CAST(ms_ecall_ipfs_del_t*, pms);
	sgx_status_t status = SGX_SUCCESS;
	char* _tmp_cid = ms->ms_cid;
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

	ms->ms_retval = ecall_ipfs_del(_in_cid);

err:
	if (_in_cid) free(_in_cid);
	return status;
}

static sgx_status_t SGX_CDECL sgx_ecall_config_get_file_path(void* pms)
{
	sgx_status_t status = SGX_SUCCESS;
	if (pms != NULL) return SGX_ERROR_INVALID_PARAMETER;
	ecall_config_get_file_path();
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

static sgx_status_t SGX_CDECL sgx_ecall_database_put(void* pms)
{
	CHECK_REF_POINTER(pms, sizeof(ms_ecall_database_put_t));
	//
	// fence after pointer checks
	//
	sgx_lfence();
	ms_ecall_database_put_t* ms = SGX_CAST(ms_ecall_database_put_t*, pms);
	sgx_status_t status = SGX_SUCCESS;
	const char* _tmp_key = ms->ms_key;
	size_t _len_key = ms->ms_key_len ;
	char* _in_key = NULL;
	const char* _tmp_value = ms->ms_value;
	size_t _len_value = ms->ms_value_len ;
	char* _in_value = NULL;

	CHECK_UNIQUE_POINTER(_tmp_key, _len_key);
	CHECK_UNIQUE_POINTER(_tmp_value, _len_value);

	//
	// fence after pointer checks
	//
	sgx_lfence();

	if (_tmp_key != NULL && _len_key != 0) {
		_in_key = (char*)malloc(_len_key);
		if (_in_key == NULL) {
			status = SGX_ERROR_OUT_OF_MEMORY;
			goto err;
		}

		if (memcpy_s(_in_key, _len_key, _tmp_key, _len_key)) {
			status = SGX_ERROR_UNEXPECTED;
			goto err;
		}

		_in_key[_len_key - 1] = '\0';
		if (_len_key != strlen(_in_key) + 1)
		{
			status = SGX_ERROR_UNEXPECTED;
			goto err;
		}
	}
	if (_tmp_value != NULL && _len_value != 0) {
		_in_value = (char*)malloc(_len_value);
		if (_in_value == NULL) {
			status = SGX_ERROR_OUT_OF_MEMORY;
			goto err;
		}

		if (memcpy_s(_in_value, _len_value, _tmp_value, _len_value)) {
			status = SGX_ERROR_UNEXPECTED;
			goto err;
		}

		_in_value[_len_value - 1] = '\0';
		if (_len_value != strlen(_in_value) + 1)
		{
			status = SGX_ERROR_UNEXPECTED;
			goto err;
		}
	}

	ms->ms_retval = ecall_database_put((const char*)_in_key, (const char*)_in_value);

err:
	if (_in_key) free(_in_key);
	if (_in_value) free(_in_value);
	return status;
}

static sgx_status_t SGX_CDECL sgx_ecall_database_get(void* pms)
{
	CHECK_REF_POINTER(pms, sizeof(ms_ecall_database_get_t));
	//
	// fence after pointer checks
	//
	sgx_lfence();
	ms_ecall_database_get_t* ms = SGX_CAST(ms_ecall_database_get_t*, pms);
	sgx_status_t status = SGX_SUCCESS;
	const char* _tmp_key = ms->ms_key;
	size_t _len_key = ms->ms_key_len ;
	char* _in_key = NULL;

	CHECK_UNIQUE_POINTER(_tmp_key, _len_key);

	//
	// fence after pointer checks
	//
	sgx_lfence();

	if (_tmp_key != NULL && _len_key != 0) {
		_in_key = (char*)malloc(_len_key);
		if (_in_key == NULL) {
			status = SGX_ERROR_OUT_OF_MEMORY;
			goto err;
		}

		if (memcpy_s(_in_key, _len_key, _tmp_key, _len_key)) {
			status = SGX_ERROR_UNEXPECTED;
			goto err;
		}

		_in_key[_len_key - 1] = '\0';
		if (_len_key != strlen(_in_key) + 1)
		{
			status = SGX_ERROR_UNEXPECTED;
			goto err;
		}
	}

	ms->ms_retval = ecall_database_get((const char*)_in_key);

err:
	if (_in_key) free(_in_key);
	return status;
}

static sgx_status_t SGX_CDECL sgx_ecall_database_del(void* pms)
{
	CHECK_REF_POINTER(pms, sizeof(ms_ecall_database_del_t));
	//
	// fence after pointer checks
	//
	sgx_lfence();
	ms_ecall_database_del_t* ms = SGX_CAST(ms_ecall_database_del_t*, pms);
	sgx_status_t status = SGX_SUCCESS;
	const char* _tmp_key = ms->ms_key;
	size_t _len_key = ms->ms_key_len ;
	char* _in_key = NULL;

	CHECK_UNIQUE_POINTER(_tmp_key, _len_key);

	//
	// fence after pointer checks
	//
	sgx_lfence();

	if (_tmp_key != NULL && _len_key != 0) {
		_in_key = (char*)malloc(_len_key);
		if (_in_key == NULL) {
			status = SGX_ERROR_OUT_OF_MEMORY;
			goto err;
		}

		if (memcpy_s(_in_key, _len_key, _tmp_key, _len_key)) {
			status = SGX_ERROR_UNEXPECTED;
			goto err;
		}

		_in_key[_len_key - 1] = '\0';
		if (_len_key != strlen(_in_key) + 1)
		{
			status = SGX_ERROR_UNEXPECTED;
			goto err;
		}
	}

	ms->ms_retval = ecall_database_del((const char*)_in_key);

err:
	if (_in_key) free(_in_key);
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
	size_t _tmp_block_size = ms->ms_block_size;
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

SGX_EXTERNC const struct {
	size_t nr_ecall;
	struct {void* call_addr; uint8_t is_priv; uint8_t is_switchless;} ecall_table[51];
} g_ecall_table = {
	51,
	{
		{(void*)(uintptr_t)sgx_ecall_metadata_initialize, 0, 0},
		{(void*)(uintptr_t)sgx_ecall_metadata_restore_metadata, 0, 0},
		{(void*)(uintptr_t)sgx_ecall_metadata_create_metadata, 0, 0},
		{(void*)(uintptr_t)sgx_ecall_metadata_generate_keypair, 0, 0},
		{(void*)(uintptr_t)sgx_ecall_metadata_store_metadata, 0, 0},
		{(void*)(uintptr_t)sgx_ecall_metadata_add_file_stored, 0, 0},
		{(void*)(uintptr_t)sgx_ecall_fileStore_add_file, 0, 0},
		{(void*)(uintptr_t)sgx_ecall_fileStore_delete_file, 0, 0},
		{(void*)(uintptr_t)sgx_ecall_fileStore_check_file_store_status, 0, 0},
		{(void*)(uintptr_t)sgx_ecall_dataSeal_deal_file, 0, 0},
		{(void*)(uintptr_t)sgx_ecall_dataSeal_deal_block, 0, 0},
		{(void*)(uintptr_t)sgx_ecall_dataSeal_seal_chunk, 0, 0},
		{(void*)(uintptr_t)sgx_ecall_dataSeal_compute_root_hash, 0, 0},
		{(void*)(uintptr_t)sgx_ecall_fileUtils_rm_dir, 0, 0},
		{(void*)(uintptr_t)sgx_ecall_fileUtils_rm_file, 0, 0},
		{(void*)(uintptr_t)sgx_ecall_fileUtils_create_directory, 0, 0},
		{(void*)(uintptr_t)sgx_ecall_fileUtils_write_file, 0, 0},
		{(void*)(uintptr_t)sgx_ecall_fileUtils_get_file, 0, 0},
		{(void*)(uintptr_t)sgx_ecall_Utils_seal_data_mrsigner, 0, 0},
		{(void*)(uintptr_t)sgx_ecall_cryptoUtils_hexstring_safe, 0, 0},
		{(void*)(uintptr_t)sgx_ecall_cryptoUtils_hash_to_cid, 0, 0},
		{(void*)(uintptr_t)sgx_ecall_cryptoUtils_char_to_int, 0, 0},
		{(void*)(uintptr_t)sgx_ecall_cryptoUtils_hex_string_to_bytes, 0, 0},
		{(void*)(uintptr_t)sgx_ecall_ipfs_is_online, 0, 0},
		{(void*)(uintptr_t)sgx_ecall_ipfs_get_block, 0, 0},
		{(void*)(uintptr_t)sgx_ecall_ipfs_del, 0, 0},
		{(void*)(uintptr_t)sgx_ecall_config_get_file_path, 0, 0},
		{(void*)(uintptr_t)sgx_ecall_config_set_profit_address, 0, 0},
		{(void*)(uintptr_t)sgx_ecall_config_set_file_path, 0, 0},
		{(void*)(uintptr_t)sgx_ecall_database_put, 0, 0},
		{(void*)(uintptr_t)sgx_ecall_database_get, 0, 0},
		{(void*)(uintptr_t)sgx_ecall_database_del, 0, 0},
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
	}
};

SGX_EXTERNC const struct {
	size_t nr_ocall;
	uint8_t entry_table[34][51];
} g_dyn_entry_table = {
	34,
	{
		{0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, },
		{0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, },
		{0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, },
		{0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, },
		{0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, },
		{0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, },
		{0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, },
		{0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, },
		{0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, },
		{0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, },
		{0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, },
		{0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, },
		{0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, },
		{0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, },
		{0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, },
		{0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, },
		{0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, },
		{0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, },
		{0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, },
		{0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, },
		{0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, },
		{0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, },
		{0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, },
		{0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, },
		{0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, },
		{0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, },
		{0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, },
		{0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, },
		{0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, },
		{0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, },
		{0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, },
		{0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, },
		{0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, },
		{0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, },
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

sgx_status_t SGX_CDECL ocall_sleep(uint64_t m_s)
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

sgx_status_t SGX_CDECL ocall_cryptoUtils_hexstring_safe_result(const char* hexstring)
{
	sgx_status_t status = SGX_SUCCESS;
	size_t _len_hexstring = hexstring ? strlen(hexstring) + 1 : 0;

	ms_ocall_cryptoUtils_hexstring_safe_result_t* ms = NULL;
	size_t ocalloc_size = sizeof(ms_ocall_cryptoUtils_hexstring_safe_result_t);
	void *__tmp = NULL;


	CHECK_ENCLAVE_POINTER(hexstring, _len_hexstring);

	if (ADD_ASSIGN_OVERFLOW(ocalloc_size, (hexstring != NULL) ? _len_hexstring : 0))
		return SGX_ERROR_INVALID_PARAMETER;

	__tmp = sgx_ocalloc(ocalloc_size);
	if (__tmp == NULL) {
		sgx_ocfree();
		return SGX_ERROR_UNEXPECTED;
	}
	ms = (ms_ocall_cryptoUtils_hexstring_safe_result_t*)__tmp;
	__tmp = (void *)((size_t)__tmp + sizeof(ms_ocall_cryptoUtils_hexstring_safe_result_t));
	ocalloc_size -= sizeof(ms_ocall_cryptoUtils_hexstring_safe_result_t);

	if (hexstring != NULL) {
		ms->ms_hexstring = (const char*)__tmp;
		if (_len_hexstring % sizeof(*hexstring) != 0) {
			sgx_ocfree();
			return SGX_ERROR_INVALID_PARAMETER;
		}
		if (memcpy_s(__tmp, ocalloc_size, hexstring, _len_hexstring)) {
			sgx_ocfree();
			return SGX_ERROR_UNEXPECTED;
		}
		__tmp = (void *)((size_t)__tmp + _len_hexstring);
		ocalloc_size -= _len_hexstring;
	} else {
		ms->ms_hexstring = NULL;
	}
	
	status = sgx_ocall(3, ms);

	if (status == SGX_SUCCESS) {
	}
	sgx_ocfree();
	return status;
}

sgx_status_t SGX_CDECL ocall_cryptoUtils_hash_to_cid_result(const char* cid)
{
	sgx_status_t status = SGX_SUCCESS;
	size_t _len_cid = cid ? strlen(cid) + 1 : 0;

	ms_ocall_cryptoUtils_hash_to_cid_result_t* ms = NULL;
	size_t ocalloc_size = sizeof(ms_ocall_cryptoUtils_hash_to_cid_result_t);
	void *__tmp = NULL;


	CHECK_ENCLAVE_POINTER(cid, _len_cid);

	if (ADD_ASSIGN_OVERFLOW(ocalloc_size, (cid != NULL) ? _len_cid : 0))
		return SGX_ERROR_INVALID_PARAMETER;

	__tmp = sgx_ocalloc(ocalloc_size);
	if (__tmp == NULL) {
		sgx_ocfree();
		return SGX_ERROR_UNEXPECTED;
	}
	ms = (ms_ocall_cryptoUtils_hash_to_cid_result_t*)__tmp;
	__tmp = (void *)((size_t)__tmp + sizeof(ms_ocall_cryptoUtils_hash_to_cid_result_t));
	ocalloc_size -= sizeof(ms_ocall_cryptoUtils_hash_to_cid_result_t);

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
	
	status = sgx_ocall(4, ms);

	if (status == SGX_SUCCESS) {
	}
	sgx_ocfree();
	return status;
}

sgx_status_t SGX_CDECL ocall_cryptoUtils_hex_string_to_bytes_result(uint8_t* data, size_t data_size)
{
	sgx_status_t status = SGX_SUCCESS;
	size_t _len_data = data_size;

	ms_ocall_cryptoUtils_hex_string_to_bytes_result_t* ms = NULL;
	size_t ocalloc_size = sizeof(ms_ocall_cryptoUtils_hex_string_to_bytes_result_t);
	void *__tmp = NULL;


	CHECK_ENCLAVE_POINTER(data, _len_data);

	if (ADD_ASSIGN_OVERFLOW(ocalloc_size, (data != NULL) ? _len_data : 0))
		return SGX_ERROR_INVALID_PARAMETER;

	__tmp = sgx_ocalloc(ocalloc_size);
	if (__tmp == NULL) {
		sgx_ocfree();
		return SGX_ERROR_UNEXPECTED;
	}
	ms = (ms_ocall_cryptoUtils_hex_string_to_bytes_result_t*)__tmp;
	__tmp = (void *)((size_t)__tmp + sizeof(ms_ocall_cryptoUtils_hex_string_to_bytes_result_t));
	ocalloc_size -= sizeof(ms_ocall_cryptoUtils_hex_string_to_bytes_result_t);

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
	status = sgx_ocall(5, ms);

	if (status == SGX_SUCCESS) {
	}
	sgx_ocfree();
	return status;
}

sgx_status_t SGX_CDECL ocall_config_get_file_path_result(const char* path)
{
	sgx_status_t status = SGX_SUCCESS;
	size_t _len_path = path ? strlen(path) + 1 : 0;

	ms_ocall_config_get_file_path_result_t* ms = NULL;
	size_t ocalloc_size = sizeof(ms_ocall_config_get_file_path_result_t);
	void *__tmp = NULL;


	CHECK_ENCLAVE_POINTER(path, _len_path);

	if (ADD_ASSIGN_OVERFLOW(ocalloc_size, (path != NULL) ? _len_path : 0))
		return SGX_ERROR_INVALID_PARAMETER;

	__tmp = sgx_ocalloc(ocalloc_size);
	if (__tmp == NULL) {
		sgx_ocfree();
		return SGX_ERROR_UNEXPECTED;
	}
	ms = (ms_ocall_config_get_file_path_result_t*)__tmp;
	__tmp = (void *)((size_t)__tmp + sizeof(ms_ocall_config_get_file_path_result_t));
	ocalloc_size -= sizeof(ms_ocall_config_get_file_path_result_t);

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
	
	status = sgx_ocall(7, ms);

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
	status = sgx_ocall(8, ms);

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
	
	status = sgx_ocall(9, ms);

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

sgx_status_t SGX_CDECL ocall_fileUtils_get_file_result(OmniStatus* retval, uint8_t* data, uint32_t data_size)
{
	sgx_status_t status = SGX_SUCCESS;
	size_t _len_data = data_size;

	ms_ocall_fileUtils_get_file_result_t* ms = NULL;
	size_t ocalloc_size = sizeof(ms_ocall_fileUtils_get_file_result_t);
	void *__tmp = NULL;


	CHECK_ENCLAVE_POINTER(data, _len_data);

	if (ADD_ASSIGN_OVERFLOW(ocalloc_size, (data != NULL) ? _len_data : 0))
		return SGX_ERROR_INVALID_PARAMETER;

	__tmp = sgx_ocalloc(ocalloc_size);
	if (__tmp == NULL) {
		sgx_ocfree();
		return SGX_ERROR_UNEXPECTED;
	}
	ms = (ms_ocall_fileUtils_get_file_result_t*)__tmp;
	__tmp = (void *)((size_t)__tmp + sizeof(ms_ocall_fileUtils_get_file_result_t));
	ocalloc_size -= sizeof(ms_ocall_fileUtils_get_file_result_t);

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
	status = sgx_ocall(10, ms);

	if (status == SGX_SUCCESS) {
		if (retval) *retval = ms->ms_retval;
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
	
	status = sgx_ocall(11, ms);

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
	
	status = sgx_ocall(12, ms);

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
	
	status = sgx_ocall(13, ms);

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
	
	status = sgx_ocall(14, ms);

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

sgx_status_t SGX_CDECL ocall_ipfs_get_block_result(uint8_t* data, uint32_t data_size)
{
	sgx_status_t status = SGX_SUCCESS;
	size_t _len_data = data_size;

	ms_ocall_ipfs_get_block_result_t* ms = NULL;
	size_t ocalloc_size = sizeof(ms_ocall_ipfs_get_block_result_t);
	void *__tmp = NULL;


	CHECK_ENCLAVE_POINTER(data, _len_data);

	if (ADD_ASSIGN_OVERFLOW(ocalloc_size, (data != NULL) ? _len_data : 0))
		return SGX_ERROR_INVALID_PARAMETER;

	__tmp = sgx_ocalloc(ocalloc_size);
	if (__tmp == NULL) {
		sgx_ocfree();
		return SGX_ERROR_UNEXPECTED;
	}
	ms = (ms_ocall_ipfs_get_block_result_t*)__tmp;
	__tmp = (void *)((size_t)__tmp + sizeof(ms_ocall_ipfs_get_block_result_t));
	ocalloc_size -= sizeof(ms_ocall_ipfs_get_block_result_t);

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
	status = sgx_ocall(15, ms);

	if (status == SGX_SUCCESS) {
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
	
	status = sgx_ocall(16, ms);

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

	status = sgx_ocall(17, ms);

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
	status = sgx_ocall(18, ms);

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
	
	status = sgx_ocall(19, ms);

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
	
	status = sgx_ocall(20, ms);

	if (status == SGX_SUCCESS) {
		if (retval) *retval = ms->ms_retval;
	}
	sgx_ocfree();
	return status;
}

sgx_status_t SGX_CDECL ocall_database_get_result(const char* value)
{
	sgx_status_t status = SGX_SUCCESS;
	size_t _len_value = value ? strlen(value) + 1 : 0;

	ms_ocall_database_get_result_t* ms = NULL;
	size_t ocalloc_size = sizeof(ms_ocall_database_get_result_t);
	void *__tmp = NULL;


	CHECK_ENCLAVE_POINTER(value, _len_value);

	if (ADD_ASSIGN_OVERFLOW(ocalloc_size, (value != NULL) ? _len_value : 0))
		return SGX_ERROR_INVALID_PARAMETER;

	__tmp = sgx_ocalloc(ocalloc_size);
	if (__tmp == NULL) {
		sgx_ocfree();
		return SGX_ERROR_UNEXPECTED;
	}
	ms = (ms_ocall_database_get_result_t*)__tmp;
	__tmp = (void *)((size_t)__tmp + sizeof(ms_ocall_database_get_result_t));
	ocalloc_size -= sizeof(ms_ocall_database_get_result_t);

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
	
	status = sgx_ocall(21, ms);

	if (status == SGX_SUCCESS) {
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
	
	status = sgx_ocall(22, ms);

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
	
	status = sgx_ocall(23, ms);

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
	
	status = sgx_ocall(24, ms);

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
	
	status = sgx_ocall(25, ms);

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
	
	status = sgx_ocall(26, ms);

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
	
	status = sgx_ocall(27, ms);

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
	status = sgx_ocall(28, ms);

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
	status = sgx_ocall(29, ms);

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
	status = sgx_ocall(30, ms);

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
	status = sgx_ocall(31, ms);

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
	status = sgx_ocall(32, ms);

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
	status = sgx_ocall(33, ms);

	if (status == SGX_SUCCESS) {
		if (retval) *retval = ms->ms_retval;
	}
	sgx_ocfree();
	return status;
}

#ifdef _MSC_VER
#pragma warning(pop)
#endif
