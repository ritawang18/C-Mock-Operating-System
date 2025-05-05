//
// This file contains member functions definitions for the TextFile class
//

#include "mockos/TextFile.h"

#include <iostream>
#include <ostream>
#include <string>
using namespace std;
TextFile::TextFile(string name): fileName(name) {
}

unsigned int TextFile::getSize() {
    return content.size();
}

string TextFile::getName() {
    return fileName;
}

int TextFile::write(vector<char> copy) {
    content = copy;
    return 0;
}

int TextFile::append(std::vector<char> add) {
    for (auto & element : add) {
        content.push_back(element);
    }
    return 0;
}

vector<char> TextFile::read() {
    return content;
}

//accept a visitor for the file
void TextFile::accept(AbstractFileVisitor* visitor) {
    visitor->visit_TextFile(this);
}


AbstractFile * TextFile::clone(std::string name) {
    name+=".txt";
    //dynamically create a new file and copy the file content
    AbstractFile *file = new TextFile(name);
    file->write(this->read());
    return file;
}
