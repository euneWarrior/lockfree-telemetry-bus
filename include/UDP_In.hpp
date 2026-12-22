#ifndef UDP_IN_HPP
#define UDP_IN_HPP

#include "frame.hpp"
#include "spsc_ring.hpp"

#include <array>
#include <atomic>
#include <cstddef>
#include <sys/socket.h>
#include <unistd.h>


// Class used for implementing UDP ingest representation.
class UdpIn {
	
	public:
		UdpIn(SpscRingBuffer<Frame, 1024>& buff, uint16_t port) : port_(port), buff_(buff) {};
		~UdpIn() {if (sfd_ >= 0)  { close(sfd_); sfd_ = -1; }};
		
		bool connect();
		void produce(std::atomic<bool>& running);

		//getters
		uint64_t queued_count() const { return queued_.load(std::memory_order_relaxed);};
		uint64_t buff_drop_count() const { return buff_drop_.load(std::memory_order_relaxed);};

	private:
		uint16_t port_;
		SpscRingBuffer<Frame, 1024>& buff_;
		int sfd_{-1};

		std::atomic<uint64_t> queued_{0};
		std::atomic<uint64_t> buff_drop_{0};

		
};

#endif