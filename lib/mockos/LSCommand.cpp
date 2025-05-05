//
// This file contains member functions definitions for the LSCommand class
//

#include "mockos/LSCommand.h"
#include <iomanip>

#include "mockos/MetadataDisplayVisitor.h"
#include "mockos/enum.h"
#include <sstream>

using namespace std;

LSCommand::LSCommand(AbstractFileSystem * fs): system(fs) {
}

int LSCommand::execute(std::string input) {
    if (input == "") {
        auto file_set = system->getFileNames();
        int counter = 0;
        //prints out all the file namesin the file_set
        for (auto file : file_set) {
            cout<<setw(line_width)<<left<<file;
            if (counter % 2 == 1 ) {
                cout<<endl;
            }
            counter++;
        }
        cout<<endl;
        return success;
    }
    else if (input == "-m") {

        MetadataDisplayVisitor visitor;
        auto file_set = system->getFileNames();
        for (auto file_name : file_set) {
            AbstractFile * file = system->openFile(file_name);
            if (file != nullptr) {
                //accept the visitor to print out the file type and file size
                file->accept(&visitor);
                system->closeFile(file);
            }
        }
        return success;
    }
    else {
        cout<<"Invalid Command Input"<<endl;
        return Invalid_ls_command;
    }
}

void LSCommand::displayInfo() {
    cout<< "ls allows you to see the contents of the current directory"<<endl;
}