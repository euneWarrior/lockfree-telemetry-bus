#ifndef ZMQ_PUB_HPP
#define ZMQ_PUB_HPP

#include "frame.hpp"
#include "ITeleSink.hpp"
#include "spsc_ring.hpp"

#include <array>
#include <atomic>
#include <cstddef>
#include <cstdio>
#include <sys/socket.h>
#include <unistd.h>
#include <zmq.hpp>


// Class used for implementing zmq publisher of frames.
class ZmqPub : public ITeleSink {
	
	public:
		ZmqPub() : ctx_(), sock_(ctx_, zmq::socket_type::pub) {} ;
		~ZmqPub();

		bool publish_frame(const Frame& f) override;
		bool publish_alert(const std::string& alert_msg) override;

		bool bind(uint16_t port);

	private:
		zmq::context_t ctx_;
		zmq::socket_t sock_;
};

#endif