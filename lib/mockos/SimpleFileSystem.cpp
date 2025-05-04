//
// This file contains member functions definitions for the SimpleFileSystem class
//

#include "mockos/SimpleFileSystem.h"
#include "mockos/enum.h"
#include <string>
#include <vector>
#include <iostream>
#include <set>

#include "mockos/ImageFile.h"
#include "mockos/TextFile.h"

using namespace std;


int SimpleFileSystem::addFile(std::string name, AbstractFile * file) {
    if (file == nullptr) {
        return null_file_pointer;
    }
    for (auto & element: files) {
        if (element.first == name) {
            return file_already_exist_in_system;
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
        return file_notin_system;
    }

    bool open = false;
    for (auto & element : openFiles) {
        if (element == files[name]) {
            open = true;
        }
    }

    if (open) {
        return file_is_open;
    }

    delete files[name];
    files.erase(name);

    return success;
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
            return success;
        }
    }
    return file_wasnot_open;
}

set<std::string> SimpleFileSystem::getFileNames() {
    set<std::string> fileNames;
    for (auto names: files) {
        fileNames.insert(names.first);
    }
    return fileNames;
}

SimpleFileSystem::~SimpleFileSystem() {
    for (auto file_pair: files) {
        delete file_pair.second;
    }
}

