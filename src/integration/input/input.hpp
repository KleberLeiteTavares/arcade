#pragma once

#include <cstdint>

enum class InputType : uint8_t
{
    PRESSED  = 1,
    RELEASED = 0
};

struct InputEvent
{
    uint32_t keyId;
    InputType type;
};
