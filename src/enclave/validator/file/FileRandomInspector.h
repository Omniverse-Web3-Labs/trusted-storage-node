#pragma once
#include <string>
#include <algorithm>
#include <mutex>

#include "OmniStatus.h"
#include "metadata/IMetadata.h"

namespace omni {
	class FileRandomInspector {
	public:
		static FileRandomInspector* get_instance();
		OmniStatus random_inspect();
		OmniStatus validate_file(std::string cid);
		bool get_validated_file_proof();
		void clear_validated_file_proof();
		void set_metadata(IMetadata* m) {
			metadata = m;
		};

	private:
		static FileRandomInspector* file_random_inspector;
		bool validated_file_proof = false; // generating storage proof will set this value to false
		std::mutex validated_file_proof_mutex;	// mutex for validated_file_proof
		IMetadata* metadata;
	};
}