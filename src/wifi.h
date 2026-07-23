#pragma once

struct WifiMsg {
    int x;
    int y;
    int action;
};

class Wifi {
public:
    virtual ~Wifi() = default;

    virtual void send_json(const char* json) = 0;
    virtual void send_msg(const WifiMsg* msg) = 0;
};
