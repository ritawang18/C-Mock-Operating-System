#include <string>
#include <vector>

#include "AbstractFile.h"

class TextFile: public AbstractFile {
private:
    std::vector<char> content;
    std::string fileName;
public:
    TextFile(std::string fileName);
    unsigned int getSize();
    std::string getName();
    int write(std::vector<char>);
    int append(std::vector<char>);
    void read();

};

