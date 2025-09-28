#include <gtest/gtest.h>
#include "app/fileStore/FileStore.h"

TEST(FileStore_App, StoreFile) {
	omni::FileStore* fileStore = omni::FileStore::get_instance();
	EXPECT_NE(fileStore, nullptr);
	OmniStatus omni_status = fileStore->store_file("xxx");
	EXPECT_EQ(omni_status, OmniStatus::OMNI_SUCCESS);
}