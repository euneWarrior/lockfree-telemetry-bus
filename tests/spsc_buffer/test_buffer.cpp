#include "frame.hpp"
#include "spsc_ring.hpp"
#include <cassert>
#include <cstdio>
#include <thread>


int main() {


	return 0;
}

void TEST_RING_FUNCTIONS() {
	SpscRingBuffer<int, 4> buf = SpscRingBuffer<int, 4>();
	int testVal = 0;

	assert(!buf.try_pop(testVal));
	assert(buf.try_push(200));
	assert(buf.try_push(400));
	assert(buf.try_pop(testVal));
	assert(testVal == 200);

}

void TEST_VARIED_TYPES() {

}

void TEST_BOUNDARIES() {

}

void TEST_CONSTRUCTOR() {

}

void TEST_CONCURRENCY() {

}