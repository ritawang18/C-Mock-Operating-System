#include "mockos/SimpleFileFactory.h"
#include "mockos/SimpleFileSystem.h"
#include "mockos/AbstractFile.h"
#include <vector>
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
        cout << element << endl;
    }



    return 0;
}