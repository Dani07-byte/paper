#pragma once

#include <memory>
#include <string>
#include "Node.hpp"

// Forward declaration para romper la dependencia circular
class BreakPParser; 

class InlineParser {
protected:
    std::string code;

public:
    InlineParser(std::string code) : code(std::move(code)) {}
    virtual ~InlineParser() = default;
    virtual std::unique_ptr<Node> parse() = 0;
};

// Nota: Cambiado a 'public' inheritance para que cumpla el principio de sustitución
class ItalicParser : public InlineParser {
public:
    using InlineParser::InlineParser;
    std::unique_ptr<Node> parse() override;
};

class BoldParser : public InlineParser {
public:
    using InlineParser::InlineParser;
    std::unique_ptr<Node> parse() override;
};

class MathParser : public InlineParser {
public:
    using InlineParser::InlineParser;
    std::unique_ptr<Node> parse() override;
};