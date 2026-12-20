#ifndef SPSC_RING_HPP
#define SPSC_RING_HPP

#include <array>
#include <atomic>
#include <cstddef>


// Class used for implementing SPSC circular buffer.
// 
template <typename T, size_t Capacity>
class SpscRingBuffer {
	// Verify conditions
	static_assert(Capacity >= 2, "Capacity must be min 2");
	static_assert(((Capacity) & (Capacity - 1)) == 0, "Capacity must be 2^x");

	public:
		SpscRingBuffer() = default;
		SpscRingBuffer(const SpscRingBuffer&) = delete;
		SpscRingBuffer& operator=(const SpscRingBuffer&) = delete;

		// Method for attempt to insert an item into the buffer
		bool try_push(const T& item) {
			size_t current_tail = tail_.load(std::memory_order_relaxed);
			size_t next_t = (current_tail + 1) & MASK;
			
			if (next_t == head_.load(std::memory_order_acquire)) {
				return false;
			}

			buffer_[current_tail] = item;
			tail_.store(next_t, std::memory_order_release);

			return true;
		}

		// Method for attempting to pop an item from the buffer
		bool try_pop(T& popped) {
			size_t cur_head = head_.load(std::memory_order_relaxed);
			if (cur_head == tail_.load(std::memory_order_acquire)) {
				return false;
			}

			popped = buffer_[cur_head];
			head_.store((cur_head + 1) & MASK , std::memory_order_release);

			return true;
		}

	private:
		static constexpr size_t MASK = Capacity - 1;

		// Optimize by keeping storage on seperate CPU cache lines, 64-byte.
		alignas(64) std::atomic<size_t> head_{0};
		alignas(64) std::atomic<size_t> tail_{0};

		std::array<T, Capacity> buffer_{};

};

#endif