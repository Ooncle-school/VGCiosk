#pragma once
#include <string>

//this should be DeviceType
//TODO: rename deviceType to DeviceType
//also slight optimization: make 0 DEVICE_NULL 
//and itl save one cpu cycle when adding a name
enum deviceType{
    DEVICE_COMPUTER,
    DEVICE_SWITCH,
    DEVICE_OTHER,
};

struct device{
    std::string name;
    deviceType type;
    //expect this struct to grow when we add notifying the devices 
    //although it probably wont 
    //this file is lowk useless but i needed a hpp for the theme file
    //my code is spaghetti 
};