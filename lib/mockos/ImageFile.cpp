#include "mockos/ImageFile.h"
#include <iostream>
#include <ostream>
#include <string>
#include <vector>
using namespace std;

ImageFile::ImageFile(string name): fileName(name),size('0') {
}

unsigned int ImageFile::getSize() {
    return content.size();
}

string ImageFile:: getName() {
    return fileName;
}
int ImageFile::write(std::vector<char> input) {
    int vectorSize = input[input.size()-1] - '0';
    if (input.size() != vectorSize*vectorSize + 1) {
        input.clear();
        content.clear();
        size = '0';
        return 2;
    }

    for (int i = 0; i < input.size() - 1; i++) {
        if (input[i] != ' ' && input[i] != 'X') {
            input.clear();
            content.clear();
            size = '0';
            return -1;
        }
        content.push_back(input[i]);
    }

    size = input[input.size()-1];
    return 0;
}

int ImageFile::append(vector<char> content) {
    return 1;
}
vector<char> ImageFile::read() {
    return content;
}

void ImageFile::accept(AbstractFileVisitor* visitor) {
    visitor->visit_ImageFile(this);
}

AbstractFile * ImageFile::clone(string name) {
    name+=".img";
    AbstractFile *file = new ImageFile(name);
    file->write(this->read()); //this might break because we haven't set the size thing. Wait I think write in Imagefile handles size but textfile needs the copy and the original to have the same size
    return file;
}
