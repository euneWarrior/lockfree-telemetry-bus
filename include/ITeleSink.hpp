#ifndef I_TELE_SINK_HPP
#define I_TELE_SINK_HPP

#include "frame.hpp"

class ITeleSink {
	public:
	
	virtual ~ITeleSink() = default;
	virtual bool publish_frame(const Frame& f) = 0;
	virtual bool publish_alert(const std::string& alert_msg) = 0;	
};

#endif