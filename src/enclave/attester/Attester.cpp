#include <CJsonObject.hpp>
#include "Attester.h"
#include "log/Log.h"
#include "metadata/Metadata.h"
#include "utils/CryptoUtils.h"
#include "include/Resource.h"

namespace omni {
	Attester* Attester::attester = NULL;

	/**
	* @decription: single instance class function
	* @return: attester instance
	*/

	Attester* Attester::get_instance() {
		if (Attester::attester == NULL) {
			Attester::attester = new Attester();
		}

		return Attester::attester;
	}

	OmniStatus Attester::enter_network() {
		OmniStatus omni_status = OmniStatus::OMNI_SUCCESS;
		sgx_status_t sgx_status = SGX_SUCCESS;

		Log::get_instance()->info("Entering network...\n");

		// get pubkey
		secp256k1_public_t pubkey = Metadata::get_instance()->get_public_key();
		std::string pubkey_str = CryptoUtils::hexstring_safe(&(pubkey.data), sizeof(pubkey.data));

		// get profit address
		std::string profit_address = Metadata::get_instance()->get_profit_address();
		
		neb::CJsonObject register_json;
		register_json.Add(ATTESTER_PUB_KEY, pubkey_str);
		register_json.Add(ATTESTER_REWARD_ADDRESS, profit_address);
		register_json.Add(ATTESTER_REWARD_RATIO, 50);

		// send register message to network
		sgx_status = ocall_attester_send_register_message(&omni_status, register_json.ToString().c_str());
		if (SGX_SUCCESS != sgx_status) {
			Log::get_instance()->error("Send register message failed! SGX error code is: %#x\n", sgx_status);
			return OmniStatus::OMNI_REPORTER_SEND_PROOF_FAILED;
		}

		if (OmniStatus::OMNI_SUCCESS != omni_status) {
			Log::get_instance()->error("Send register message failed! Error code is: %d\n", omni_status);
			return omni_status;
		}

		return omni_status;
	}
}