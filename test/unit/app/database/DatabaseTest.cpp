#include <gtest/gtest.h>
#include "app/database/Database.h"

using namespace omni;

TEST(Database_App, GetInstance) {
	Database* db = Database::get_instance();
	EXPECT_NE(db, nullptr);
}

TEST(Database_App, Put) {
	Database* db = Database::get_instance();
	OmniStatus omni_status = db->put("test_key", "test_value");
	EXPECT_EQ(omni_status, OmniStatus::OMNI_SUCCESS);
}

TEST(Database_App, Get) {
	Database* db = Database::get_instance();
	std::string value;
	OmniStatus omni_status = db->get("test_key", value);
	EXPECT_STREQ(value.c_str(), "test_value");
}

TEST(Database_App, Del) {
	Database* db = Database::get_instance();
	OmniStatus omni_status = db->del("test_key");
	EXPECT_EQ(omni_status, OmniStatus::OMNI_SUCCESS);
}