// Copyright (c) 2026 MrChest
// Licensed under the MIT License
#include <cstdio>
#include <iostream>
#include <iterator>
#include <string>
#ifdef _WIN32
#include <fcntl.h>
#include <io.h>
#endif

int main(int argc, char **argv)
{
#ifdef _WIN32
    _setmode(_fileno(stdin), _O_BINARY);
    _setmode(_fileno(stdout), _O_BINARY);
    _setmode(_fileno(stderr), _O_BINARY);
#endif
    if (argc < 2)
        return 2;
    std::string mode = argv[1];
    if (mode == "args")
    {
        for (int i = 2; i < argc; ++i)
            std::cout << argv[i] << '\n';
    }
    else if (mode == "fail")
    {
        std::cout << "discard";
        std::cerr << "diagnostic";
        return 7;
    }
    else if (mode == "lines")
        std::cout << "a\r\n\r\nb";
    else if (mode == "close")
        return 0;
    else if (mode == "echo" || mode == "large")
    {
        if (mode == "large")
        {
            std::cout << std::string(200000, 'o') << std::flush;
            std::cerr << std::string(200000, 'e');
        }
        std::string input{std::istreambuf_iterator<char>(std::cin), {}};
        std::cout << input;
    }
    else
        return 3;
}
