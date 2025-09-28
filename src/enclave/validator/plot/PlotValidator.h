#pragma once
#include <string>
#include <algorithm>
#include "OmniStatus.h"

#include "global.h"
#include "OmniStatus.h"
#include "Parameter.h"
#include "enclave_t.h"
#include "sgx_trts.h"
#include "metadata/Metadata.h"
#include "config/Config.h"
#include "utils/FileUtils.h"
#include "ipfs/IPFS.h"
#include "log/Log.h"
#include "metadata/IMetadata.h"

namespace omni {
	class PlotValidator {
	public:
		PlotValidator() {};
		OmniStatus validate_plotted_file(size_t index);
		OmniStatus validate_chunk(std::string cid, std::string chunk_hash, size_t index);
	};
}