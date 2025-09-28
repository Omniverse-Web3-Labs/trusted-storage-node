#include <gtest/gtest.h>
#include <json/CJsonObject.hpp>
#include "app/reporter/Reporter.h"

#define REPORTER_PUB_KEY "enclave_public_key"
#define REPORTER_TIME_STAMP "enclave_timestamp"
#define REPORTER_PLOT_SIZE "enclave_idle_size"
#define REPORTER_ADDED_FILES "added_files"
#define REPORTER_DELETED_FILES "deleted_files"
#define REPORTER_SIGNATURE "enclave_signature"

//TEST(Reporter_App, Run) {
//	omni::Reporter* reporter = omni::Reporter::get_instance();
//	EXPECT_NE(reporter, nullptr);
//	int ret = reporter->run();
//	EXPECT_EQ(ret, 0);
//}

TEST(Reporter_App, report_storage_proof) {
	omni::Reporter* reporter = omni::Reporter::get_instance();
	EXPECT_NE(reporter, nullptr);
	neb::CJsonObject proof_json;
	proof_json.Add(REPORTER_PUB_KEY, "123456");
	int ret = reporter->report_storage_proof(proof_json.ToString().c_str());
	EXPECT_EQ(ret, 0);
}