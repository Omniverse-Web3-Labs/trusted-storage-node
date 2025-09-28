#define _XKEYCHECK_H
#define private public
#include <gtest/gtest.h>
#include "app/process/Process.h"

TEST(Process_App, Initialize) {
	omni::Process* process = omni::Process::get_instance();
	EXPECT_NE(process, nullptr);
	bool ret = process->initialize();
	EXPECT_EQ(ret, true);
}

TEST(Process_App, InitializeConfig) {
	omni::Process* process = omni::Process::get_instance();
	EXPECT_NE(process, nullptr);
	bool ret = process->initialize_config();
	EXPECT_EQ(ret, true);
}

TEST(Process_App, InitializeEnclave) {
	omni::Process* process = omni::Process::get_instance();
	EXPECT_NE(process, nullptr);
	bool ret = process->initialize_enclave();
	EXPECT_EQ(ret, true);
}

//TEST(Process_App, CreatePath) {
//	omni::Process* process = omni::Process::get_instance();
//	EXPECT_NE(process, nullptr);
//	bool ret = process->initializez_components();
//	EXPECT_EQ(ret, true);
//}

//TEST(Process_App, Run) {
//	omni::Process* process = omni::Process::get_instance();
//	EXPECT_NE(process, nullptr);
//	int ret = process->run();
//	EXPECT_EQ(ret, 0);
//}
//
//TEST(Process_App, StartServer) {
//	omni::Process* process = omni::Process::get_instance();
//	EXPECT_NE(process, nullptr);
//	int ret = process->start_http_service();
//	EXPECT_EQ(ret, 0);
//}