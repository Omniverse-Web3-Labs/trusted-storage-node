# CMakeList.txt: unit 的 CMake 项目，在此处包括源代码并定义
# 项目特定的逻辑。
#
cmake_minimum_required (VERSION 3.8)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED True)

project(unit)

set(SRC_PATH "C:/George/storage_service/src")
set(UNTRUSTED_BRIDGE_PATH "C:/George/storage_service/test/enclave_test")
set(SGX_INSTALL_PATH "C:/Program Files (x86)/Intel/IntelSGXSDK")
set(LEVELDB_PATH "C:/George/work/leveldb")
set(THIRD_PART_SRC_PATH "C:/George/storage_service/third_part")

configure_file(
	"${PROJECT_SOURCE_DIR}/app/include/global.h.in" "${PROJECT_SOURCE_DIR}/app/include/global.h"
)

FILE(GLOB_RECURSE APP_SRCS "${SRC_PATH}/app/*/*.cpp")
FILE(GLOB_RECURSE TEST_SRCS "app/*.cpp" "enclave/*.cpp" "unit.cpp" "ocalls.cpp" "EnclaveHelper.cpp")
FILE(GLOB_RECURSE JSON_SRCS "${THIRD_PART_SRC_PATH}/json/CJsonObject.cpp" "${THIRD_PART_SRC_PATH}/json/cJSON.c")
FILE(GLOB_RECURSE THREAD_SRCS "${THIRD_PART_SRC_PATH}/thread/*.cpp")

foreach(f ${APP_SRCS}) 
    if(f MATCHES "bridge") 
        list(REMOVE_ITEM APP_SRCS ${f})
        break()
    endif() 
endforeach() 

LINK_DIRECTORIES("C:/Program Files (x86)/Intel/IntelSGXSDK/bin/x64/Debug")
LINK_DIRECTORIES("C:/George/work/leveldb/lib")
LINK_DIRECTORIES("C:/George/storage_service/third_part/cpprest/lib")

# 将源代码添加到此项目的可执行文件。
add_executable (unit ${TEST_SRCS} "${UNTRUSTED_BRIDGE_PATH}/enclave_test_u.c" ${APP_SRCS} ${JSON_SRCS} ${THREAD_SRCS})

# TODO: 如有需要，请添加测试并安装目标。
# GoogleTest requires at least C++11
set(CMAKE_CXX_STANDARD 11)

include(FetchContent)
FetchContent_Declare(
  googletest
  URL https://github.com/google/googletest/archive/609281088cfefc76f9d0ce82e1ff6c30cc3591e5.zip
)
# For Windows: Prevent overriding the parent project's compiler/linker settings
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

enable_testing()

target_link_libraries(
  unit
  leveldb
  gtest_main
  sgx_urts
  cpprest_2_10d
)

include(GoogleTest)
gtest_discover_tests(unit)

target_include_directories(unit PUBLIC ${SRC_PATH} "${SGX_INSTALL_PATH}/include" "${LEVELDB_PATH}/include"
"${PROJECT_SOURCE_DIR}/app/include" "${THIRD_PART_SRC_PATH}" ${UNTRUSTED_BRIDGE_PATH} )