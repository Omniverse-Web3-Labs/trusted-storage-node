#include <gtest/gtest.h>
#include "app/config/Config.h"

using namespace omni;

TEST(Cofing_App, initialize) {
	Config* config = Config::get_instance();
	bool ret = config->initialize();
	EXPECT_EQ(ret, true);
}

TEST(Config_App, get_plot_path) {
	Config* config = Config::get_instance();
	std::string path = config->get_plot_path();
	EXPECT_STREQ(path.c_str(), "C://Omni/plot");
}

TEST(Config_App, get_file_path) {
	Config* config = Config::get_instance();
	std::string path = config->get_file_path();
	EXPECT_STREQ(path.c_str(), "C://Omni/file");
}

TEST(Config_App, get_ipfs_url) {
	Config* config = Config::get_instance();
	std::string path = config->get_ipfs_url();
	EXPECT_STREQ(path.c_str(), "http://192.168.1.49:5001/api/v0");
}

TEST(Config_App, get_api_url) {
	Config* config = Config::get_instance();
	std::string path = config->get_api_url();
	EXPECT_STREQ(path.c_str(), "http://192.168.1.49:5001/api/v0");
}