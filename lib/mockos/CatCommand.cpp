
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

    if (command == "-a") {
        AbstractFile * file = system->openFile(name);

        //display the file bytes
        for (auto character: file->read()) {
            cout<<character;
        }
        cout<<endl;


        vector<char> newdata;
        cout<<"input data to be appended to the file. Enter :wq to save and quit, enter :q to quit without saving"<<endl;
        string data;
        while (true) {
            getline(cin, data);
            if (data == ":wq" || data == ":q") {
                break;
            }
            for (auto character: data) {
                newdata.push_back(character);
            }
            newdata.push_back('\n');
        }
        if (data == ":wq") {
            file->append(newdata);
            system->closeFile(file);
            return success;
        }
        if (data == ":q") {
            system->closeFile(file);
            return success;
        }
    }

    else if (command.empty()) {
        AbstractFile * file = system->openFile(name);

        vector<char> newdata; //so idk if this is gonna be a problem if it like destroys itself...
        cout<<"input data to be appended to the file. Enter :wq to save and quit, enter :q to quit without saving"<<endl;
        string data;
        while (true) {
            getline(cin, data);
            if (data == ":wq" || data == ":q") {
                break;
            }
            for (auto character: data) {
                newdata.push_back(character);
            }
            newdata.push_back('\n');
        }
        if (data == ":wq") {
            file->write(newdata);
            system->closeFile(file);
            return success;
        }
        if (data == ":q") {
            system->closeFile(file);
            return success;
        }
    }

    else {
        return command_not_exist;
    }
    /*
    else {
        cout<<"File unable to be created."<<endl;
        return file_creation_failed;
    }
    */ //probably not neccesary but here incase we need it again...
}

void CatCommand::displayInfo() {
    cout<< "cat allows you to append to or overwrite a file, Usage: cat <filename> [-a]"<<endl;
}
