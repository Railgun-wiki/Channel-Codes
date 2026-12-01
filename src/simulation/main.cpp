#include <cstdio>
#include <cstdlib>
#include <cstring>

int main(int argc, char **argv)
{
    if (argc == 2 && std::strcmp(argv[1], "--help") == 0) {
        std::puts("Channel Codes: convolutional-code and Viterbi BER simulator.");
        std::puts("The simulation entry point is a placeholder.");
        return EXIT_SUCCESS;
    }

    std::fputs("BER simulation is not implemented. Use --help for details.\n", stderr);
    return EXIT_FAILURE;
}
