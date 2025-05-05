//
// This file contains member functions definitions for the DisplayCommand class
//

#include <iostream>
#include "mockos/DisplayCommand.h"
#include "mockos/enum.h"
#include "mockos/BasicDisplayVisitor.h"
#include <sstream>

#include "mockos/PasswordProxy.h"

using namespace std;

DisplayCommand::DisplayCommand(AbstractFileSystem * newsystem): system(newsystem) {}


int DisplayCommand::execute(std::string input) {
    istringstream iss(input);
    string name;
    string command;
    iss>>name;
    iss>>command;

    if (command.empty()) {
        AbstractFile * file = system->openFile(name);

        //print out the formatted file content
        BasicDisplayVisitor visitor;
        if (file != nullptr) {
            file->accept(&visitor);
            system->closeFile(file);
            return success;
        }
        else {
            return invalid_display;
        }
    }
    else if (command=="-d") {
        //print out the unformatted file content using file->read()
        AbstractFile * file = system->openFile(name);
        //display the file without format
        for (auto character: file->read()) {
            cout<<character;
        }
        cout<<endl;
        //don't forget to close the file
        system->closeFile(file);
        return success;
    }
    else {
        return command_does_not_exist;
    }
}

void DisplayCommand::displayInfo() {
    cout<< "Display allows you to display the file in the formatted or unformatted way, Usage: ds <filename> [-d]"<<endl;
}
