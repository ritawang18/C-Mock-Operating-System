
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

string TextFile:: getName() {
    return fileName;
}

int TextFile:: write(vector<char> copy) {
    content = copy;
    return 0;
}

int TextFile:: append(std::vector<char> add) {
    for (auto & element : add) {
        content.push_back(element);
    }
    return 0;
}
void TextFile:: read() {
    for (auto & element :content) {
        cout<<element;
    }
    cout<<endl;
}

