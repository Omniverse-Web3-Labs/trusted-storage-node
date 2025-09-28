#pragma once
#include <string>
#include "cpprest/json.h"

class WebMessage
{
public:
	WebMessage(std::string uri, web::json::value &data);
	WebMessage(const WebMessage &value);
	std::string get_uri();
	web::json::value get_data();

private:
	std::string uri;
	web::json::value data;
};

