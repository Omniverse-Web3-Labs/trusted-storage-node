#include <gtest/gtest.h>
#include "app/ipfs/ipfs.h"

TEST(IPFS_App, is_online) {
	omni::IPFS* ipfs = omni::IPFS::get_instance();
	EXPECT_NE(ipfs, nullptr);
	bool is_online = ipfs->is_online();
	EXPECT_EQ(is_online, true);
}

TEST(IPFS_App, get_block) {
	omni::IPFS* ipfs = omni::IPFS::get_instance();
	EXPECT_NE(ipfs, nullptr);
	char cid[] = "QmRDgkoY5w9ot2qpe2NN1KCqJNwGJihZpb95hhXNNgKRAv";
	std::shared_ptr<uint8_t> p_data;
	size_t sz = ipfs->get_block(cid, p_data);
	EXPECT_EQ(sz, 3274);
}

TEST(IPFS_App, del) {
	omni::IPFS* ipfs = omni::IPFS::get_instance();
	EXPECT_NE(ipfs, nullptr);
	char cid[] = "QmRDgkoY5w9ot2qpe2NN1KCqJNwGJihZpb95hhXNNgKRAv";
	OmniStatus omni_status = ipfs->del(cid);
	EXPECT_EQ(omni_status, OmniStatus::OMNI_SUCCESS);
}