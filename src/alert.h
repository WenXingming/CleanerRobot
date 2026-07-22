#pragma once

class Alert {
public:
    virtual ~Alert() = default;

    virtual void alert(int type, int x, int y) = 0;
};
