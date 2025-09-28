#ifndef ENCLAVE_TEST_U_H__
#define ENCLAVE_TEST_U_H__

#include <stdint.h>
#include <wchar.h>
#include <stddef.h>
#include <string.h>
#include "sgx_edger8r.h" /* for sgx_status_t etc. */

#include "OmniStatus.h"

#define SGX_CAST(type, item) ((type)(item))

#ifdef __cplusplus
extern "C" {
#endif

#ifndef SAY_HELLO_DEFINED__
#define SAY_HELLO_DEFINED__
void SGX_UBRIDGE(SGX_NOCONVENTION, say_hello, (void));
#endif
#ifndef OCALL_FREE_BUFFER_DEFINED__
#define OCALL_FREE_BUFFER_DEFINED__
OmniStatus SGX_UBRIDGE(SGX_NOCONVENTION, ocall_free_buffer, (uint8_t** buffer));
#endif
#ifndef OCALL_SLEEP_DEFINED__
#define OCALL_SLEEP_DEFINED__
void SGX_UBRIDGE(SGX_NOCONVENTION, ocall_sleep, (uint64_t m_s));
#endif
#ifndef OCALL_CRYPTOUTILS_HEXSTRING_SAFE_RESULT_DEFINED__
#define OCALL_CRYPTOUTILS_HEXSTRING_SAFE_RESULT_DEFINED__
void SGX_UBRIDGE(SGX_NOCONVENTION, ocall_cryptoUtils_hexstring_safe_result, (const char* hexstring));
#endif
#ifndef OCALL_CRYPTOUTILS_HASH_TO_CID_RESULT_DEFINED__
#define OCALL_CRYPTOUTILS_HASH_TO_CID_RESULT_DEFINED__
void SGX_UBRIDGE(SGX_NOCONVENTION, ocall_cryptoUtils_hash_to_cid_result, (const char* cid));
#endif
#ifndef OCALL_CRYPTOUTILS_HEX_STRING_TO_BYTES_RESULT_DEFINED__
#define OCALL_CRYPTOUTILS_HEX_STRING_TO_BYTES_RESULT_DEFINED__
void SGX_UBRIDGE(SGX_NOCONVENTION, ocall_cryptoUtils_hex_string_to_bytes_result, (uint8_t* data, size_t data_size));
#endif
#ifndef OCALL_CONFIG_GET_FILE_PATH_RESULT_DEFINED__
#define OCALL_CONFIG_GET_FILE_PATH_RESULT_DEFINED__
void SGX_UBRIDGE(SGX_NOCONVENTION, ocall_config_get_file_path_result, (const char* path));
#endif
#ifndef OCALL_FILEUTILS_CREATE_DIRECTORY_DEFINED__
#define OCALL_FILEUTILS_CREATE_DIRECTORY_DEFINED__
OmniStatus SGX_UBRIDGE(SGX_NOCONVENTION, ocall_fileUtils_create_directory, (const char* path));
#endif
#ifndef OCALL_FILEUTILS_WRITE_FILE_DEFINED__
#define OCALL_FILEUTILS_WRITE_FILE_DEFINED__
OmniStatus SGX_UBRIDGE(SGX_NOCONVENTION, ocall_fileUtils_write_file, (const char* path, uint8_t* data, size_t data_size));
#endif
#ifndef OCALL_FILEUTILS_GET_FILE_DEFINED__
#define OCALL_FILEUTILS_GET_FILE_DEFINED__
OmniStatus SGX_UBRIDGE(SGX_NOCONVENTION, ocall_fileUtils_get_file, (const char* path, uint8_t** data, uint32_t* data_size));
#endif
#ifndef OCALL_FILEUTILS_GET_FILE_RESULT_DEFINED__
#define OCALL_FILEUTILS_GET_FILE_RESULT_DEFINED__
OmniStatus SGX_UBRIDGE(SGX_NOCONVENTION, ocall_fileUtils_get_file_result, (uint8_t* data, uint32_t data_size));
#endif
#ifndef OCALL_FILEUTILS_REMOVE_FILE_DEFINED__
#define OCALL_FILEUTILS_REMOVE_FILE_DEFINED__
OmniStatus SGX_UBRIDGE(SGX_NOCONVENTION, ocall_fileUtils_remove_file, (const char* path));
#endif
#ifndef OCALL_FILEUTILS_REMOVE_DIRECTORY_DEFINED__
#define OCALL_FILEUTILS_REMOVE_DIRECTORY_DEFINED__
OmniStatus SGX_UBRIDGE(SGX_NOCONVENTION, ocall_fileUtils_remove_directory, (const char* path));
#endif
#ifndef OCALL_FILEUTILS_RENAME_DEFINED__
#define OCALL_FILEUTILS_RENAME_DEFINED__
OmniStatus SGX_UBRIDGE(SGX_NOCONVENTION, ocall_fileUtils_rename, (const char* old_path, const char* new_path));
#endif
#ifndef OCALL_IPFS_GET_BLOCK_DEFINED__
#define OCALL_IPFS_GET_BLOCK_DEFINED__
OmniStatus SGX_UBRIDGE(SGX_NOCONVENTION, ocall_ipfs_get_block, (const char* cid, uint8_t** data, uint32_t* size));
#endif
#ifndef OCALL_IPFS_GET_BLOCK_RESULT_DEFINED__
#define OCALL_IPFS_GET_BLOCK_RESULT_DEFINED__
void SGX_UBRIDGE(SGX_NOCONVENTION, ocall_ipfs_get_block_result, (uint8_t* data, uint32_t data_size));
#endif
#ifndef OCALL_IPFS_DEL_DEFINED__
#define OCALL_IPFS_DEL_DEFINED__
OmniStatus SGX_UBRIDGE(SGX_NOCONVENTION, ocall_ipfs_del, (const char* cid));
#endif
#ifndef OCALL_IPFS_IS_ONLINE_DEFINED__
#define OCALL_IPFS_IS_ONLINE_DEFINED__
int SGX_UBRIDGE(SGX_NOCONVENTION, ocall_ipfs_is_online, (void));
#endif
#ifndef OCALL_DATABASE_PUT_DEFINED__
#define OCALL_DATABASE_PUT_DEFINED__
OmniStatus SGX_UBRIDGE(SGX_NOCONVENTION, ocall_database_put, (const char* key, uint8_t* value, size_t value_size));
#endif
#ifndef OCALL_DATABASE_GET_DEFINED__
#define OCALL_DATABASE_GET_DEFINED__
OmniStatus SGX_UBRIDGE(SGX_NOCONVENTION, ocall_database_get, (const char* key, uint8_t** data, size_t* size));
#endif
#ifndef OCALL_DATABASE_DEL_DEFINED__
#define OCALL_DATABASE_DEL_DEFINED__
OmniStatus SGX_UBRIDGE(SGX_NOCONVENTION, ocall_database_del, (const char* key));
#endif
#ifndef OCALL_DATABASE_GET_RESULT_DEFINED__
#define OCALL_DATABASE_GET_RESULT_DEFINED__
void SGX_UBRIDGE(SGX_NOCONVENTION, ocall_database_get_result, (const char* value));
#endif
#ifndef OCALL_LOG_ERROR_DEFINED__
#define OCALL_LOG_ERROR_DEFINED__
void SGX_UBRIDGE(SGX_NOCONVENTION, ocall_log_error, (const char* value));
#endif
#ifndef OCALL_LOG_WARN_DEFINED__
#define OCALL_LOG_WARN_DEFINED__
void SGX_UBRIDGE(SGX_NOCONVENTION, ocall_log_warn, (const char* value));
#endif
#ifndef OCALL_LOG_INFO_DEFINED__
#define OCALL_LOG_INFO_DEFINED__
void SGX_UBRIDGE(SGX_NOCONVENTION, ocall_log_info, (const char* value));
#endif
#ifndef OCALL_LOG_DEBUG_DEFINED__
#define OCALL_LOG_DEBUG_DEFINED__
void SGX_UBRIDGE(SGX_NOCONVENTION, ocall_log_debug, (const char* value));
#endif
#ifndef OCALL_ATTESTER_SEND_REGISTER_MESSAGE_DEFINED__
#define OCALL_ATTESTER_SEND_REGISTER_MESSAGE_DEFINED__
OmniStatus SGX_UBRIDGE(SGX_NOCONVENTION, ocall_attester_send_register_message, (const char* register_info));
#endif
#ifndef OCALL_REPORTER_SEND_STORAGE_PROOF_DEFINED__
#define OCALL_REPORTER_SEND_STORAGE_PROOF_DEFINED__
OmniStatus SGX_UBRIDGE(SGX_NOCONVENTION, ocall_reporter_send_storage_proof, (const char* proof));
#endif
#ifndef OCALL_PLOT_DO_PLOT_DEFINED__
#define OCALL_PLOT_DO_PLOT_DEFINED__
OmniStatus SGX_UBRIDGE(SGX_NOCONVENTION, ocall_plot_do_plot, (uint32_t plot_size));
#endif
#ifndef SGX_OC_CPUIDEX_DEFINED__
#define SGX_OC_CPUIDEX_DEFINED__
void SGX_UBRIDGE(SGX_CDECL, sgx_oc_cpuidex, (int cpuinfo[4], int leaf, int subleaf));
#endif
#ifndef SGX_THREAD_WAIT_UNTRUSTED_EVENT_OCALL_DEFINED__
#define SGX_THREAD_WAIT_UNTRUSTED_EVENT_OCALL_DEFINED__
int SGX_UBRIDGE(SGX_CDECL, sgx_thread_wait_untrusted_event_ocall, (const void* self));
#endif
#ifndef SGX_THREAD_SET_UNTRUSTED_EVENT_OCALL_DEFINED__
#define SGX_THREAD_SET_UNTRUSTED_EVENT_OCALL_DEFINED__
int SGX_UBRIDGE(SGX_CDECL, sgx_thread_set_untrusted_event_ocall, (const void* waiter));
#endif
#ifndef SGX_THREAD_SETWAIT_UNTRUSTED_EVENTS_OCALL_DEFINED__
#define SGX_THREAD_SETWAIT_UNTRUSTED_EVENTS_OCALL_DEFINED__
int SGX_UBRIDGE(SGX_CDECL, sgx_thread_setwait_untrusted_events_ocall, (const void* waiter, const void* self));
#endif
#ifndef SGX_THREAD_SET_MULTIPLE_UNTRUSTED_EVENTS_OCALL_DEFINED__
#define SGX_THREAD_SET_MULTIPLE_UNTRUSTED_EVENTS_OCALL_DEFINED__
int SGX_UBRIDGE(SGX_CDECL, sgx_thread_set_multiple_untrusted_events_ocall, (const void** waiters, size_t total));
#endif

sgx_status_t ecall_metadata_initialize(sgx_enclave_id_t eid, OmniStatus* retval);
sgx_status_t ecall_metadata_restore_metadata(sgx_enclave_id_t eid, OmniStatus* retval);
sgx_status_t ecall_metadata_create_metadata(sgx_enclave_id_t eid, OmniStatus* retval);
sgx_status_t ecall_metadata_generate_keypair(sgx_enclave_id_t eid, OmniStatus* retval);
sgx_status_t ecall_metadata_store_metadata(sgx_enclave_id_t eid, OmniStatus* retval);
sgx_status_t ecall_metadata_add_file_stored(sgx_enclave_id_t eid, OmniStatus* retval, const char* json_str);
sgx_status_t ecall_fileStore_add_file(sgx_enclave_id_t eid, OmniStatus* retval, const char* cid);
sgx_status_t ecall_fileStore_delete_file(sgx_enclave_id_t eid, OmniStatus* retval, const char* cid);
sgx_status_t ecall_fileStore_check_file_store_status(sgx_enclave_id_t eid, OmniStatus* retval, const char* cid);
sgx_status_t ecall_dataSeal_deal_file(sgx_enclave_id_t eid, OmniStatus* retval, const char* cid);
sgx_status_t ecall_dataSeal_deal_block(sgx_enclave_id_t eid, OmniStatus* retval, const char* cid);
sgx_status_t ecall_dataSeal_seal_chunk(sgx_enclave_id_t eid, OmniStatus* retval);
sgx_status_t ecall_dataSeal_compute_root_hash(sgx_enclave_id_t eid, OmniStatus* retval);
sgx_status_t ecall_fileUtils_rm_dir(sgx_enclave_id_t eid, OmniStatus* retval, const char* path);
sgx_status_t ecall_fileUtils_rm_file(sgx_enclave_id_t eid, OmniStatus* retval, const char* path);
sgx_status_t ecall_fileUtils_create_directory(sgx_enclave_id_t eid, OmniStatus* retval, const char* path);
sgx_status_t ecall_fileUtils_write_file(sgx_enclave_id_t eid, OmniStatus* retval, const char* path, unsigned char* data, size_t data_size);
sgx_status_t ecall_fileUtils_get_file(sgx_enclave_id_t eid, OmniStatus* retval, const char* path);
sgx_status_t ecall_Utils_seal_data_mrsigner(sgx_enclave_id_t eid, OmniStatus* retval, uint8_t* src, size_t src_size);
sgx_status_t ecall_cryptoUtils_hexstring_safe(sgx_enclave_id_t eid, const void* vsrc, size_t len);
sgx_status_t ecall_cryptoUtils_hash_to_cid(sgx_enclave_id_t eid, uint8_t* hash, size_t hash_size);
sgx_status_t ecall_cryptoUtils_char_to_int(sgx_enclave_id_t eid, char a, int* b);
sgx_status_t ecall_cryptoUtils_hex_string_to_bytes(sgx_enclave_id_t eid, const char* data, size_t data_size);
sgx_status_t ecall_ipfs_is_online(sgx_enclave_id_t eid, int* retval);
sgx_status_t ecall_ipfs_get_block(sgx_enclave_id_t eid, OmniStatus* retval, char* cid);
sgx_status_t ecall_ipfs_del(sgx_enclave_id_t eid, OmniStatus* retval, char* cid);
sgx_status_t ecall_config_get_file_path(sgx_enclave_id_t eid);
sgx_status_t ecall_config_set_profit_address(sgx_enclave_id_t eid, const char* profit_address);
sgx_status_t ecall_config_set_file_path(sgx_enclave_id_t eid, const char* path);
sgx_status_t ecall_database_put(sgx_enclave_id_t eid, OmniStatus* retval, const char* key, const char* value);
sgx_status_t ecall_database_get(sgx_enclave_id_t eid, OmniStatus* retval, const char* key);
sgx_status_t ecall_database_del(sgx_enclave_id_t eid, OmniStatus* retval, const char* key);
sgx_status_t ecall_log_error(sgx_enclave_id_t eid, OmniStatus* retval, const char* format, const char* param1, int param2, float param3);
sgx_status_t ecall_log_warn(sgx_enclave_id_t eid, OmniStatus* retval, const char* format, const char* param1, int param2, float param3);
sgx_status_t ecall_log_info(sgx_enclave_id_t eid, OmniStatus* retval, const char* format, const char* param1, int param2, float param3);
sgx_status_t ecall_log_debug(sgx_enclave_id_t eid, OmniStatus* retval, const char* format, const char* param1, int param2, float param3);
sgx_status_t ecall_storedFile_create(sgx_enclave_id_t eid, OmniStatus* retval, const char* json_str, void** p_stored_file);
sgx_status_t ecall_storedFile_destroy(sgx_enclave_id_t eid, void** p_stored_file);
sgx_status_t ecall_storedFile_get_cid(sgx_enclave_id_t eid, void** p_stored_file, char* p_cid, size_t len);
sgx_status_t ecall_storedFile_get_hash(sgx_enclave_id_t eid, void** p_stored_file, char* p_hash, size_t len);
sgx_status_t ecall_storedFile_get_origin_size(sgx_enclave_id_t eid, void** p_stored_file, size_t* size);
sgx_status_t ecall_storedFile_get_sealed_size(sgx_enclave_id_t eid, void** p_stored_file, size_t* size);
sgx_status_t ecall_validator_validation_task(sgx_enclave_id_t eid);
sgx_status_t ecall_fileRandomInspector_random_inspect(sgx_enclave_id_t eid, OmniStatus* retval);
sgx_status_t ecall_fileRandomInspector_validate_file(sgx_enclave_id_t eid, OmniStatus* retval, const char* cid);
sgx_status_t ecall_fileValidator_validate_file(sgx_enclave_id_t eid, OmniStatus* retval, const char* cid);
sgx_status_t ecall_fileValidator_validate_chunk(sgx_enclave_id_t eid, OmniStatus* retval, const char* cid, const char* chunk_hash);
sgx_status_t ecall_fileValidator_validate_block(sgx_enclave_id_t eid, OmniStatus* retval, uint8_t* block_data, size_t block_size);
sgx_status_t ecall_reporter_send_storage_proof(sgx_enclave_id_t eid, OmniStatus* retval, uint64_t time_stamp);
sgx_status_t ecall_attester_enter_network(sgx_enclave_id_t eid, OmniStatus* retval);
sgx_status_t ecall_plotScheduler_plot_increase(sgx_enclave_id_t eid, OmniStatus* retval);

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif
