#include "frame.hpp"
#include <numeric>
#include <algorithm>
#include <cstddef>

uint16_t compute_frame_checksum(const Frame &frame)
{
	// Convert to iterable format.
	const auto* hdr_bytes = reinterpret_cast<const uint8_t*>(&frame);
	size_t len = std::min<size_t>(frame.payload_len, MAX_FRAME_SIZE);
	uint32_t sum = 0;
	sum = std::accumulate(hdr_bytes, hdr_bytes + offsetof(Frame, checksum), sum);
	sum = std::accumulate(frame.payload, frame.payload + len, sum);
	
	// Remove overflow
	while (sum >> 16) {
    	sum = (sum & 0xFFFF) + (sum >> 16);
	}

	return static_cast<uint16_t> (~sum);
}

bool validate_frame(const Frame &frame)
{
	// Magic Check
	if (frame.magic != F_MAGIC) {
		return false;
	}

	// Payload Size Check
	if (frame.payload_len > MAX_FRAME_SIZE) {
		return false;
	}

	// Checksum verification
	if (frame.checksum != compute_frame_checksum(frame)) {
		return false;
	}
	return true;
}
