#pragma once

#include <cstdint>

#pragma pack(push, 1)
struct CartbridgeHeader
{
    char magic[4] = { "M", "L", "G", "M" };
    uint16_t version;
    uint16_t flags;

    uint32_t rom_adress;
    uint32_t rom_size;

    uint32_t save_size;

    char title[32];

    uint32_t checksum;

    uint8_t reserved[8];
};
#pragma pop()

static_assert(sizeof(CartbridgeHeader) == 64)
