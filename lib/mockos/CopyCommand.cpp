#include <iostream>
#include "mockos/CopyCommand.h"
#include "mockos/enum.h"
#include <sstream>

#include "mockos/PasswordProxy.h"
#include "mockos/SimpleFileFactory.h"

using namespace std;

CopyCommand::CopyCommand(AbstractFileSystem * newsystem, AbstractFileFactory * newfactory): system(newsystem), factory(newfactory) {}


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
        if (name.substr(name.length()-4, expected_name_length)==".txt"){
            copyname+=".txt";
            //call clone to clone to the new file/proxy
            AbstractFile* newfile=file->clone(copyname);

            //copy not created when the newfile is a nulllptr?
            if (newfile == nullptr) {
                return copy_not_created;
            }


            system->addFile(copyname,newfile);
            system->closeFile(file);
            return success;

        } else if (name.substr(name.length()-3, expected_name_length)==".img"){
            copyname+=".img";
            //call clone to clone to the new file/proxy
            AbstractFile* newfile=file->clone(copyname);

            //copy not created when the newfile is a nulllptr?
            if (newfile == nullptr) {
                return copy_not_created;
            }

            //add the new file to the system
            system->addFile(copyname,newfile);
            system->closeFile(file);
            return success;

        } else {
            cout<<"Please enter a valid name of the file to copy from with a valid extension "<<endl;
            return file_extension_not_valid;
        }
}

void CopyCommand::displayInfo() {
    cout<< "copy command copy from a existing file to a new file name with the same extension: cp <file_to_copy> <new_name_with_no_extension>"<<endl;
}
