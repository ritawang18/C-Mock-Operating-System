
#include <iostream>
#include "mockos/TouchCommand.h"

using namespace std;

TouchCommand::TouchCommand(AbstractFileSystem * newsystem, AbstractFileFactory * newfactory): system(newsystem), factory(newfactory) {}


int TouchCommand::execute(std::string name) {
    AbstractFile* file = factory->createFile(name);
    if (file != nullptr) {
        int returnValue = system->addFile(name, file);
        if (returnValue != 0 ) {
            delete file;
            cout<<"File unable to be added to system"<<endl;
            return -77;
        }
        return 0;
    }
    else {
        cout<<"File unable to be created."<<endl;
        return -66;
    }

}

void TouchCommand::displayInfo() {
    cout<< "touch creates a file, touch can be invoked with the command: touch <filename>"<<endl;
}
