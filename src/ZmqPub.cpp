#include "ZmqPub.hpp"

ZmqPub::~ZmqPub() {
	if (sock_.connected()) {
		sock_.set(zmq::sockopt::linger, 0);
		sock_.close();
	}
}

bool ZmqPub::publish_frame(const Frame &f) {
	if (!sock_.send(zmq::str_buffer("FRAME"), zmq::send_flags::sndmore)) {
		return false;
	}
	if (!sock_.send(zmq::buffer(&f, sizeof(Frame)), zmq::send_flags::none)) {
		return false;
	}
	return true;
}

bool ZmqPub::publish_alert(const std::string &alert_msg) {
	if (!sock_.send(zmq::str_buffer("ALERT"), zmq::send_flags::sndmore)) {
		return false;
	}
	if (!sock_.send(zmq::buffer(alert_msg), zmq::send_flags::none)) {
		return false;
	}
	return true;
}

bool ZmqPub::bind(uint16_t port)
{
	try {
		sock_.bind("tcp://127.0.0.1:" + std::to_string(port));
		if (!sock_.connected()) {
			return false;
		}
	} catch (zmq::error_t& e) {
		std::fprintf(stderr, "ERROR: %s", e.what());
		return false;
	}
	return true;
}
