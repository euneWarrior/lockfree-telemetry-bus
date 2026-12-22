#include "frame.hpp"
#include "spsc_ring.hpp"
#include <cassert>
#include <cstdio>
#include <thread>
#include <cstring>

void TEST_RING_FUNCTIONS();
template <typename T>
void TEST_VARIED_TYPES(T item_one, T item_two, T init);
void TEST_BOUNDARIES();
void TEST_FRAMES();
void TEST_CONCURRENCY();

int main() {
	TEST_RING_FUNCTIONS();
	TEST_VARIED_TYPES("hello", "goodbye", "");
	TEST_BOUNDARIES();
	TEST_FRAMES();
	TEST_CONCURRENCY();
	return 0;
}

void TEST_RING_FUNCTIONS() {
	SpscRingBuffer<int, 4> buf;
	int testVal = 0;

	assert(!buf.try_pop(testVal));
	assert(buf.try_push(200));
	assert(buf.try_push(400));
	assert(buf.try_pop(testVal));
	assert(testVal == 200);
	assert(buf.try_pop(testVal));
	assert(testVal == 400);
	assert(!buf.try_pop(testVal));
	assert(testVal == 400);

}

template <typename T>
void TEST_VARIED_TYPES(T item_one, T item_two, T init) {
	SpscRingBuffer<T, 4> buf;
	T testVal = init;

	assert(!buf.try_pop(testVal));
	assert(buf.try_push(item_one));
	assert(buf.try_push(item_two));
	assert(buf.try_pop(testVal));
	assert(testVal == item_one);
	assert(buf.try_pop(testVal));
	assert(testVal == item_two);
	assert(!buf.try_pop(testVal));
	assert(testVal == item_two);
}

void TEST_BOUNDARIES() {
	SpscRingBuffer<int, 4> buf;
	int testVal = 0;
	assert(buf.try_push(200));
	assert(buf.try_push(400));
	assert(buf.try_push(800));
	assert(!buf.try_push(1600));
	assert(buf.try_pop(testVal));
	assert(testVal == 200);
	assert(buf.try_pop(testVal));
	assert(testVal == 400);
	assert(buf.try_pop(testVal));
	assert(testVal == 800);
	assert(!buf.try_pop(testVal));
	assert(testVal == 800);
	assert(buf.try_push(1600));
	assert(buf.try_pop(testVal));
	assert(testVal == 1600);
	assert(!buf.try_pop(testVal));
}

void TEST_FRAMES() {
	Frame f{};
	std::string data = "stuff";
	f.magic = F_MAGIC;
	f.payload_len = data.size();
	std::copy(data.begin(), data.end(), f.payload);
	f.seq_num = 0;
	f.timestamp_ns = std::chrono::system_clock::now()
		.time_since_epoch().count();
	f.checksum = compute_frame_checksum(f);
    f.magic = 0x12345678;
    assert(!validate_frame(f));
	f.magic = F_MAGIC;
    assert(validate_frame(f));
    f.payload[0] ^= 0xFF;
    assert(!validate_frame(f));
}

void TEST_CONCURRENCY() {
	SpscRingBuffer<Frame, 0x400> tester;
	constexpr uint32_t FRAMES = 500000;

	std::thread producing([&]() {
		for (size_t i = 0; i < FRAMES; i++) {
			Frame f{};
			f.magic = F_MAGIC;
			f.seq_num = i;
			f.payload_len = sizeof(i);
			std::memcpy(f.payload, &i, sizeof(i));
			f.checksum = compute_frame_checksum(f);

			while(!tester.try_push(f)) {
				std::this_thread::yield();
			}
		}
	});

	std::thread consuming([&]() {
		for (size_t total = 0; total < FRAMES; total++) {
			Frame popped{};

			while (!tester.try_pop(popped)) {
				std::this_thread::yield();
			}

			assert(validate_frame(popped));
			assert(popped.seq_num == total);
		}
	});

	producing.join();
	consuming.join();
}