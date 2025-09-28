#pragma once

// fileStore
#define FILESTORE_MAX_BLOCK_SIZE 500000	// to be continued, this should be modified with enclave.config.xml

// plot
#define PLOT_SIZE_PER_TURN 64
#define PLOT_RANDOM_DATA_SIZE 1048576 / 4
#define PLOT_RANDOM_DATA_NUM 1024 * 4

// fileValidator
#define FILEVALIDATOR_INSPECT_RATIO 0.005
#define FILEVALIDATOR_INSPECT_MIN_NUM 64

// plotValidator
#define PLOTVALIDATOR_INSPECT_RATIO 0.005
#define PLOTVALIDATOR_INSPECT_MIN_NUM 64
#define PLOTVALIDATOR_INSPECT_RATIO_OF_BLOCK 0.001

// validator
#define VALIDATOR_LOOP_WAIT_TIME 60

// log
#define LOG_BUF_SIZE 262144	// 256 * 1024