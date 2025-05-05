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

//add a file to the system
int SimpleFileSystem::addFile(std::string name, AbstractFile * file) {
    if (file == nullptr) {
        return null_file_pointer;
    }
    //iterate through the files vector to check if the file already exist
    for (auto & element: files) {
        if (element.first == name) {
            return file_already_exist_in_system;
        }
    }
    files.insert(make_pair(name,file));
    return 0;
}


//delete the file from the system
int SimpleFileSystem::deleteFile(std::string name) {
    bool notExists = true;
    //iterate through the files vector to see if the file to be deleted already exist
    for (auto & element: files) {
        if (element.first == name) {
            notExists = false;
        }
    }
    if (notExists) {
        return file_notin_system;
    }

    bool open = false;
    //if the file is opened but not closed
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

//open the file, this returns the pointer to the file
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

    //inser the file to the vector of opened files
    openFiles.insert(files[name]);
    return files[name];
}

//close the file
int SimpleFileSystem::closeFile(AbstractFile * file) {
    for (auto & element : openFiles) {
        if (element == file) {
            //remove the fle from the vector of opened files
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

