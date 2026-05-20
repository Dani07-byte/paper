#include <cstddef>
#include <iostream>
#include <memory>
#include <vector>
#include <string>

#ifndef NODE_HPP
#define NODE_HPP

struct Node {

    virtual ~Node() = default;
    
    virtual void printHTML() = 0;
};


// > Compuest Nodes

struct CompuestNode: Node {

    std::vector<std::unique_ptr<Node>> children;

    virtual void printHTML() override {
        for (size_t n=0; n<children.size(); n++) {
            children[n]->printHTML();
        }
    }
};

// > Compuest Node -> Heder Nodes
struct HeaderNode: CompuestNode {
    size_t level = 1;

    virtual void printHTML() override {
        std::cout<<"<h"<<level<<">\n";
        for (size_t n=0; n<children.size(); n++) {
            children[n]->printHTML();
        }
        std::cout<<"</h"<<level<<">\n";
    }
};

// > Compuest Node -> Multiline Nodes
struct MultilineNode: CompuestNode {
    virtual void printHTML() override {
        for (size_t n=0; n<children.size(); n++) {
            children[n]->printHTML();
        }
    }
};

// > Compuest Node -> Multiline Nodes --> Math Block Node
struct MathBlockNode: MultilineNode {};

// > Compuest Node -> Multiline Nodes --> Math Line Node
struct MathLineNode: MultilineNode {
    virtual void printHTML() override {
        std::cout<<"$\n";
        for (size_t n=0; n<children.size(); n++) {
            children[n]->printHTML();
        }
        std::cout<<"$\n";
    }
};

// > Compuest Node -> Multiline Nodes --> Bold Node
struct BoldNode: MultilineNode {
    virtual void printHTML() override {
        std::cout<<"<b>\n";
        for (size_t n=0; n<children.size(); n++) {
            children[n]->printHTML();
        }
        std::cout<<"</b>\n";
    }
};

// > Compuest Node -> Multiline Nodes --> Italic Node
struct ItalicNode: MultilineNode {
    virtual void printHTML() override {
        std::cout<<"<i>\n";
        for (size_t n=0; n<children.size(); n++) {
            children[n]->printHTML();
        }
        std::cout<<"</i>\n";
    }
};


// > Simple Nodes
struct SimpleNode: Node {
};

struct PlainTextNode: SimpleNode {

    std::string content;

    PlainTextNode(std::string content) {
        this->content = content;
    }

    virtual void printHTML() override {
        std::cout<<content<<"\n";
    }
};

struct LineNode: SimpleNode {};

#endif