//
// This file contains member functions definitions for the RemoveCommand class
//
#include "mockos/RemoveCommand.h"
#include "mockos/MetadataDisplayVisitor.h"
#include "mockos/enum.h"

using namespace std;

RemoveCommand::RemoveCommand(AbstractFileSystem * system):system(system) {

}

int RemoveCommand::execute(std::string input) {
    //if user didn't enter the filename to be removed
    if (input == "") {
        cout<<"Specify file to be removed or do \"help rm\" for more information"<<endl;
        return specify_file_removed;
    }
    else {
        //delete the file to be removed
        int error = system->deleteFile(input);
        if (error) {
            cout<<"File not found or unable to be deleted"<<endl;
            return deletion_failed;
        }
        return success;
    }
}

void RemoveCommand::displayInfo() {
    cout<< "Remove command removes the file from the file system. Usage: rm <filename>"<<endl;
}