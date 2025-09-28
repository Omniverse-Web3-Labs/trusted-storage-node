#include <gtest/gtest.h>
#include "app/utils/FileUtils.h"

TEST(FileUtils_App, create_directory) {
	int omni_status;
	char path[] = "C:\\Omni\\test";
	bool ret = omni::FileUtils::get_instance()->create_directory(path);
	EXPECT_EQ(ret, true);
}

TEST(FileUtils_App, write_file) {
	int omni_status;
	char path[] = "C:\\Omni\\test\\testfile";
	uint8_t data[] = { 111, 58, 64, 11, 3, 105, 88, 79, 23 };
	bool ret = omni::FileUtils::get_instance()->write_file(path, data, sizeof(data));
	EXPECT_EQ(ret, true);
}

TEST(FileUtils_App, get_file) {
	char path[] = "C:\\Omni\\test\\testfile";
	std::shared_ptr<uint8_t> data;
	uint32_t data_size = 0;
	bool ret = omni::FileUtils::get_instance()->get_file(path, data, &data_size);
	EXPECT_EQ(ret, true);
	uint8_t origin_data[] = { 111, 58, 64, 11, 3, 105, 88, 79, 23 };
	int cmp_ret = memcmp(origin_data, data.get(), data_size);
	EXPECT_EQ(cmp_ret, 0);
	EXPECT_EQ(data_size, sizeof(origin_data));
}

TEST(FileUtils_App, rename) {
	int omni_status;
	char old_path[] = "C:\\Omni\\test\\testfile";
	char new_path[] = "C:\\Omni\\test\\testfile0";
	bool ret = omni::FileUtils::get_instance()->rename(old_path, new_path);
	EXPECT_EQ(ret, true);
}

TEST(FileUtils_App, rm_file) {
	int omni_status;
	char path[] = "C:\\Omni\\test\\testfile0";
	bool ret = omni::FileUtils::get_instance()->remove_file(path);
	EXPECT_EQ(ret, true);
}

TEST(FileUtils_App, rm_dir) {
	int omni_status;
	char path[] = "C:\\Omni\\test";
	bool ret = omni::FileUtils::get_instance()->remove_directory(path);
	EXPECT_EQ(ret, true);
}