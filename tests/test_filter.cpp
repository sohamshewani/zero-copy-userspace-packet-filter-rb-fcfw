```cpp
#include "packet_filter.h"
#include <gtest/gtest.h>

using namespace std;

TEST(PacketFilterTest, FilterPacket) {
    PacketFilter filter(1024);  // Example buffer size
    const void* packet = nullptr;  // Assume this is a valid packet pointer

    bool result = filter.filterPacket(packet);
    EXPECT_TRUE(result);  // The expected outcome for this test case
}
