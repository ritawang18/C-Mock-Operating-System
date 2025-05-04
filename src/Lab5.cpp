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
#include "mockos/TouchCatDsParsingStrategy.h"

using namespace std;

int main() {
    AbstractFileSystem* sfs = new SimpleFileSystem();
    AbstractFileFactory* sff = new SimpleFileFactory();
    CommandPrompt* cp = new CommandPrompt;
    //configure the CommandPrompt class with the filesystem and filefactory
    cp->setFileSystem(sfs);
    cp->setFileFactory(sff);

    //basic commands
    AbstractCommand * touch = new TouchCommand(sfs, sff);
    AbstractCommand * ls = new LSCommand(sfs);
    AbstractCommand * ds = new DisplayCommand(sfs);
    AbstractCommand * cat = new CatCommand(sfs);
    AbstractCommand * copy = new CopyCommand(sfs);
    AbstractCommand * remove = new RemoveCommand(sfs);

    cp->addCommand("touch", touch);
    cp->addCommand("ls", ls);
    cp->addCommand("ds", ds);
    cp->addCommand("cat", cat);
    cp->addCommand("cp", copy);
    cp->addCommand("rm", remove);
    //adding rename command
    MacroCommand * rename = new MacroCommand(sfs);
    AbstractParsingStrategy * rps = new RenameParsingStrategy();
    rename->setParseStrategy(rps);
    rename->addCommand(copy);
    rename->addCommand(remove);
    cp->addCommand("rn", rename);

    //additional MacroCommand of choosing
    //Touch+cat+ds
    MacroCommand * combine = new MacroCommand(sfs);
    AbstractParsingStrategy * tcd = new TouchCatDsParsingStrategy();
    combine->setParseStrategy(tcd);
    combine->addCommand(touch);
    combine->addCommand(cat);
    combine->addCommand(ds);
    cp->addCommand("touch+cat+ds", combine);

    cp->run();

    //deallocate memory
    delete sfs;
    delete sff;
    delete cp;

}