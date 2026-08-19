#include <bootstrap/bootstrap.hpp>

int main()
{
    Console console = Bootstrap::makeConsole();
    console.loop();
    return 0;
}
