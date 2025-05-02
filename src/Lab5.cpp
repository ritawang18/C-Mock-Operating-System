#include <iostream>

#include "mockos/AbstractFileFactory.h"
#include "mockos/AbstractFileSystem.h"
#include "mockos/CommandPrompt.h"
#include "mockos/SimpleFileFactory.h"
#include "mockos/SimpleFileSystem.h"
#include "mockos/TouchCommand.h"
#include "mockos/LSCommand.h"
#include "mockos/CopyCommand.h"
#include "mockos/DisplayCommand.h"
#include "mockos/RemoveCommand.h"
#include "mockos/MacroCommand.h"
#include "mockos/CatCommand.h"
#include "mockos/RenameParsingStrategy.h"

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
    AbstractCommand * ds = new DisplayCommand(sfs);
    AbstractCommand * cat = new CatCommand(sfs);

    cp->addCommand("touch", touch);
    cp->addCommand("ls", ls);
    cp->addCommand("ds", ds);
    cp->addCommand("cat", cat);
    cp->run();


    std::vector<AbstractCommand *> commands;
    AbstractCommand * copy = new CopyCommand(sfs);
    AbstractCommand * remove = new RemoveCommand(sfs);
    commands.push_back(copy);
    commands.push_back(remove);
    AbstractParsingStrategy * rps = new RenameParsingStrategy();
    AbstractCommand * rename = new MacroCommand(sfs);
    cp->addCommand("rn", rename);

    //additional MacroCommand of choosing
    //Touch+cat+ds
    std::vector<AbstractCommand *> commands1;
    AbstractCommand * display = new DisplayCommand(sfs);
    AbstractCommand * add = new CatCommand(sfs);
    commands1.push_back(touch);
    commands1.push_back(add);
    commands1.push_back(display);
    AbstractCommand * combine= new MacroCommand(sfs);

    cp->addCommand("touch+cat+ds", combine);

}