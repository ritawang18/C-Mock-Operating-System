//
// This file contains member functions definitions for the Cat class
//

#include <iostream>
#include "mockos/CatCommand.h"
#include "mockos/enum.h"
#include <sstream>

#include "mockos/PasswordProxy.h"

using namespace std;

CatCommand::CatCommand(AbstractFileSystem * newsystem): system(newsystem) {

}

int CatCommand::execute(std::string input) {
    istringstream iss(input);
    string name;
    string command;
    iss>>name;
    iss>>command;

    if (command == "-a") {
        AbstractFile * file = system->openFile(name);
        if (file ==nullptr) {
            return file_doesnot_exist;
        }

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
            //stop reading in new line when the user enter ":wq or "q"
            if (data == ":wq" || data == ":q") {
                break;
            }
            //add /n to the between each word but not at the end of the append data
            if (data!="" && newdata.size()>0) {
                newdata.push_back('\n');
            }
            //push back each new word entered
            for (auto character: data) {
                newdata.push_back(character);
            }
        }
        if (data == ":wq") {
            //append new content to the file
            int result=file->append(newdata);
            system->closeFile(file);
            return result;
        }
        if (data == ":q") {
            //close the file without appending
            system->closeFile(file);
            return success;
        }

        // Default return if data is neither ":wq" nor ":q"
        system->closeFile(file);
        return success;
    }

    //if the user just want to write or rewrite to the file but not append
    else if (command.empty()) {
        AbstractFile * file = system->openFile(name);

        if (file ==nullptr) {
            return file_doesnot_exist;
        }
        vector<char> newdata;
        cout<<"input data to be written to the file. Enter :wq to save and quit, enter :q to quit without saving"<<endl;
        string data;
        while (true) {
            getline(cin, data);
            //stop reading in new line when the user enter ":wq or "q"
            if (data == ":wq" || data == ":q") {
                break;
            }
            //add /n to the between each world but not at the end of the append data
            if (data!="" && newdata.size()>0) {
                newdata.push_back('\n');
            }
            for (auto character: data) {
                newdata.push_back(character);
            }
        }
        if (data == ":wq") {
            //call write to directly write to the file
            file->write(newdata);
            system->closeFile(file);
            return success;
        }
        if (data == ":q") {
            //quit without writting to the file
            system->closeFile(file);
            return success;
        }

        // Default return if data is neither ":wq" nor ":q"
        system->closeFile(file);
        return success;
    }

    else {
        return command_not_exist;
    }
}


//display info for cat
void CatCommand::displayInfo() {
    cout<< "cat allows you to append to or overwrite a file, Usage: cat <filename> [-a]"<<endl;
}
