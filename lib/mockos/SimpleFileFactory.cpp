
#include "./mockos/SimpleFileFactory.h"
#include "./mockos/SimpleFileSystem.h"
#include "mockos/ImageFile.h"
#include "mockos/TextFile.h"



AbstractFile* SimpleFileFactory::createFile(std::string name) {

    AbstractFile * file = nullptr;

    if (name.length() <= expected_name_length) { //probably need to enum this file...
        return file;
    }

    if (name.substr(name.length()-4, expected_name_length) == ".txt") {
        file = new TextFile(name);
    }
    else if (name.substr(name.length()-4, expected_name_length) == ".img") {
        file = new ImageFile(name);
    }
    return file;
}

