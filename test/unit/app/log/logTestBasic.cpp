#include <gtest/gtest.h>
#include "../util/helper.h"
#include "app/log/Log.h"

using namespace omni;

extern char g_print_buf[];

TEST(Log_App, error) {
	Log* log = Log::get_instance();
	log->error("log error test, param str: %s, int: %d, float:%f", "string", 3, 3.14159f);
	char buf[1024];
	sprintf(buf, "log error test, param str: %s, int: %d, float:%f", "string", 3, 3.14159f);
	EXPECT_STREQ(g_print_buf, buf);
}

TEST(Log_App, warn) {
	Log* log = Log::get_instance();
	log->error("log warn test, param str: %s, int: %d, float:%f", "string", 3, 3.14159f);
	char buf[1024];
	sprintf(buf, "log warn test, param str: %s, int: %d, float:%f", "string", 3, 3.14159f);
	EXPECT_STREQ(g_print_buf, buf);
}

TEST(Log_App, info) {
	Log* log = Log::get_instance();
	log->error("log info test, param str: %s, int: %d, float:%f", "string", 3, 3.14159f);
	char buf[1024];
	sprintf(buf, "log info test, param str: %s, int: %d, float:%f", "string", 3, 3.14159f);
	EXPECT_STREQ(g_print_buf, buf);
}

TEST(Log_App, debug) {
	Log* log = Log::get_instance();
	log->error("log error debug, param str: %s, int: %d, float:%f", "string", 3, 3.14159f);
	char buf[1024];
	sprintf(buf, "log error debug, param str: %s, int: %d, float:%f", "string", 3, 3.14159f);
	EXPECT_STREQ(g_print_buf, buf);
}