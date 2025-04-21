#include <iostream>

#include "mockos/AbstractFileFactory.h"
#include "mockos/AbstractFileSystem.h"
#include "mockos/CommandPrompt.h"
#include "mockos/SimpleFileFactory.h"
#include "mockos/SimpleFileSystem.h"
#include "mockos/TouchCommand.h"
#include "mockos/LSCommand.h"
#include "mockos/CopyCommand.h"

using namespace std;

int main() {
    AbstractFileSystem* sfs = new SimpleFileSystem();
    AbstractFileFactory* sff = new SimpleFileFactory();
    CommandPrompt* cp = new CommandPrompt;
    //configure the CommandPrompt class with the filesystem and filefactory
    cp->setFileSystem(sfs);
    cp->setFileFactory(sff);


    AbstractCommand * ct = new TouchCommand(sfs, sff);
    AbstractCommand * another = new LSCommand(sfs);

    cp->addCommand("touch", ct);
    cp->addCommand("ls", another);
    cp->run();


}