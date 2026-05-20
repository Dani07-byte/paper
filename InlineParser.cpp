#include "include/InlineParser.hpp"
#include "include/BreakPParser.hpp"

// Corrección crítica: std::unique_ptr debe ser inicializado antes de desreferenciarlo (evita SegFault)
std::unique_ptr<Node> ItalicParser::parse() {
    auto result = std::make_unique<ItalicNode>();
    result->children = BreakPParser(code).parse();
    return result;
}

std::unique_ptr<Node> BoldParser::parse() {
    auto result = std::make_unique<BoldNode>(); // Corregido el tipo a BoldNode
    result->children = BreakPParser(code).parse();
    return result;
}

std::unique_ptr<Node> MathParser::parse() {
    auto result = std::make_unique<MathLineNode>(); // Corregido a MathNode o tu nodo matemático equivalente
    result->children.push_back(std::make_unique<PlainTextNode>(code));
    return result;
}