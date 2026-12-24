#include "InProcessor.hpp"
#include <chrono>
#include <thread>

static inline uint64_t now_ns() {
    using namespace std::chrono;
    return duration_cast<nanoseconds>(system_clock::now().time_since_epoch()).count();
}

void InProcessor::consume(std::atomic<bool>& running) {
	Frame f{};
	while(1) {

		if (!buff_.try_pop(f)) {
			if (!running.load(std::memory_order_relaxed)) {
				break;
			}
			std::this_thread::yield();
			continue;
		}

		if (!validate_frame(f)) {
			corrupted_.fetch_add(1, std::memory_order_relaxed);
			sink_.publish_alert("CORRUPTED_FRAME");
			continue;
		}

		if (!has_seen_first_) {
			has_seen_first_ = true;
			expected_seq_ = f.seq_num + 1;
		} else if (f.seq_num > expected_seq_) {
			drop_.fetch_add((f.seq_num - expected_seq_), std::memory_order_relaxed);
			sink_.publish_alert("SEQUENCE_DROP: expected "
				+ std::to_string(expected_seq_)
				+ " got " + std::to_string(f.seq_num));
			expected_seq_ = f.seq_num + 1;
		} else if (f.seq_num == expected_seq_) {
			expected_seq_++;
		}
		uint64_t now = now_ns();
		if (f.timestamp_ns <= now) {
			total_latency_ns_.fetch_add(now - f.timestamp_ns, std::memory_order_relaxed);
		}
		processed_.fetch_add(1, std::memory_order_relaxed);
		sink_.publish_frame(f);
	}
}

double InProcessor::avg_latency_us() const {
	uint64_t count = processed_.load(std::memory_order_relaxed);
    if (count == 0) {
        return 0.0;
    }
    double total_us = static_cast<double>(total_latency_ns_.load(std::memory_order_relaxed)) / 1000.0;
    return total_us / static_cast<double>(count);
}
