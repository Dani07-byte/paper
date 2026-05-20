# 14th May 2026 — Proto00

This is the first prototype of my own template language.  
The project started with the goal of creating a very simple and accessible language capable of writing HTML and LaTeX documents using a Markdown-like syntax.

In this first prototype, I implemented a simple line-by-line document parser using the C++ `string` class and file streams. The parser divides the document into different block types such as headings, paragraphs, and equations.

I came to the conclusion that the correct architecture for the language is to divide the code into three fundamental block types:

1. The first and default block type is `paragraph`.  
   This block represents all text that is not inside special delimiters such as `#` or `$$`.

   In this mode, the text is stored inside a `Block` structure and classified as:

   ```cpp
   Block.style = paragraph;

2. The second block type is the one-line blocks, implemented here like `heading`, this is only a code line started for `#`, same the last case, the contend of this blocks is saved in a struc and is setteng like `Block.style = heading`.

3. The third block type is the multiline block, implemented here as `equation`.

   This block starts and ends with the delimiter `$$`.

   Unlike headings, equations may contain multiple lines of content.  
   The parser keeps reading lines until the closing delimiter is found.

   This design is especially important because, in future versions of the language, equation blocks may evolve into more advanced computational blocks capable of supporting:

   - MathJax rendering
   - symbolic expressions
   - graphics
   - programmable logic
   - scientific visualizations

---

## Internal Representation

At this stage, the entire document is represented internally using a simple vector of `Block` structures:

```cpp
std::vector<Block> document;
```
# Code
```cpp
#include <fstream>
#include <iostream>
#include <string>
#include <vector>

//BLOCK ELEMENTS
//Styles for blocks elements
enum class BlockStyle {
    heading,
    paragraph,
    equation
};
struct Block {
    BlockStyle style = BlockStyle::paragraph;
    std::string content = "";
    int level = 0;
    bool end = false;

    void set(const BlockStyle style, const std::string& content, const int level) {
        this->style = style;
        this->content = content;
        this->level = level;
    }

    void reset() {
        style = BlockStyle::paragraph;
        content = "";
        level = 0;
    }
};

int main() {
    std::string line;
    std::ifstream code ("example.txt");

    Block thisBlock;
    std::vector<Block> document;
    bool endingBlock = true; //fundamental variable, this say if this line is the last on the actual block (true) or not (false).

    while (std::getline(code, line)) {

        std::string::size_type n=0;
        while (n < line.size() && line[n] == ' ') {
            n++;
        }
        if (n>= line.size()) continue;

        //Set the BlockStyle and BlockLabel
        switch (line[n]) {
            case '$' :
            if (line[n+1] == '$') {
                //saving the last paragraph and reseting the block
                if (endingBlock) {
                    document.push_back(thisBlock);
                    thisBlock.reset();

                    thisBlock.style = BlockStyle::equation;
                    break;
                } else {
                    document.push_back(thisBlock);
                    thisBlock.reset();

                    endingBlock = true;
                }
            }

            break;

            case '#':
            //saving the last block "incocluse" and reseting the actualblock
            if (endingBlock) {
                if (thisBlock.content != ""){
                    document.push_back(thisBlock);
                    thisBlock.reset();
                }
                
                thisBlock.style = BlockStyle::heading;

                while (n < line.size() && line[n] == '#') {
                    thisBlock.level++;
                    n++;
                }

                //particular case where there isn't a space nex to command "#".
                if (line[n] != ' ') {
                    thisBlock.style = BlockStyle::paragraph;
                    thisBlock.level = 0;
                }

                thisBlock.content += line.erase(0,n+1);
                document.push_back(thisBlock);
                thisBlock.reset();
            }
            break;
            
            default:
            thisBlock.content += line + "\n";
            break;
        }
    }
    if (!thisBlock.content.empty()) {
        document.push_back(thisBlock);
    }

    std::cout<<"--------------------------------------------------------------------"<<std::endl;
    for (int k=0; k<document.size(); k++) {
        std::cout<<k+1<<". "<<document[k].content<<std::endl;
        std::cout<<"--------------------------------------------------------------------"<<std::endl;                    
    }
    return 0;
}
```s