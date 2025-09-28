#include <gtest/gtest.h>
#include "app/attester/Attester.h"
#include "json/CJsonObject.hpp"

TEST(Attester_App, send_register_message) {
	omni::Attester* attester = omni::Attester::get_instance();
	EXPECT_NE(attester, nullptr);
	std::string pub_key = "79be667ef9dcbbac55a06295ce870b07029bfcdb2dce28d959f2815b16f81798483ada7726a3c4655da4fbfc0e1108a8fd17b448a68554199c47d08ffb10d4b8";
	std::string profit_address = "lat1pu6zeq72yu92krjjdjvtevvt38mgtvgpx9yk3v";
	neb::CJsonObject json;
	json.Add(pub_key);
	json.Add(profit_address);
	OmniStatus omni_status = attester->send_register_message(json.ToString());
	EXPECT_EQ(omni_status, OmniStatus::OMNI_SUCCESS);
}

//TEST(Attester_App, enter_network) {
//	omni::IPFS* ipfs = omni::IPFS::get_instance();
//	EXPECT_NE(ipfs, nullptr);
//	char cid[] = "QmRDgkoY5w9ot2qpe2NN1KCqJNwGJihZpb95hhXNNgKRAv";
//	char* p_data = NULL;
//	size_t sz = ipfs->get_block(cid, (uint8_t**)&p_data);
//	EXPECT_EQ(sz, 3274);
//}