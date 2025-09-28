#include "Database.h"
#include "app/log/Log.h"

namespace omni
{

    Database* Database::database = NULL;
    leveldb::DB* Database::db = NULL;

    /**
     * @desination: single instance class function to get instance
     * @return: log instance
     */
    Database* Database::get_instance()
    {
        if (Database::database == NULL)
        {
            if (Database::database == NULL)
            {
                Database::database = new Database();
            }
        }

        return Database::database;
    }

    /**
     * @desination: constructor
     */
    Database::Database()
    {
        leveldb::Options options;
        options.create_if_missing = true;
        leveldb::Status status = leveldb::DB::Open(options, "testdb", &(this->db));
        if (!status.ok()) {
            throw;
        }
        this->write_options.sync = true;
    }

    /**
     * @description: Close leveldb
     */
    Database::~Database()
    {
        if (this->db != NULL)
            delete this->db;
    }

    /**
     * @description: put key value pair
     * @param format -> data format
     */
    OmniStatus Database::put(std::string key, std::string value)
    {
        Log::get_instance()->info("key:%s,value:%s\n", key.c_str(), value.c_str());
        leveldb::Status status = this->db->Put(this->write_options, key, value);
        if (!status.ok()) {
            return OmniStatus::OMNI_DATABASE_PUT_FAILED;
        }
        return OmniStatus::OMNI_SUCCESS;
    }

    /**
     * @description: get value of key
     * @param format -> data format
     */
    OmniStatus Database::get(std::string key, std::string &value)
    {
        leveldb::Status status = this->db->Get(leveldb::ReadOptions(), key, &value);
        if (!status.ok()) {
            return OmniStatus::OMNI_DATABASE_GET_FAILED;
        }
        return OmniStatus::OMNI_SUCCESS;
    }

    /**
     * @description: delete key value pair
     * @param format -> data format
     */
    OmniStatus Database::del(std::string key)
    {
        leveldb::Status status = this->db->Delete(this->write_options, key);
        if (!status.ok()) {
            // log
            return OmniStatus::OMNI_DATABASE_DEL_FAILED;
        }
        return OmniStatus::OMNI_SUCCESS;
    }
} // namespace omni
