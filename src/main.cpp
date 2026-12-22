#include "frame.hpp"
#include "InProcessor.hpp"
#include "spsc_ring.hpp"
#include "UDP_In.hpp"

#include <csignal>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <iostream>
#include <thread>

void print_data(UdpIn& ingest, InProcessor& proc);

std::atomic<bool> running{true};

void signal_handler(int sig) {
	(void)sig;
	running.store(false, std::memory_order_relaxed);
}

int main(int argc, char* argv[]) {
	uint16_t port = (argc > 1) ? 
		static_cast<uint16_t>(std::atoi(argv[1])) : 9000;
	struct sigaction s{};
	s.sa_handler = signal_handler;
	sigemptyset(&s.sa_mask);
	s.sa_flags = 0;
	sigaction(SIGINT, &s, NULL);
	sigaction(SIGTERM, &s, NULL);


	SpscRingBuffer<Frame, 1024> buff;
	UdpIn ingest(buff, port);
	InProcessor proc(buff);

	if (!ingest.connect()) {
		std::fprintf(stderr, "Failed to bind UDP socket to port #%u", port);
		return EXIT_FAILURE;
	}

	std::cout << "Awaiting binary frames on UDP 127.0.0.1:" << port << std::endl;
	
	std::thread producer(&UdpIn::produce, &ingest, std::ref(running));
	std::thread consumer(&InProcessor::consume, &proc, std::ref(running));

	producer.join();
	consumer.join();

	print_data(ingest, proc);

	return 0;
}

void print_data(UdpIn& ingest, InProcessor& proc) {
	std::printf("Telemetry Communication Statistics Summmary\n");
	std::printf("Queued Count: %lu\n", ingest.queued_count());
	std::printf("Buffer Dropped Count: %lu\n", ingest.buff_drop_count());
	std::printf("Valid Processed Count: %lu\n", proc.processed_count());
	std::printf("Corrupted Count: %lu\n", proc.corrupted_count());
	std::printf("Network Drop Count: %lu\n", proc.drop_count());
	std::printf("Average Latency: %.2fus\n", proc.avg_latency_us());
}