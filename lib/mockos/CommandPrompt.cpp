//
// This file contains member functions definitions for the CommandPrompt class
//

#include "mockos/CommandPrompt.h"
#include "mockos/enum.h"
#include <iostream>
#include <sstream>
using namespace std;


CommandPrompt::CommandPrompt(): system(nullptr), factory(nullptr) {
}


void CommandPrompt::setFileSystem(AbstractFileSystem* newsystem) {
    system = newsystem;
}

void CommandPrompt::setFileFactory(AbstractFileFactory* newfactory) {
    factory = newfactory;
}

int CommandPrompt::addCommand(std::string name, AbstractCommand* newcommand) {
    if (commands.insert(make_pair(name, newcommand)).second) { //checks for duplicity
        return success;
    }
    return command_exist;
}

void CommandPrompt::listCommands() {
    for (auto aCommand: commands) {
        cout<<aCommand.first<<endl;
    }
}

std::string CommandPrompt::prompt() {
    cout<< "Enter a command, q to quit, help for a list of commands, or help followed by a command name for more information about that command."<<endl;
    cout<< "$ ";
    std::string input;
    getline(std::cin, input);
    return input;
}

int CommandPrompt::run() {
    while (true) {
        string input = this->prompt();
        if (input == "q") {
            return quit;
        }
        else if (input == "help") {
            this->listCommands();
        }
        else {
            bool oneword = true;
            for (char c: input) {
                if (c == ' ') {
                    oneword = false;
                }
            }

            bool commandFound = false;
            if (oneword) {
                for (auto aCommand: commands) {
                    if (aCommand.first == input) {
                        int returnValue = aCommand.second->execute("");
                        commandFound = true;
                        if (returnValue != success) {
                            cout<<"Command failed."<<endl;
                        }
                    }
                }
                if (!commandFound) {
                    cout<<"Command not found."<<endl;
                }
            }
            else {
                istringstream iss(input);
                string first;
                string second;
                iss>>first;


                if (first == "help") {
                    commandFound = false;
                    iss>>second;
                    for (auto aCommand: commands) {
                        if (aCommand.first == second) {
                            aCommand.second->displayInfo();
                            commandFound = true;
                        }
                    }
                    if (!commandFound) {
                        cout<<"No such command found."<<endl;
                    }
                }
                else {
                    size_t pos = input.find(' ');
                    string remaining=input.substr(pos+1);
                    commandFound = false;
                    for (auto aCommand: commands) {
                        if (aCommand.first == first) {
                            int returnValue = aCommand.second->execute(remaining);
                            if (returnValue != success) {
                                cout<<"Command failed."<<endl;
                            }
                            commandFound=true;
                        }
                    }
                    if (!commandFound) {
                        cout<<"Command not found."<<endl;
                    }
                }
            }
        }

    }
}

CommandPrompt::~CommandPrompt() {
    for (auto aCommand: commands) {
        delete aCommand.second;
    }
}


