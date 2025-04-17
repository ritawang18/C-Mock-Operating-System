
#include <iostream>
#include "mockos/TouchCommand.h"
#include "mockos/enum.h"

using namespace std;

TouchCommand::TouchCommand(AbstractFileSystem * newsystem, AbstractFileFactory * newfactory): system(newsystem), factory(newfactory) {}


int TouchCommand::execute(std::string name) {
    AbstractFile* file = factory->createFile(name);
    if (file != nullptr) {
        int returnValue = system->addFile(name, file);
        if (returnValue != 0 ) {
            delete file;
            cout<<"File unable to be added to system"<<endl;
            return file_addtosystem_failed;
        }
        return 0;
    }
    else {
        cout<<"File unable to be created."<<endl;
        return file_creation_failed;
    }

}

void TouchCommand::displayInfo() {
    cout<< "touch creates a file, touch can be invoked with the command: touch <filename>"<<endl;
}
