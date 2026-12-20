#include "frame.hpp"
#include "spsc_ring.hpp"
#include <cassert>
#include <cstdio>
#include <thread>

void TEST_RING_FUNCTIONS();
template <typename T>
void TEST_VARIED_TYPES(T item_one, T item_two, T init);
void TEST_BOUNDARIES();
void TEST_FRAMES();
void TEST_CONCURRENCY();

int main() {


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
	f.timestamp_ns = std::time(NULL);
	f.checksum = compute_frame_checksum(f);
    f.magic = 0x12345678;
    assert(!validate_frame(f));
	f.magic = F_MAGIC;
    assert(validate_frame(f));
    f.payload[0] ^= 0xFF;
    assert(!validate_frame(f));
}

void TEST_CONCURRENCY() {
	
}