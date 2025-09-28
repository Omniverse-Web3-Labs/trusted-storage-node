#include "enclave_t.h"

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
#include "enclave/validator/file/FileRandomInspector.h"
#include "enclave/validator/file/FileValidator.h"
#include "enclave/validator/Validator.h"
#include "enclave/attester/Attester.h"
#include "enclave/reporter/Reporter.h"
#include "enclave/plot/PlotScheduler.h"
#include <CJsonObject.hpp>

omni::DataSeal data_seal;

// metadata
OmniStatus ecall_metadata_initialize() {
	return omni::Metadata::get_instance()->initialize();
}

// fileStore
OmniStatus ecall_fileStore_add_file(const char* cid) {
	return omni::FileStore::get_instance()->add_file(cid);
}

OmniStatus ecall_fileStore_delete_file(const char* cid) {
	return omni::FileStore::get_instance()->delete_file(cid);
}

// dataSeal
OmniStatus ecall_dataSeal_deal_file(const char* cid) {
	OmniStatus omni_status = OmniStatus::OMNI_SUCCESS;
	omni_status = data_seal.deal_file(cid);
	return omni_status;
}

// CryptoUtils
void ecall_config_set_file_path(const char* path) {
	omni::Config::get_instance()->set_file_path(path);
}

void ecall_config_set_profit_address(const char* profit_address) {
	omni::Config::get_instance()->set_profit_address(profit_address);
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

OmniStatus ecall_fileValidator_validate_block(uint8_t* block_data, uint32_t block_size) {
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

void ecall_plotScheduler_set_remaining_plot_task(uint32_t remaining_task) {
	return omni::PlotScheduler::get_instance()->set_remaining_task(remaining_task);
}

void ecall_plotScheduler_change_plot_task(uint32_t changed_task) {
	omni::PlotScheduler::get_instance()->change_remaining_task(changed_task);
}