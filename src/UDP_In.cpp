#include "UDP_In.hpp"
#include <cerrno>
#include <cstring>
#include <netinet/in.h>
#include <sys/socket.h>
#include <sys/time.h>
#include <unistd.h>

bool UdpIn::connect() {
	sfd_ = socket(AF_INET, SOCK_DGRAM, 0);
	if (sfd_ < 0) {
		return false;
	}

	struct timeval tv{};
	tv.tv_sec = 0;
	tv.tv_usec = 100000;
	if (setsockopt(sfd_, SOL_SOCKET, SO_RCVTIMEO, &tv, sizeof(tv)) < 0) {
    	return false;
	}

	sockaddr_in address{};
	address.sin_family = AF_INET;
	address.sin_addr.s_addr = htonl(INADDR_ANY);
	address.sin_port = htons(port_);

	if (bind(sfd_, reinterpret_cast<const sockaddr*>(&address), sizeof(address)) < 0) {
		return false;
	}

	return true;
}

void UdpIn::produce(std::atomic<bool>& running) {
	while (running.load(std::memory_order_relaxed)) {
		Frame input{};
		ssize_t bytes = recvfrom(sfd_, &input, sizeof(Frame), 0, NULL, NULL);
		if (bytes < 0) {
			if (errno == EAGAIN || errno == EWOULDBLOCK) continue;
			break;
		}

		if (static_cast<size_t>(bytes) < offsetof(Frame, payload)) {
            continue;
        }

        if (buff_.try_push(input)) {
            queued_.fetch_add(1, std::memory_order_relaxed);
        } else {
            buff_drop_.fetch_add(1, std::memory_order_relaxed);
        }
	}
	
}
