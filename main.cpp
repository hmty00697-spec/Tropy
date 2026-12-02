#include <stdio.h>
#include <unistd.h>

// MAHDI TROPHY - Stage 0
// This is only a startup/build test. It does not unlock system trophies.

int main(void)
{
    setvbuf(stdout, NULL, _IONBF, 0);

    printf("MAHDI TROPHY\n");
    printf("Developer: Mahdi.0p\n");
    printf("PS4 homebrew starter - Stage 0\n");
    printf("System trophy support: NOT IMPLEMENTED\n");

    // Keep the process alive for a basic launch test.
    for (;;)
    {
        sleep(1);
    }

    return 0;
}
