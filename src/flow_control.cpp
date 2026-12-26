```cpp
#include "packet_filter.h"
#include <cstring>

using namespace std;

void FlowControl::addPacket(const void* packet) {
    if (count >= windowSize) {
        // Handle overflow, e.g., by dropping packets.
        throw runtime_error("Flow control buffer overflow");
    }
    memcpy(data + head * bufferSize, packet, bufferSize);
    head = (head + 1) % windowSize;
    count++;
}
