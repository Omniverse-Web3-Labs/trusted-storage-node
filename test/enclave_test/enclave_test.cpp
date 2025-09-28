#include "enclave_test_t.h"

#include "sgx_trts.h"

#include "enclave/metadata/Metadata.h"
#include "enclave/fileStore/FileStore.h"
#include "enclave/fileStore/DataSeal.h"
#include "enclave/utils/FileUtils.h"
#include "enclave/utils/Utils.h"
#include "enclave/utils/CryptoUtils.h"
#include "enclave/ipfs/IPFS.h"
#include "enclave/database/Database.h"
#include "enclave/config/Config.h"
#include "enclave/log/Log.h"
#include "enclave/metadata/StoredFile.h"
#include "enclave/validator/Validator.h"
#include "enclave/fileValidator/FileRandomInspector.h"
#include "enclave/fileValidator/FileValidator.h"
#include "enclave/attester/Attester.h"
#include "enclave/reporter/Reporter.h"
#include "enclave/plot/PlotScheduler.h"
#include <CJsonObject.hpp>

omni::DataSeal data_seal;

// metadata
OmniStatus ecall_metadata_initialize() {
	return omni::Metadata::get_instance()->initialize();
}

OmniStatus ecall_metadata_restore_metadata() {
	return omni::Metadata::get_instance()->restore_metadata();
}

OmniStatus ecall_metadata_create_metadata() {
	return omni::Metadata::get_instance()->create_metadata();
}

OmniStatus ecall_metadata_generate_keypair() {
	return omni::Metadata::get_instance()->generate_keypair();
}

OmniStatus ecall_metadata_store_metadata() {
	return omni::Metadata::get_instance()->store_metadata();
}

OmniStatus ecall_metadata_add_file_stored(const char* json_str) {
	OmniStatus omni_status = OmniStatus::OMNI_SUCCESS;

	neb::CJsonObject file_json;
	if (!file_json.Parse(json_str)) {
		return OmniStatus::OMNI_UNEXPECTED_ERROR;
	}

	if (omni::Metadata::get_instance()->add_file(file_json) == NULL) {
		omni_status = OMNI_UNEXPECTED_ERROR;
	}

	return omni_status;
}

// fileStore
OmniStatus ecall_fileStore_add_file(const char* cid) {
	return omni::FileStore::get_instance()->add_file(cid);
}

OmniStatus ecall_fileStore_delete_file(const char* cid) {
	return omni::FileStore::get_instance()->delete_file(cid);
}

OmniStatus ecall_fileStore_check_file_store_status(const char* cid) {
	return omni::FileStore::get_instance()->check_file_able_to_store(cid);
}

// dataSeal
OmniStatus ecall_dataSeal_deal_file(const char* cid) {
	OmniStatus omni_status = OmniStatus::OMNI_SUCCESS;
	omni_status = data_seal.deal_file(cid);
	return omni_status;
}

OmniStatus ecall_dataSeal_deal_block(const char* cid) {
	OmniStatus omni_status = OmniStatus::OMNI_SUCCESS;
	omni_status = data_seal.deal_block(cid);
	return omni_status;
}

OmniStatus ecall_dataSeal_seal_chunk() {
	OmniStatus omni_status = OmniStatus::OMNI_SUCCESS;
	omni_status = data_seal.seal_chunk();
	return omni_status;
}

OmniStatus ecall_dataSeal_compute_root_hash() {
	OmniStatus omni_status = OmniStatus::OMNI_SUCCESS;
	omni_status = data_seal.compute_root_hash();
	return omni_status;
}

// FileUtil
OmniStatus ecall_fileUtils_rm_dir(const char* path) {
	return omni::FileUtils::remove_directory(path);
}

OmniStatus ecall_fileUtils_rm_file(const char* path) {
	return omni::FileUtils::remove_file(path);
}

OmniStatus ecall_fileUtils_create_directory(const char* path) {
	return omni::FileUtils::create_directory(path);
}

OmniStatus ecall_fileUtils_write_file(const char* path, unsigned char* data, size_t data_size) {
	return omni::FileUtils::write_file(path, data, data_size);
}

