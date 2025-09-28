#include "Config.h"
#include "enclave_t.h"

namespace omni {
    Config* Config::config = NULL;

    /**
    * @decription: single instance class function
    * @return: Config instance
    */

    Config* Config::get_instance() {
        if (Config::config == NULL) {
            Config::config = new Config();
        }

        return Config::config;
    }

    /**
    * @description: get file path
    * @param cid: pointer to Config content id
    * @return: omni status
    */
    std::string Config::get_file_path() {
        return this->file_path;
    }

    void Config::set_file_path(const char* path) {
        this->file_path = path;
    }

    std::string Config::get_profit_address() {
        return this->profit_address;
    }

    void Config::set_profit_address(const char* profit_address) {
        this->profit_address = profit_address;
    }

    std::string Config::get_plot_path() {
        //return this->plot_path;
        return this->file_path + "/plot";
    }
}