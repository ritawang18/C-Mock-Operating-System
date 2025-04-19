#include "mockos/SimpleFileSystem.h"
#include <string>
#include <vector>
#include <iostream>
#include <set>

#include "mockos/ImageFile.h"
#include "mockos/TextFile.h"

using namespace std;


int SimpleFileSystem::addFile(std::string name, AbstractFile * file) {
    if (file == nullptr) {
        return 3;
    }
    for (auto & element: files) {
        if (element.first == name) {
            return 4;
        }
    }
    files.insert(make_pair(name,file));
    return 0;
}




int SimpleFileSystem::deleteFile(std::string name) {
    bool notExists = true;
    for (auto & element: files) {
        if (element.first == name) {
            notExists = false;
        }
    }
    if (notExists) {
        return 7;
    }

    bool open = false;
    for (auto & element : openFiles) {
        if (element == files[name]) {
            open = true;
        }
    }

    if (open) {
        return 8;
    }

    delete files[name];
    files.erase(name);

    return 0;
}

AbstractFile * SimpleFileSystem::openFile(std::string name) {
    bool notExists = true;
    for (auto & element: files) {
        if (element.first == name) {
            notExists = false;
        }
    }
    if (notExists) {
        return nullptr;
    }

    for (auto & element : openFiles) {
        if (element == files[name]) {
            return nullptr;
        }
    }

    openFiles.insert(files[name]);
    return files[name];
}

int SimpleFileSystem::closeFile(AbstractFile * file) {
    for (auto & element : openFiles) {
        if (element == file) {
            openFiles.erase(file);
            return 0;
        }
    }
    return 6;
}

set<std::string> SimpleFileSystem::getFileNames() {
    set<std::string> fileNames;
    for (auto names: files) {
        fileNames.insert(names.first);
    }
    return fileNames;
}

