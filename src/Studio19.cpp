#include "mockos/SimpleFileFactory.h"
#include "mockos/SimpleFileSystem.h"
#include "mockos/AbstractFile.h"
#include <vector>

#include "mockos/BasicDisplayVisitor.h"
#include "mockos/ImageFile.h"
using namespace std;

int main() {
    AbstractFileSystem * system = new SimpleFileSystem();
    AbstractFileFactory * factory = new SimpleFileFactory();


    AbstractFile * file = factory->createFile("test.txt");
    AbstractFile * imgFile = factory->createFile("imgTest.img");

    system->addFile("test.txt", file);
    system->addFile("imgTest.img", imgFile);

    for (auto element : file->read()) {
        cout << element << endl;
        cout<< "one" << endl;
    }

    vector<char> lol = { 'X', ' ', 'X', ' ' , 'X', ' ' , 'X',' ' , 'X', '3' };
    file->write(lol);

    for (auto element : file->read()) {
        cout << element;
    }

    AbstractFileVisitor *  vistor = new BasicDisplayVisitor();

    ImageFile* imgFileTest = new ImageFile("testimage");

    vistor->visit_ImageFile(imgFileTest);

    //properly prevent memory leaks
    delete vistor;
    delete imgFileTest;
    delete system;
    delete factory;

    return 0;
}