OmniStatus ecall_fileUtils_get_file(const char* path) {
	std::shared_ptr<uint8_t> data;
	uint32_t data_size;
	OmniStatus omni_status = omni::FileUtils::get_file(path, data, &data_size);
	if (OmniStatus::OMNI_SUCCESS != omni_status) {
		return omni_status;
	}

	sgx_status_t sgx_status = ocall_fileUtils_get_file_result(&omni_status, data.get(), data_size);
	if (SGX_SUCCESS != sgx_status) {
		return OmniStatus::OMNI_UNEXPECTED_ERROR;
	}

	if (OmniStatus::OMNI_SUCCESS != omni_status) {
		return omni_status;
	}

	return omni_status;
}

// IPFS
OmniStatus ecall_ipfs_get_block(char* cid) {
	std::shared_ptr<uint8_t> data;
	uint32_t size;
	OmniStatus omni_status = omni::IPFS::get_instance()->get_block(cid, data, &size);
	if (OmniStatus::OMNI_SUCCESS != omni_status) {
		return omni_status;
	}

	sgx_status_t sgx_status = ocall_ipfs_get_block_result(data.get(), size);
	if (SGX_SUCCESS != sgx_status) {
		return OmniStatus::OMNI_UNEXPECTED_ERROR;
	}

	return OmniStatus::OMNI_SUCCESS;
}

OmniStatus ecall_ipfs_del(char* cid) {
	return omni::IPFS::get_instance()->del(cid);
}

int ecall_ipfs_is_online() {
	return omni::IPFS::get_instance()->is_online() ? 1 : 0;
}

// Utils
OmniStatus ecall_Utils_seal_data_mrsigner(uint8_t* src, size_t src_size) {
	sgx_sealed_data_t* sealed_data;
	uint32_t sealed_data_size;
	return omni::Utils::seal_data_mrsigner(src, src_size, &sealed_data, &sealed_data_size);
}

// CryptoUtils
void ecall_cryptoUtils_hexstring_safe(const void* vsrc, size_t len) {
	std::string hexstring = omni::CryptoUtils::hexstring_safe(vsrc, len);
	
	sgx_status_t sgx_status = ocall_cryptoUtils_hexstring_safe_result(hexstring.c_str());
	if (SGX_SUCCESS != sgx_status) {
	}
}

void ecall_cryptoUtils_hash_to_cid(uint8_t* hash, size_t hash_size) {
	std::string cid = omni::CryptoUtils::hash_to_cid(hash);
	
	sgx_status_t sgx_status = ocall_cryptoUtils_hash_to_cid_result(cid.c_str());
	if (SGX_SUCCESS != sgx_status) {
	}
}

void ecall_cryptoUtils_char_to_int(const char a, int* b) {
	*b = omni::CryptoUtils::char_to_int(a);
}


void ecall_cryptoUtils_hex_string_to_bytes(const char* data, size_t data_size) {
	std::shared_ptr<uint8_t> bytes = omni::CryptoUtils::hex_string_to_bytes(data, data_size);
	ocall_cryptoUtils_hex_string_to_bytes_result(bytes.get(), data_size / 2);
}

// Config
void ecall_config_get_file_path() {
	std::string path = omni::Config::get_instance()->get_file_path();
	ocall_config_get_file_path_result(path.c_str());
	
}

void ecall_config_set_profit_address(const char* profit_address) {
	omni::Config::get_instance()->set_profit_address(profit_address);
}

void ecall_config_set_file_path(const char* path) {
	omni::Config::get_instance()->set_file_path(path);
}

// Database
OmniStatus ecall_database_put(const char* key, const char* value) {
	return omni::Database::get_instance()->put(key, value);
}

OmniStatus ecall_database_get(const char* key) {
	std::string value;
	OmniStatus omni_status = omni::Database::get_instance()->get(key, value);
	if (OmniStatus::OMNI_SUCCESS != omni_status) {
		return omni_status;
	}
	
	sgx_status_t sgx_status = ocall_database_get_result(value.c_str());
	if (SGX_SUCCESS != sgx_status) {
		return OmniStatus::OMNI_UNEXPECTED_ERROR;
	}

	return omni_status;
}

OmniStatus ecall_database_del(const char* key) {
	return omni::Database::get_instance()->del(key);
}

