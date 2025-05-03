#include "mockos/VideoFile.h"
#include "mockos/enum.h"
#include <iostream>
#include <ostream>
#include <string>
#include <vector>
using namespace std;

VideoFile::VideoFile(string name): fileName(name),size('0') {
}

unsigned int VideoFile::getSize() {
    return frames.size();
}

string VideoFile:: getName() {
    return fileName;
}
int VideoFile::write(std::vector<char> input) {
    return operation_not_supported;
}

int VideoFile::append(vector<char> content) {

}

vector<char> VideoFile::read() {

}

void VideoFile::accept(AbstractFileVisitor* visitor) {
    visitor->visit_VideoFile(this);
}

AbstractFile * VideoFile::clone(string name) {
    name+=".mp4";
    AbstractFile *file = new VideoFile(name);
    file->write(this->read()); //this might break because we haven't set the size thing. Wait I think write in Imagefile handles size but textfile needs the copy and the original to have the same size
    return file;
}


std::vector<ImageFile *> VideoFile::readFrames() {
    return frames;
}