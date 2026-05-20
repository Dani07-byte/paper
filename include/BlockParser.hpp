#include <cstddef>
#include <istream>
#include <memory>
#include <string>
#include <vector>

#include "Node.hpp"
#include "BreakPParser.hpp"

class BreakBlockParser {

    private:
    std::string& code;
    std::string line;

    public:

    BreakBlockParser(std::string& code): code(code) {}

    std::unique_ptr<CompuestNode> parse() {

        auto result = std::make_unique<CompuestNode>();
        //¡¡Prototipo Momentaneo!!

        result->children = BreakPParser(code).parse();
        return result;
    }
};


class HeaderParser {

    private:
    std::string& code;

    std::string line;
    size_t level;

    public:
    
    HeaderParser(std::string& code, size_t level): code(code), level(level) {}

    std::unique_ptr<CompuestNode> parse() {

        auto result = std::make_unique<HeaderNode>();
        //¡¡Prototipo Momentaneo!!

        result->children = BreakPParser(code).parse();
        result->level = level;
        return result;
    }

};


class BreakHeadParser {

    private:
    std::istream& code;

    std::string line;

    public:

    BreakHeadParser(std::istream& code): code(code) {}

    std::vector<std::unique_ptr<CompuestNode>> parse() {

        std::vector<std::unique_ptr<CompuestNode>> result;
        std::string buffer;
        while (std::getline(this->code, this->line)) {
            size_t n = 0;

            while (n<line.size() && line[n]==' ') n++;

            if (line[n]=='#') {
                size_t level = 0;
                while (line[n]=='#') {
                    level++;
                    n++;
                }
                if (line[n]==' ') {
                    if (!buffer.empty()) {
                        BreakBlockParser paserBuffer (buffer);
                        result.push_back(paserBuffer.parse());
                        buffer = "";
                    }
                    HeaderParser parserHead(line.erase(0,n+1), level);
                    result.push_back(parserHead.parse());
                    continue;
                }

            }
            buffer += line;
        }
        auto paserBuffer = std::make_unique<BreakBlockParser>(buffer);
        result.push_back(paserBuffer->parse());
        return result;
    }
};