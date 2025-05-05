#include <iostream>

#include "mockos/AbstractFileFactory.h"
#include "mockos/AbstractFileSystem.h"
#include "mockos/CommandPrompt.h"
#include "mockos/SimpleFileFactory.h"
#include "mockos/SimpleFileSystem.h"
#include "mockos/TouchCommand.h"
#include "mockos/LSCommand.h"

using namespace std;

int main() {
    AbstractFileSystem* sfs = new SimpleFileSystem();
    AbstractFileFactory* sff = new SimpleFileFactory();
    CommandPrompt* cp = new CommandPrompt;
    //configure the CommandPrompt class with the filesystem and filefactory
    cp->setFileSystem(sfs);
    cp->setFileFactory(sff);


    AbstractCommand * touch = new TouchCommand(sfs, sff);
    AbstractCommand * ls = new LSCommand(sfs);

    cp->addCommand("touch", touch);
    cp->addCommand("ls", ls);
    cp->run();

    //memory leak fix: add proper cleanup
    delete cp;  // This will also delete touch and ls commands
    delete sfs;
    delete sff;

    return 0;

}