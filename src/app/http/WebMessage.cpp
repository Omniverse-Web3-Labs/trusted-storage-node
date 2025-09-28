#include "WebMessage.h"

WebMessage::WebMessage(std::string uri, web::json::value& data) {
	this->uri = uri;
	this->data = data;
}

WebMessage::WebMessage(const WebMessage& value) {
	this->uri = value.uri;
	this->data = value.data;
}

std::string WebMessage::get_uri() {
	return this->uri;
}

web::json::value WebMessage::get_data() {
	return this->data;
}