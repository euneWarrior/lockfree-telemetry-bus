#ifndef FRAME_HPP
#define FRAME_HPP

#include <cstddef>
#include <iostream>

constexpr uint32_t F_MAGIC = 0x9F821092;
constexpr size_t MAX_FRAME_SIZE = 256;

// Struct used to represent layout of received data.
// magic: magic number
// seq_num: # in sequence
// timestamp_ns: received time
// len: size of payload
// checksum: checksum, verify with comparison
// payload: received payload
struct __attribute__((packed)) Frame {
	uint32_t magic;
    uint32_t seq_num;
    uint64_t timestamp_ns;
    uint16_t payload_len;
    uint16_t checksum;
    uint8_t  payload[MAX_FRAME_SIZE];
};

// Helper function to compute checksum based on frame attributes.
uint16_t compute_frame_checksum(const Frame& frame);

// Helper function used to verify magic number, payload size, and checksum.
bool validate_frame(const Frame& frame);

#endif