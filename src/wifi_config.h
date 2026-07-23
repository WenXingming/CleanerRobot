#pragma once

enum class WifiMessageFormat {
    Json,
    Binary,
};

struct WifiConfig {
    void set_message_format(WifiMessageFormat format) noexcept {
        message_format_ = format;
    }

    WifiMessageFormat message_format() const noexcept {
        return message_format_;
    }

private:
    WifiMessageFormat message_format_{ WifiMessageFormat::Json };
};
