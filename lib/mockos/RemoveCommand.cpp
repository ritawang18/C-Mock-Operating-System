#include "mockos/RemoveCommand.h"

#include "mockos/MetadataDisplayVisitor.h"
#include "mockos/enum.h"

using namespace std;

int RemoveCommand::execute(std::string input) {
    if (input == "") {
        cout<<"Specify file to be removed or do \"help rm\" for more information"<<endl;
        return specify_file_removed;
    }
    else {
        int error = system->deleteFile(input);
        if (error) {
            cout<<"File not found or unable to be deleted"<<endl;
            return deletion_failed;
        }
        return success;
    }
}