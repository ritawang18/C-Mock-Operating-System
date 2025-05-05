//
// This file contains member functions definitions for the ImageFile class
//

#include "mockos/ImageFile.h"
#include <iostream>
#include <ostream>
#include <string>
#include <vector>
#include "mockos/enum.h"
using namespace std;

ImageFile::ImageFile(string name): fileName(name),size('0') {
}

unsigned int ImageFile::getSize() {
    return content.size();
}

string ImageFile:: getName() {
    return fileName;
}
//write to the imagefile
int ImageFile::write(std::vector<char> input) {
    int vectorSize = input[input.size()-1] - '0';
    //when the size user entered does not correspond with the actual file size
    if (input.size() != vectorSize*vectorSize + 1) {
        input.clear();
        content.clear();
        size = '0';
        return invalid_size;
    }

    for (int i = 0; i < input.size() - 1; i++) {
        //when characters other than " " and "X" are entered
        if (input[i] != ' ' && input[i] != 'X') {
            input.clear();
            content.clear();
            size = '0';
            return invalid_character;
        }
        content.push_back(input[i]);
    }

    //set size
    size = input[input.size()-1];
    return success;
}

//doesn't support appending to an imagefile
int ImageFile::append(vector<char> content) {
    return operation_not_supported;
}

//printout the unformatted image file content
vector<char> ImageFile::read() {
    return content;
}

void ImageFile::accept(AbstractFileVisitor* visitor) {
    visitor->visit_ImageFile(this);
}

//clone the image file
AbstractFile * ImageFile::clone(string name) {
    name+=".img";
    //create a new img file with the input name
    AbstractFile *file = new ImageFile(name);
    vector<char> input = this->read();
    input.push_back(size);
    //copy the content to the new file
    file->write(input);
    return file;
}
