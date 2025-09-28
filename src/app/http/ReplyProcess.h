#pragma once

#include "thread/YThread_11.hpp"
#include "thread/TSDataQueue.hpp"

#include <cpprest/http_msg.h>

#include <string>
#include <memory>
#include "WebMessage.h"

namespace omni_OffChain {
	class ReplyProcess :public YThread_11
	{
		ReplyProcess();
		ReplyProcess(const ReplyProcess&);
		ReplyProcess(ReplyProcess&&);

		ReplyProcess& operator = (const ReplyProcess&);
		ReplyProcess& operator = (ReplyProcess&&);
	public:
		~ReplyProcess();

		static ReplyProcess& GetInftance();

		virtual void TaskLooping();

		void addMessage(const WebMessage& msg);

	private:
		TSDataQueue<WebMessage>	_msgQueue;
	};
}
