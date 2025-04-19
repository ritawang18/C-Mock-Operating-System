
#include <iostream>
#include "mockos/CatCommand.h"
#include "mockos/enum.h"
#include <sstream>

#include "mockos/PasswordProxy.h"

using namespace std;

CatCommand::CatCommand(AbstractFileSystem * newsystem, AbstractFileFactory * newfactory): system(newsystem), factory(newfactory) {}


int CatCommand::execute(std::string input) {
    istringstream iss(input);
    string name;
    string command;
    iss>>name;
    iss>>command;

    if (command != "-a") {
        AbstractFile * file = system->openFile(name);
        //display the file bytes
        cout<<"input data to be appended to the file. Enter :wq to save and quit, enter :q to quit without saving"<<endl;
        string data;
        cin >> data;
        //convert data to vector<char?
        file->append(data);

    }
    /*
    else {
        cout<<"File unable to be created."<<endl;
        return file_creation_failed;
    }
    */ //probably not neccesary but here incase we need it again...
}

void CatCommand::displayInfo() {
    cout<< "touch creates a file, touch can be invoked with the command: touch <filename>"<<endl;
}
