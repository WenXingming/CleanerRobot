#pragma once

class Clean {
public:
    virtual ~Clean() = default;

    virtual void clean(int x, int y) = 0;
};
