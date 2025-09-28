#pragma once
#include <string>
#include <vector>
#include <map>
#include <memory>

#include "OmniStatus.h"
#include "IMetadata.h"

namespace omni {
	class StoredFile;
	class secp256k1_public_t;
	class secp256k1_private_t;

	class Metadata : public IMetadata {
	public:
		static Metadata* get_instance();
		OmniStatus initialize();
		secp256k1_public_t get_public_key();
		secp256k1_private_t get_private_key();
		std::string get_profit_address();
		OmniStatus add_file(const neb::CJsonObject& file_json);
		OmniStatus delete_file(const std::string cid);
		bool file_exist(std::string cid);
		bool file_to_be_deleted_exist(std::string cid);
		StoredFile* get_file_stored(std::string cid);
		StoredFile* get_file_to_be_stored(std::string cid);
		StoredFile* get_file_to_be_deleted(std::string cid);
		size_t get_stored_file_size();
		std::vector<std::string> get_cids_of_files_stored();
		std::vector<std::string> get_cids_of_files_to_be_stored();
		std::vector<std::string> get_cids_of_files_to_be_deleted();
		OmniStatus store_metadata();
		void deal_report_result(const std::vector<std::string> &cids_stored, const std::vector<std::string> &cids_deleted);
		uint64_t get_file_stored_size();
		void add_plot_file(std::shared_ptr<uint8_t> plot_file);
		size_t get_plot_size();
		std::shared_ptr<uint8_t> get_plotted_file_by_index(size_t index);
		void delete_plotted_file(size_t index);

	private:
		Metadata() {

		}
		~Metadata();
		OmniStatus restore_metadata();
		OmniStatus create_metadata();
		OmniStatus generate_keypair();

		std::string profit_address;	// used to receive mining reward and order reward
		secp256k1_private_t priv_key;	// used to sign report data
		secp256k1_public_t pub_key;	// used to verify report signature and used as machine id
		std::vector<std::shared_ptr<uint8_t>> files_plotted;	// store hash of plot data measured in G
		std::mutex files_plotted_mutex;	// mutex for files_plotted
		std::map<std::string, StoredFile*> files_stored;	// files stored in disk and has been reported to chain
		std::mutex files_stored_mutex;	// mutex for files_stored
		std::map<std::string, StoredFile*> files_to_be_stored;	// files stored in disk but has not been reported to chain
		std::mutex files_to_be_stored_mutex;	// mutex for files_to_be_stored
		std::map<std::string, StoredFile*> files_to_be_deleted;	// files to be deleted
		std::mutex files_to_be_deleted_mutex;	// mutex for files_to_be_deleted
		uint64_t file_stored_size = 0;	// size of files that have been reported to chain
		std::mutex file_stored_size_mutex;	// mutex for file_stored_size

		static Metadata* metadata;
	};
}