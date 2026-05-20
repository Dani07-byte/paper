#include <sstream>
#include <iostream>
#include <string>

int main() {
    std::string text = "hola";

    std::stringstream sstream(text);

    std::cout<<text.find("y")<<std::endl;
    return 0;
}