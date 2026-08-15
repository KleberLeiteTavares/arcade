#pragma once

class Cartbridge
{
private:
    CartbridgeHeader header;

public:
    bool valid();
    CartbridgeHeader& header();
    uint32_t* rom();
};
