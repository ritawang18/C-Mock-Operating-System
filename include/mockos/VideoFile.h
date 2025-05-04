//
// This file contains variables and member functions declarations for the VideoFile class (composition of image files)
//
#pragma once

#include "ImageFile.h"

class VideoFile : public AbstractFile{
private:
    std::vector<ImageFile *> frames;
    std::string fileName;
    char size;
public:
    VideoFile(std::string name);
    unsigned int getSize() override;
    std::string getName() override;
    int write(std::vector<char>) override;
    int append(std::vector<char> content) override;
    std::vector<char> read() override;
    void accept(AbstractFileVisitor*) override;
    AbstractFile* clone(std::string name) override;
    //video-specific
    ~VideoFile() override;
    std::vector<ImageFile *> readFrames();
    //may need more...
};