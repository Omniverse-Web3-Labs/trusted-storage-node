#pragma once

#define HASH_LENGTH 32

// fileStore
#define FILESTORE_CID "c"
#define FILESTORE_ROOT_HASH "r"
#define FILESTORE_DATA_HASH "d"
#define FILESTORE_LINKS "l"
#define FILESTORE_LINKS_NUM "n"
#define FILESTORE_ORIGIN_SIZE "o"
#define FILESTORE_SEALED_SIZE "s"
#define FILESTORE_BLOCK_TAG_SIZE 4

// ipfs
#define CID_LENGTH 46

// metadata
#define METADATA_DB_KEY "metadata"
#define METADATA_PUBKEY "pubkey"
#define METADATA_PRIKEY "prikey"
#define METADATA_PLOT "plot"
#define METADATA_FILES "files"
#define METADATA_FILES_TO_BE_STORED "files_to_be_stored"
#define METADATA_FILES_TO_BE_DELETED "files_to_be_deleted"
#define METADATA_PROFIT_ADDRESS "profit_address"

// plot
#define PLOT_REMAINING_TASK "plot_remaining_task"
#define PLOT_DATA_INFO "data-info.bin"

// reporter
#define REPORTER_PUB_KEY "enclave_public_key"
#define REPORTER_TIME_STAMP "enclave_timestamp"
#define REPORTER_FILE_SIZE "enclave_task_size"
#define REPORTER_PLOT_SIZE "enclave_idle_size"
#define REPORTER_ADDED_FILES "added_files"
#define REPORTER_DELETED_FILES "deleted_files"
#define REPORTER_SIGNATURE "enclave_signature"

// attester
#define ATTESTER_PUB_KEY "enclave_public_key"
#define ATTESTER_REWARD_ADDRESS "reward_address"
#define ATTESTER_REWARD_RATIO "staker_reward_ratio"