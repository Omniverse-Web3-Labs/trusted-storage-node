#include <iostream>
#include "ReplyProcess.h"
#include "app/fileStore/FileStore.h"
#include "app/plot/Plot.h"
#include "app/log/Log.h"

Omni_OffChain::ReplyProcess::ReplyProcess()
{

}

Omni_OffChain::ReplyProcess::~ReplyProcess()
{
}

Omni_OffChain::ReplyProcess& Omni_OffChain::ReplyProcess::GetInftance()
{
	// TODO: �ڴ˴����� return ���
	static ReplyProcess rp;

	return rp;
}

void Omni_OffChain::ReplyProcess::TaskLooping()
{
	auto msg2process = _msgQueue.pop();

	//���Ӵ�����Ϣ��ҵ���߼�
	//msg2process�Ǹ�std::shared_ptr<json::value>�ṹ
	std::cout << msg2process->get_uri() << std::endl;

	// get uri
	std::string uri = msg2process->get_uri();

	// get data
	web::json::value jv = msg2process->get_data();

	try {
		// add file
		if (uri.compare("/v0/filestore/add") == 0) {
			std::string cid = utility::conversions::to_utf8string(jv.at(U("cid")).as_string());
			omni::Log::get_instance()->info("add file %s\n", cid.c_str());
			omni::FileStore::get_instance()->store_file(cid);
		}
		// delete file
		else if (uri.compare("/v0/filestore/delete") == 0) {
			std::string cid = utility::conversions::to_utf8string(jv.at(U("cid")).as_string());
			omni::Log::get_instance()->info("delete file %s\n", cid.c_str());
			omni::FileStore::get_instance()->delete_file(cid);
		}
		// change plot
		else if (uri.compare("/v0/plot/change-plot") == 0) {
			int change = jv.at(U("size")).as_integer();
			omni::Log::get_instance()->info("change plot size %d\n", change);
			OmniStatus omni_status = omni::Plot::get_instance()->change_plot(change);
		}
		// get storage info
		else if (uri.compare("/v0/storageinfo") == 0) {

		}
	}
	catch (web::http::http_exception const& e) {
		printf("Http service error exception: %s\n", e.what());
	}
}

void Omni_OffChain::ReplyProcess::addMessage(const WebMessage& msg) {
	std::shared_ptr<WebMessage> msg_sPtr(new WebMessage(msg));

	_msgQueue.push(msg_sPtr);
}