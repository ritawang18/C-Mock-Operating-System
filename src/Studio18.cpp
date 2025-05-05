

#include "mockos/SimpleFileFactory.h"
#include "mockos/SimpleFileSystem.h"
#include "mockos/AbstractFile.h"
#include <vector>
using namespace std;

int main()
{
    AbstractFileSystem * system = new SimpleFileSystem();
    AbstractFileFactory * factory = new SimpleFileFactory();


    AbstractFile * file = factory->createFile("test.txt");


    AbstractFile * imgFile = factory->createFile("imgTest.img");

    system->addFile("test.txt", file);
    system->addFile("imgTest.img", imgFile);

    vector<char> lol = { 'X', ' ', 'X', ' ' , 'X', ' ' , 'X',' ' , 'X', '3' };

    file->write(lol);

    cout<<file->getSize()<<endl;
    cout<<file->getName()<<endl;
    file->read();
    cout<<file->append(lol)<<endl<<endl<<endl;


    // Memory leak fix: add proper cleanup
    delete system;  // This will also delete file and imgFile
    delete factory;

    return 0;
}