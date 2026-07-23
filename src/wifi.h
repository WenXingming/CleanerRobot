#pragma once

class Wifi {
public:
    virtual ~Wifi() = default;

    virtual void send_json(const char* json) = 0;
};
