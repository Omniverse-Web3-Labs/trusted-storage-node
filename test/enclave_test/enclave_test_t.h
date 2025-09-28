#ifndef ENCLAVE_TEST_T_H__
#define ENCLAVE_TEST_T_H__

#include <stdint.h>
#include <wchar.h>
#include <stddef.h>
#include "sgx_edger8r.h" /* for sgx_ocall etc. */

#include "OmniStatus.h"

#define SGX_CAST(type, item) ((type)(item))

#ifdef __cplusplus
extern "C" {
#endif

OmniStatus ecall_metadata_initialize(void);
OmniStatus ecall_metadata_restore_metadata(void);
OmniStatus ecall_metadata_create_metadata(void);
OmniStatus ecall_metadata_generate_keypair(void);
OmniStatus ecall_metadata_store_metadata(void);
OmniStatus ecall_metadata_add_file_stored(const char* json_str);
OmniStatus ecall_fileStore_add_file(const char* cid);
OmniStatus ecall_fileStore_delete_file(const char* cid);
OmniStatus ecall_fileStore_check_file_store_status(const char* cid);
OmniStatus ecall_dataSeal_deal_file(const char* cid);
OmniStatus ecall_dataSeal_deal_block(const char* cid);
OmniStatus ecall_dataSeal_seal_chunk(void);
OmniStatus ecall_dataSeal_compute_root_hash(void);
OmniStatus ecall_fileUtils_rm_dir(const char* path);
OmniStatus ecall_fileUtils_rm_file(const char* path);
OmniStatus ecall_fileUtils_create_directory(const char* path);
OmniStatus ecall_fileUtils_write_file(const char* path, unsigned char* data, size_t data_size);
OmniStatus ecall_fileUtils_get_file(const char* path);
OmniStatus ecall_Utils_seal_data_mrsigner(uint8_t* src, size_t src_size);
void ecall_cryptoUtils_hexstring_safe(const void* vsrc, size_t len);
void ecall_cryptoUtils_hash_to_cid(uint8_t* hash, size_t hash_size);
void ecall_cryptoUtils_char_to_int(char a, int* b);
void ecall_cryptoUtils_hex_string_to_bytes(const char* data, size_t data_size);
int ecall_ipfs_is_online(void);
OmniStatus ecall_ipfs_get_block(char* cid);
OmniStatus ecall_ipfs_del(char* cid);
void ecall_config_get_file_path(void);
void ecall_config_set_profit_address(const char* profit_address);
void ecall_config_set_file_path(const char* path);
OmniStatus ecall_database_put(const char* key, const char* value);
OmniStatus ecall_database_get(const char* key);
OmniStatus ecall_database_del(const char* key);
OmniStatus ecall_log_error(const char* format, const char* param1, int param2, float param3);
OmniStatus ecall_log_warn(const char* format, const char* param1, int param2, float param3);
OmniStatus ecall_log_info(const char* format, const char* param1, int param2, float param3);
OmniStatus ecall_log_debug(const char* format, const char* param1, int param2, float param3);
OmniStatus ecall_storedFile_create(const char* json_str, void** p_stored_file);
void ecall_storedFile_destroy(void** p_stored_file);
void ecall_storedFile_get_cid(void** p_stored_file, char* p_cid, size_t len);
void ecall_storedFile_get_hash(void** p_stored_file, char* p_hash, size_t len);
void ecall_storedFile_get_origin_size(void** p_stored_file, size_t* size);
void ecall_storedFile_get_sealed_size(void** p_stored_file, size_t* size);
void ecall_validator_validation_task(void);
OmniStatus ecall_fileRandomInspector_random_inspect(void);
OmniStatus ecall_fileRandomInspector_validate_file(const char* cid);
OmniStatus ecall_fileValidator_validate_file(const char* cid);
OmniStatus ecall_fileValidator_validate_chunk(const char* cid, const char* chunk_hash);
OmniStatus ecall_fileValidator_validate_block(uint8_t* block_data, size_t block_size);
OmniStatus ecall_reporter_send_storage_proof(uint64_t time_stamp);
OmniStatus ecall_attester_enter_network(void);
OmniStatus ecall_plotScheduler_plot_increase(void);

sgx_status_t SGX_CDECL say_hello(void);
sgx_status_t SGX_CDECL ocall_free_buffer(OmniStatus* retval, uint8_t** buffer);
sgx_status_t SGX_CDECL ocall_sleep(uint64_t m_s);
sgx_status_t SGX_CDECL ocall_cryptoUtils_hexstring_safe_result(const char* hexstring);
sgx_status_t SGX_CDECL ocall_cryptoUtils_hash_to_cid_result(const char* cid);
sgx_status_t SGX_CDECL ocall_cryptoUtils_hex_string_to_bytes_result(uint8_t* data, size_t data_size);
sgx_status_t SGX_CDECL ocall_config_get_file_path_result(const char* path);
sgx_status_t SGX_CDECL ocall_fileUtils_create_directory(OmniStatus* retval, const char* path);
sgx_status_t SGX_CDECL ocall_fileUtils_write_file(OmniStatus* retval, const char* path, uint8_t* data, size_t data_size);
sgx_status_t SGX_CDECL ocall_fileUtils_get_file(OmniStatus* retval, const char* path, uint8_t** data, uint32_t* data_size);
sgx_status_t SGX_CDECL ocall_fileUtils_get_file_result(OmniStatus* retval, uint8_t* data, uint32_t data_size);
sgx_status_t SGX_CDECL ocall_fileUtils_remove_file(OmniStatus* retval, const char* path);
sgx_status_t SGX_CDECL ocall_fileUtils_remove_directory(OmniStatus* retval, const char* path);
sgx_status_t SGX_CDECL ocall_fileUtils_rename(OmniStatus* retval, const char* old_path, const char* new_path);
sgx_status_t SGX_CDECL ocall_ipfs_get_block(OmniStatus* retval, const char* cid, uint8_t** data, uint32_t* size);
sgx_status_t SGX_CDECL ocall_ipfs_get_block_result(uint8_t* data, uint32_t data_size);
sgx_status_t SGX_CDECL ocall_ipfs_del(OmniStatus* retval, const char* cid);
sgx_status_t SGX_CDECL ocall_ipfs_is_online(int* retval);
sgx_status_t SGX_CDECL ocall_database_put(OmniStatus* retval, const char* key, uint8_t* value, size_t value_size);
sgx_status_t SGX_CDECL ocall_database_get(OmniStatus* retval, const char* key, uint8_t** data, size_t* size);
sgx_status_t SGX_CDECL ocall_database_del(OmniStatus* retval, const char* key);
sgx_status_t SGX_CDECL ocall_database_get_result(const char* value);
sgx_status_t SGX_CDECL ocall_log_error(const char* value);
sgx_status_t SGX_CDECL ocall_log_warn(const char* value);
sgx_status_t SGX_CDECL ocall_log_info(const char* value);
sgx_status_t SGX_CDECL ocall_log_debug(const char* value);
sgx_status_t SGX_CDECL ocall_attester_send_register_message(OmniStatus* retval, const char* register_info);
sgx_status_t SGX_CDECL ocall_reporter_send_storage_proof(OmniStatus* retval, const char* proof);
sgx_status_t SGX_CDECL ocall_plot_do_plot(OmniStatus* retval, uint32_t plot_size);
sgx_status_t SGX_CDECL sgx_oc_cpuidex(int cpuinfo[4], int leaf, int subleaf);
sgx_status_t SGX_CDECL sgx_thread_wait_untrusted_event_ocall(int* retval, const void* self);
sgx_status_t SGX_CDECL sgx_thread_set_untrusted_event_ocall(int* retval, const void* waiter);
sgx_status_t SGX_CDECL sgx_thread_setwait_untrusted_events_ocall(int* retval, const void* waiter, const void* self);
sgx_status_t SGX_CDECL sgx_thread_set_multiple_untrusted_events_ocall(int* retval, const void** waiters, size_t total);

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif
