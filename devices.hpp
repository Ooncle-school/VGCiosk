#pragma once
#include <string>

enum deviceType{
    DEVICE_COMPUTER,
    DEVICE_SWITCH,
    DEVICE_OTHER,
};

struct device{
    std::string name;
    deviceType type;
    //expect this struct to grow

};