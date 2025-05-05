#include "./mockos/PasswordProxy.h"
#include "mockos/MetadataDisplayVisitor.h"
#include "mockos/SimpleFileFactory.h"
using namespace std;
#include <iostream>

int main() {
    AbstractFileFactory * factory = new SimpleFileFactory();

    AbstractFile * file = factory->createFile("test.txt");
    AbstractFile * imgFile = factory->createFile("imgTest.img");

    MetadataDisplayVisitor * visitor = new MetadataDisplayVisitor();

    PasswordProxy proxy1(file, "studio20");

    vector<char> lol = { 'X', ' ', 'X', ' ' , 'X', ' ' , 'X',' ' , 'X', '3' };
    proxy1.read();
    proxy1.write(lol);
    proxy1.append({ 'X', ' ', 'X', ' ' , 'X', ' ' , 'X',' ' , 'X', '3' });
    cout<<proxy1.getName()<<endl;
    cout<<proxy1.getSize()<<endl;
    proxy1.accept(visitor);

    // Memory leak fix: add proper cleanup
    delete visitor;
    delete imgFile;  // file is managed by proxy1
    delete factory;

    return 0;
}