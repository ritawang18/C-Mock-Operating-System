
#include "./mockos/SimpleFileFactory.h"
#include "./mockos/SimpleFileSystem.h"
#include "mockos/ImageFile.h"
#include "mockos/TextFile.h"


AbstractFile* SimpleFileFactory::createFile(std::string name) {

    AbstractFile * file = nullptr;

    if (name.length() <= 4) { //probably need to enum this file...
        return file;
    }

    if (name.substr(name.length()-4, 4) == ".txt") {
        file = new TextFile(name);
    }
    else if (name.substr(name.length()-4, 4) == ".img") {
        file = new ImageFile(name);
    }
    return file;
}

