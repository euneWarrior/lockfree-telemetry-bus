#include "frame.hpp"

uint16_t compute_frame_checksum(const Frame &frame)
{

	return 0;
}

bool validate_frame(const Frame &frame)
{
	// Magic Check
	if (frame.magic != F_MAGIC) {
		return false;
	}

	// Payload Size Check
	if (frame.payload_len > MAX_SIZE) {
		return false;
	}

	// Checksum verification
	if (frame.checksum != compute_frame_checksum(frame)) {
		return false;
	}
	return true;
}
