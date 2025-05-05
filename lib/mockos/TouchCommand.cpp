//
// This file contains member functions definitions for the TouchCommand class
//

#include <iostream>
#include "mockos/TouchCommand.h"
#include "mockos/enum.h"
#include <sstream>

#include "mockos/PasswordProxy.h"

using namespace std;

TouchCommand::TouchCommand(AbstractFileSystem * newsystem, AbstractFileFactory * newfactory): system(newsystem), factory(newfactory) {}

int TouchCommand::execute(std::string input) {
    istringstream iss(input);
    string name;
    string command;
    iss>>name;
    iss>>command;

    AbstractFile* file = factory->createFile(name);
    if (command.empty()) {
        if (file != nullptr) {
            //if file failed to be added to the file system
            int returnValue = system->addFile(name, file);
            if (returnValue != success ) {
                delete file;
                cout<<"File unable to be added to system"<<endl;
                return file_addtosystem_failed;
            }
            return success;
        }
        // Add return for case where file is nullptr
        return file_creation_failed;
    }

    //if the file is password protected
    else if (command == "-p") {
        cout<<"What is the password?"<<endl;
        string pwd;
        getline(cin,pwd);
        //dynamically create a proxy for the file
        PasswordProxy *proxy= new PasswordProxy(file,pwd);
        return system->addFile(name, proxy);
    }

    else {
        cout<<"Command parameter does not exist"<<endl;
        return this_command_not_exist;
    }
}

void TouchCommand::displayInfo() {
    cout<< "touch creates a file, touch can be invoked with the command: touch <filename>"<<endl;
}
