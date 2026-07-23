#include <gtest/gtest.h>

#include "wifi_config.h"

// 测试 WifiConfig 默认使用 JSON 消息格式。
TEST(WifiConfigTest, UsesJsonFormatByDefault) {
    const WifiConfig config;

    EXPECT_EQ(config.message_format(), WifiMessageFormat::Json);
}

// 测试 WifiConfig 可以通过公开接口切换为二进制消息格式。
TEST(WifiConfigTest, SetsBinaryFormatThroughPublicInterface) {
    WifiConfig config;
    config.set_message_format(WifiMessageFormat::Binary);

    EXPECT_EQ(config.message_format(), WifiMessageFormat::Binary);
}
