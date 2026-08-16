#pragma once

#include <cstdint>

enum class BusStatus : uint8_t
{
    OK,
    ACCESS_FAULT,
    MISSALIGNED
};

template<typename T>
struct BusResult
{
    BusStatus status;
    T value;
};
