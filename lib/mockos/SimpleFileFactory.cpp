//
// This file contains member functions definitions for the SimpleFileFactory class (creates files for factory pattern)
//

#include "./mockos/SimpleFileFactory.h"
#include "./mockos/SimpleFileSystem.h"
#include "mockos/ImageFile.h"
#include "mockos/TextFile.h"
#include "mockos/VideoFile.h"


AbstractFile* SimpleFileFactory::createFile(std::string name) {

    AbstractFile * file = nullptr;

    if (name.length() <= expected_name_length) {
        return file;
    }
    //create new files of different types according to the filename extension
    if (name.substr(name.length()-4, expected_name_length) == ".txt") {
        file = new TextFile(name);
    }
    else if (name.substr(name.length()-4, expected_name_length) == ".img") {
        file = new ImageFile(name);
    }
    else if (name.substr(name.length()-4, expected_name_length) == ".mp4") {
        file = new VideoFile(name);
    }

    return file;
}

