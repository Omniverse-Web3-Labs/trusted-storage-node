#include <stdio.h>
#include <string>
#include "enclave_test_u.h"
#include "app/utils/FileUtils.h"
#include "app/ipfs/IPFS.h"
#include "app/database/Database.h"
#include "app/plot/Plot.h"

std::string global_string;
uint8_t* global_bytes;
size_t global_size;

void say_hello() {
	printf("say_hello!!!");
}

OmniStatus ocall_free_buffer(uint8_t** buffer) {
	if (*buffer != NULL) {
		free(*buffer);
		*buffer = NULL;
	}

	return OmniStatus::OMNI_SUCCESS;
}

void ocall_sleep(uint64_t m_s) {
	omni::Utils::sleep(m_s);
}

// cryptoutils result
void ocall_cryptoUtils_hexstring_safe_result(const char* hexstring) {
	global_string = hexstring;
}

void ocall_cryptoUtils_hash_to_cid_result(const char* cid) {
	global_string = cid;
}

void ocall_cryptoUtils_hex_string_to_bytes_result(uint8_t* bytes, size_t bytes_size) {
	global_bytes = (uint8_t*)malloc(bytes_size);
	memcpy(global_bytes, bytes, bytes_size);
	global_size = bytes_size;
}

// config result
void ocall_config_get_file_path_result(const char* path) {
	global_string = path;
}

// fileUtils
OmniStatus ocall_fileUtils_create_directory(const char* path) {
	OmniStatus omni_status = OmniStatus::OMNI_SUCCESS;
	if (!omni::FileUtils::get_instance()->create_directory(path)) {
		omni_status = OmniStatus::OMNI_UNEXPECTED_ERROR;
	}
	return omni_status;
}

OmniStatus ocall_fileUtils_write_file(const char* path, uint8_t* data, size_t data_size) {
	OmniStatus omni_status = OmniStatus::OMNI_SUCCESS;
	if (!omni::FileUtils::get_instance()->write_file(path, data, data_size)) {
		omni_status = OmniStatus::OMNI_UNEXPECTED_ERROR;
	}
	return omni_status;
}

OmniStatus ocall_fileUtils_get_file(const char* path, uint8_t** data, uint32_t* data_size) {
	OmniStatus omni_status = OmniStatus::OMNI_SUCCESS;

	std::shared_ptr<uint8_t> ptr;
	if (!omni::FileUtils::get_instance()->get_file(path, ptr, data_size)) {
		return OmniStatus::OMNI_UNEXPECTED_ERROR;
	}
	
	*data = (uint8_t*)malloc(*data_size);
	memcpy(*data, ptr.get(), *data_size);

	return omni_status;
}

OmniStatus ocall_fileUtils_get_file_result(uint8_t* data, uint32_t data_size) {
	OmniStatus omni_status = OmniStatus::OMNI_SUCCESS;
	global_size = data_size;
	global_bytes = (uint8_t*)malloc(data_size);
	memcpy(global_bytes, data, data_size);
	return omni_status;
}

OmniStatus ocall_fileUtils_remove_file(const char* path) {
	OmniStatus omni_status = OmniStatus::OMNI_SUCCESS;
	if (!omni::FileUtils::get_instance()->remove_file(path)) {
		omni_status = OmniStatus::OMNI_UNEXPECTED_ERROR;
	}
	return omni_status;
}

OmniStatus ocall_fileUtils_remove_directory(const char* path) {
	OmniStatus omni_status = OmniStatus::OMNI_SUCCESS;
	if (!omni::FileUtils::get_instance()->remove_directory(path)) {
		omni_status = OmniStatus::OMNI_UNEXPECTED_ERROR;
	}
	return omni_status;
}

OmniStatus ocall_fileUtils_rename(const char* old_path, const char* new_path) {
	OmniStatus omni_status = OmniStatus::OMNI_SUCCESS;
	if (!omni::FileUtils::get_instance()->rename(old_path, new_path)) {
		omni_status = OmniStatus::OMNI_UNEXPECTED_ERROR;
	}
	return omni_status;
}

// ipfs
OmniStatus ocall_ipfs_get_block(const char* cid, uint8_t** data, uint32_t* size) {
	OmniStatus omni_status = OmniStatus::OMNI_SUCCESS;

	std::shared_ptr<uint8_t> ptr;
	*size = omni::IPFS::get_instance()->get_block(cid, ptr);

	if (0 == *size) {
		return OmniStatus::OMNI_IPFS_BLOCK_EMPTY;
	}

	*data = (uint8_t*)malloc(*size);
	memcpy(*data, ptr.get(), *size);

	return omni_status;
}

void ocall_ipfs_get_block_result(uint8_t* data, uint32_t data_size) {
	global_bytes = (uint8_t*)malloc(data_size);
	memcpy(global_bytes, data, data_size);
	global_size = data_size;
}

OmniStatus ocall_ipfs_del(const char* cid) {
	OmniStatus omni_status = OmniStatus::OMNI_SUCCESS;
	omni_status = omni::IPFS::get_instance()->del(cid);
	return omni_status;
}

int ocall_ipfs_is_online() {
	return omni::IPFS::get_instance()->is_online() ? 1 : 0;
}

// database
OmniStatus ocall_database_put(const char* key, uint8_t* value, size_t value_size) {
	OmniStatus omni_status = OmniStatus::OMNI_SUCCESS;
	std::string value_str((char*)value, value_size);
	omni_status = omni::Database::get_instance()->put(key, value_str);
	return omni_status;
}

OmniStatus ocall_database_get(const char* key, uint8_t** data, size_t* size) {
	OmniStatus omni_status = OmniStatus::OMNI_SUCCESS;
	std::string value;
	omni_status = omni::Database::get_instance()->get(key, value);
	*data = (uint8_t*)malloc(value.size());
	memcpy(*data, value.c_str(), value.size());
	*size = value.size();

	return omni_status;
}

OmniStatus ocall_database_del(const char* key) {
	OmniStatus omni_status = OmniStatus::OMNI_SUCCESS;
	omni_status = omni::Database::get_instance()->del(key);
	return omni_status;
}

void ocall_database_get_result(const char* value) {
	global_string = value;
}

// log
void ocall_log_error(const char* value) {
	omni::Log::get_instance()->error(value);
}

void ocall_log_warn(const char* value) {
	omni::Log::get_instance()->warn(value);
}

void ocall_log_info(const char* value) {
	omni::Log::get_instance()->info(value);
}

void ocall_log_debug(const char* value) {
	omni::Log::get_instance()->debug(value);
}

// attester
OmniStatus ocall_attester_send_register_message(const char* register_info) {
	OmniStatus omni_status = OmniStatus::OMNI_SUCCESS;

	omni_status = omni::Attester::get_instance()->send_register_message(register_info);

	return omni_status;
}

// reporter
OmniStatus ocall_reporter_send_storage_proof(const char* proof) {
	return omni::Reporter::get_instance()->report_storage_proof(proof);
}

// plot
OmniStatus ocall_plot_do_plot(uint32_t plot_size) {
	return omni::Plot::get_instance()->do_plot(plot_size);
}