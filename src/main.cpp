// main.cpp
#include <iostream>

#include "Cli.h"
#include "Library.h"

int main() {
    try {
        Library library;
        Cli::run(library);
    } catch (const Exception& e) {
        std::cerr << "Fatal error (" << e.code << "): " << e.text << '\n';
        return e.code;
    } catch (...) {
        std::cerr << "Fatal error: unknown exception\n";
        return 1;
    }

    return 0;
}
