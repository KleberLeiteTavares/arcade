#include "console/bootstrap/bootstrap.hpp"

int main()
{
    Bootstrap bootstrap(
        {
            .resolutionWidth = 320,
            .resolutionHeight = 240,
            .frameHz = 60,
            .screenWidth = 640,
            .screenHeight = 480
        },
        {
            .hz = 10'000'000
        },
        {
            .firmwareFilename = "firmware.bin",
            .romFilename = "rom.bin"
        }
    );
    Console console = bootstrap.setup();

    console.loop();

    bootstrap.kill();
    return 0;
}
