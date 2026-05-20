/*
19 de mayo de 2026, 20:32, programa paper etapa 2, desarrollo de un parser inline funcional e implementación de AST.
*/

//------------------------------------------------------------------------------------------------------
#include "include/BlockParser.hpp"
#include <cstddef>
#include <fstream>

int main() {
    std::ifstream code ("example.txt");

    auto document = BreakHeadParser(code).parse();

    for (size_t n=0; n<document.size() ; n++) {
        document[n]->printHTML();
    }
    return 0;
}