#pragma once

#include <cstddef>
#include <memory>
#include <string>
#include <vector>

#include "Node.hpp"
#include "InlineParser.hpp"

#define ITALIC '_'
#define BOLD '*'
#define DASHED '~'
#define LMATH '$'
#define ANULATOR '\\'

class BreakPParser {
private:
    std::string code;

    enum State {
        PlainText,
        LineMath,
        BoldText,
        ItalicText,
    } state = PlainText;

    State type(char ch) const {
        switch (ch) {
            case ITALIC: return ItalicText;
            case BOLD:   return BoldText;
            case LMATH:  return LineMath;
            default:     return PlainText;
        }
    }

public:
    explicit BreakPParser(std::string code) : code(std::move(code)) {}

    std::vector<std::unique_ptr<Node>> parse() {
        std::vector<std::unique_ptr<Node>> result;
        std::string buffer;

        for (size_t pos = 0; pos < code.size(); pos++) {
            switch (type(code[pos])) {
                case ItalicText:
                    if (state == ItalicText) {
                        ItalicParser parseIt(buffer);
                        result.push_back(parseIt.parse());
                        buffer = "";
                        state = PlainText; // Resetear estado al cerrar el tag
                        continue;
                    } else if (((pos > 0 && code[pos-1] != ANULATOR) || pos == 0) && state == PlainText) {
                        state = ItalicText;
                        if (!buffer.empty()) {
                            result.push_back(std::make_unique<PlainTextNode>(buffer));
                            buffer = "";
                        }
                        continue;
                    }
                    break;

                case BoldText:
                    if (state == BoldText) {
                        BoldParser parseBold(buffer);
                        result.push_back(parseBold.parse());
                        buffer = "";
                        state = PlainText; // Resetear estado al cerrar el tag
                        continue;
                    } else if (((pos > 0 && code[pos-1] != ANULATOR) || pos == 0) && state == PlainText) {
                        state = BoldText;
                        if (!buffer.empty()) {
                            result.push_back(std::make_unique<PlainTextNode>(buffer));
                            buffer = "";
                        }
                        continue;
                    }
                    break;

                case LineMath:
                    if (state == LineMath) {
                        MathParser parseMath(buffer);
                        result.push_back(parseMath.parse());
                        buffer = "";
                        state = PlainText; // Resetear estado al cerrar el tag
                        continue;
                    } else if (((pos > 0 && code[pos-1] != ANULATOR) || pos == 0) && state == PlainText) {
                        state = LineMath; // ¡BUG FIX!: Antes tenías ItalicText aquí
                        if (!buffer.empty()) {
                            result.push_back(std::make_unique<PlainTextNode>(buffer));
                            buffer = "";
                        }
                        continue;
                    }
                    break;

                case PlainText:
                    buffer += code[pos];
                    continue;
            }
            buffer += code[pos];
        }

        if (!buffer.empty()) {
            result.push_back(std::make_unique<PlainTextNode>(buffer));
        }

        return result;
    }
};