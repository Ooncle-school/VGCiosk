//A debug function
//creates a popup with the debug message
//TODO: add MacOS support 

#pragma once
#include <variant>
#include <string>
#include <functional>
#include <source_location>
#include <vector>
#include <chrono>
#include <execution>
#include <thread>
#include <format>

#ifndef FORLINUX
    #ifdef _WIN32
        #define ONWINDOWS
        #ifndef WIN32_LEAN_AND_MEAN
            #define WIN32_LEAN_AND_MEAN
        #endif
        #include <windows.h>
        #include <wrl/client.h>
        using ErrorCode = HRESULT;
    #else
        #include <cstdint>
        #include <iostream>
        using ErrorCode = int32_t; 
    #endif
#else
    #include <cstdint>
    #include <iostream>
    using ErrorCode = int32_t; 
#endif
static void debug(std::variant<ErrorCode, std::string> error, const std::source_location location = std::source_location::current()){
 std::string errorStr;
    if(std::holds_alternative<ErrorCode>(error)){
        errorStr = std::format("0x{:08X}", static_cast<uint32_t>(std::get<ErrorCode>(error)));
    } else errorStr = std::get<std::string>(error);
    std::string output = "File: " + std::string(location.file_name()) + "\nLine: " + std::to_string((location.line())) + "\nError: " + errorStr;
    #ifdef ONWINDOWS
        MessageBoxA(NULL, output.c_str(), "ERROR", MB_OK | MB_ICONERROR);
    #else
        std::cerr << "=== ERROR ===\n" << output << "\n=============\n";
    #endif
}