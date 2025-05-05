
#include <iostream>
#include "mockos/CopyCommand.h"
#include "mockos/enum.h"
#include <sstream>

#include "mockos/PasswordProxy.h"
#include "mockos/SimpleFileFactory.h"

using namespace std;

CopyCommand::CopyCommand(AbstractFileSystem * newsystem): system(newsystem){}


int CopyCommand::execute(std::string input) {
    istringstream iss(input);
    string name;
    string copyname;
    iss>>name;
    iss>>copyname;

    //check the extension
    if (copyname.empty()) {
        cout<<"Please enter a valid name of the file to copy to "<<endl;
        return no_copy_file_name;
    }

    //get the file pointer of the file to copy from
    AbstractFile* file = system->openFile(name);

    if (file == nullptr) {
        cout<<"The file to copy from is not found or is already opened"<<endl;
        return file_not_found;
    }
    //use factory to create a file with the same extension
    //get the extension of the file name to copy from
    //call clone to clone to the new file/proxy
    AbstractFile* newfile=file->clone(copyname);

    //copy not created when the newfile is a nullptr
    if (newfile == nullptr) {
        system->closeFile(file);
        return copy_not_created;
    }

    int result;
    result=system->addFile(newfile->getName(),newfile);
    system->closeFile(file);

    //prevent memory leak by deleting newfile if it couldn't be added to the system
    if (result != success) {
        delete newfile;
    }

    //return the non-zero enum value when the file failed to be added to the systems
    return result;

}

void CopyCommand::displayInfo() {
    cout<< "copy command copy from a existing file to a new file name with the same extension: cp <file_to_copy> <new_name_with_no_extension>"<<endl;
}
