// unit.cpp: 定义应用程序的入口点。
//

#include "unit.h"
#include <stdio.h>
#include <stdarg.h>
#include <gtest/gtest.h>
#include "EnclaveHelper.h"
#include "app/config/Config.h"
#include <cpprest/http_client.h>

using namespace std;

int main(int argc, char** argv)
{
    omni::Config::get_instance()->initialize();
    int ret = EnclaveHelper::get_instance()->init_enclave();
    if (ret != 0) {
        return ret;
    }
    std::cout << "Running main() from gtest_main.cc\n";
    testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
