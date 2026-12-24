#ifndef IN_PROCESSOR_HPP
#define IN_PROCESSOR_HPP

#include "frame.hpp"
#include "ITeleSink.hpp"
#include "spsc_ring.hpp"
#include <atomic>
#include <cstdint>

class InProcessor {
public:
	explicit InProcessor(SpscRingBuffer<Frame, 1024>& buff, ITeleSink& sink) 
		: buff_(buff), sink_(sink) {};

    void consume(std::atomic<bool>& running);

    uint64_t processed_count() const { return processed_.load(std::memory_order_relaxed); }
    uint64_t corrupted_count() const   { return corrupted_.load(std::memory_order_relaxed); }
    uint64_t drop_count() const  { return drop_.load(std::memory_order_relaxed); }
    double avg_latency_us() const;

private:
    SpscRingBuffer<Frame, 1024>& buff_;
	ITeleSink& sink_;


    bool has_seen_first_{false};
    uint32_t expected_seq_{0};

    std::atomic<uint64_t> processed_{0};
    std::atomic<uint64_t> corrupted_{0};
    std::atomic<uint64_t> drop_{0};
    std::atomic<uint64_t> total_latency_ns_{0};
};

#endif