void error(const char* format, ...) {
	va_list va;
	va_start(va, format);
	char logBuf[1024];
	int n = vsnprintf(logBuf, 1024, format, va);
	va_end(va);
	std::string log_str(logBuf, n);
	//std::string log_str = "okokok";
	//sgx_status_t sgx_status = ocall_log_error(log_str.c_str());
}

// Log
OmniStatus ecall_log_error(const char* format, const char* param1, int param2, float param3) {
	return omni::Log::get_instance()->error(format, param1, param2, param3);
}

OmniStatus ecall_log_warn(const char* format, const char* param1, int param2, float param3) {
	return omni::Log::get_instance()->warn(format, param1, param2, param3);
}

OmniStatus ecall_log_info(const char* format, const char* param1, int param2, float param3) {
	return omni::Log::get_instance()->info(format, param1, param2, param3);
}

OmniStatus ecall_log_debug(const char* format, const char* param1, int param2, float param3) {
	return omni::Log::get_instance()->debug(format, param1, param2, param3);
}

// storedFile
OmniStatus ecall_storedFile_create(const char* json_str, void** p_stored_file) {
	OmniStatus omni_status;
	neb::CJsonObject file_json;
	if (!file_json.Parse(json_str)) {
		return OmniStatus::OMNI_UNEXPECTED_ERROR;
	}

	omni_status = omni::StoredFile::create_stored_file(file_json, (omni::StoredFile**)p_stored_file);
	return omni_status;
}

void ecall_storedFile_destroy(void** p_stored_file) {
	omni::StoredFile* stored_file = (omni::StoredFile*)*p_stored_file;
	delete stored_file;
}

void ecall_storedFile_get_cid(void** p_stored_file, char* p_cid, size_t len) {
	omni::StoredFile* stored_file = (omni::StoredFile*)*p_stored_file;
	std::string cid = stored_file->get_cid();
	if (cid.size() != len) {
		return;
	}
	memcpy(p_cid, cid.c_str(), cid.size());
}

void ecall_storedFile_get_hash(void** p_stored_file, char* p_hash, size_t len) {
	omni::StoredFile* stored_file = (omni::StoredFile*)*p_stored_file;
	std::string hash = stored_file->get_hash();
	if (hash.size() != len) {
		return;
	}
	memcpy(p_hash, hash.c_str(), hash.size());
}

void ecall_storedFile_get_origin_size(void** p_stored_file, size_t* size) {
	omni::StoredFile* stored_file = (omni::StoredFile*)*p_stored_file;
	*size = stored_file->get_origin_size();
}

void ecall_storedFile_get_sealed_size(void** p_stored_file, size_t* size) {
	omni::StoredFile* stored_file = (omni::StoredFile*)*p_stored_file;
	*size = stored_file->get_sealed_size();
}

// validator
void ecall_validator_validation_task() {
	omni::Validator::validation_task();
}

// fileRandomInspector
OmniStatus ecall_fileRandomInspector_random_inspect() {
	//omni::FileRandomInspector::get_instance()->set_metadata();
	return omni::FileRandomInspector::get_instance()->random_inspect();
}

OmniStatus ecall_fileRandomInspector_validate_file(const char* cid) {
	return omni::FileRandomInspector::get_instance()->validate_file(cid);
}

// fileValidator
OmniStatus ecall_fileValidator_validate_file(const char* cid) {
	omni::FileValidator file_validator;
	return file_validator.validate_file(cid);
}

OmniStatus ecall_fileValidator_validate_chunk(const char* cid, const char* chunk_hash) {
	omni::FileValidator file_validator;
	return file_validator.validate_chunk(cid, chunk_hash);
}

OmniStatus ecall_fileValidator_validate_block(uint8_t* block_data, size_t block_size) {
	omni::FileValidator file_validator;
	return file_validator.validate_block(block_data, block_size);
}

// reporter
OmniStatus ecall_reporter_send_storage_proof(uint64_t time_stamp) {
	return omni::Reporter::get_instance()->send_storage_proof(time_stamp);
}

// attester
OmniStatus ecall_attester_enter_network() {
	return omni::Attester::get_instance()->enter_network();
}

// plot
OmniStatus ecall_plotScheduler_plot_increase() {
	return omni::PlotScheduler::get_instance()->plot_increase();
}