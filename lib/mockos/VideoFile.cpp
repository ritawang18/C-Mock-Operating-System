//
// This file contains member functions definitions for the VideoFile class (composition of image files)
//

#include "mockos/VideoFile.h"
#include "mockos/enum.h"
#include <iostream>
#include <algorithm>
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
int VideoFile::write(std::vector<char> inputFrames) {

    vector<ImageFile*> newFrames;

    auto startOfImage =  inputFrames.begin();
    auto endOfImage = inputFrames.begin();
    //these iterators denote the beginning and end of each image.

    while (startOfImage != inputFrames.end()) {
        while (*endOfImage != '\n' && endOfImage != inputFrames.end()) {
            ++endOfImage;
        }

        //reaching this point means there is a possible image
        ImageFile *  newFrame = new ImageFile("videoFrame");

        vector<char> input;

        copy(startOfImage,endOfImage,std::back_inserter(input));
        //create a new image to append to the video
        int writeOutput = newFrame->write(input);
        if (writeOutput == success) {
            newFrames.push_back(newFrame);
        }
        else {
            delete newFrame;
            cout<<"Error in Writing"<<endl;
            return writeOutput; //error code handled by image file
        }

        //prepare for next image
        if (endOfImage == inputFrames.end()) {
            break;
        }
        else {
            startOfImage = endOfImage + 1;
            endOfImage = startOfImage;
        }

    }

    frames.clear();
    frames = newFrames;


    return success;
}

int VideoFile::append(vector<char> input) {

    ImageFile *  newFrame = new ImageFile("videoFrame");

    //create a new image to append to the video
    int writeOutput = newFrame->write(input);
    if (writeOutput == success) {
        frames.push_back(newFrame);
        return success;
    }
    else {
        delete newFrame;
        return writeOutput;
    }
}

vector<char> VideoFile::read() {
    vector<char> contents;
    for (auto image : frames) {
        contents.insert(contents.end(), image->read().begin(), image->read().end());
    }
    return contents;
}

void VideoFile::accept(AbstractFileVisitor* visitor) {
    visitor->visit_VideoFile(this);
}

//clone the video file
AbstractFile * VideoFile::clone(string name) {
    name+=".mp4";
    AbstractFile *file = new VideoFile(name);
    for (auto frame: frames) {
        vector<char> input = frame->read();
        input.push_back(sqrt(frame->getSize()) + '0');
        file->append(input);
    }
     return file;
}


std::vector<ImageFile *> VideoFile::readFrames() {
    return frames;
}

VideoFile::~VideoFile() {
    for (auto frame: frames) {
        delete frame;
    }
}
