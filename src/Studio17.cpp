#include <iostream>
#include "mockos/ImageFile.h"
#include "mockos/TextFile.h"
#include "mockos/SimpleFileSystem.h"

#include "mockos/AbstractFile.h"
#include <vector>
using namespace std;

int main() {
    vector<char> lol = { 'X', ' ', 'X', ' ' , 'X', ' ' , 'X',' ' , 'X', '3' };
    ImageFile file1("file1");
    file1.write(lol);
    cout<<file1.getSize()<<endl;
    cout<<file1.getName()<<endl;
    file1.read();
    cout<<file1.append(lol)<<endl<<endl<<endl;

    SimpleFileSystem system1{};
    ImageFile imgfile1("imgfile1");
    ImageFile imgfile2("imgfile2");
    TextFile textfile1("textfile1");

    cout<<system1.addFile("imgfile1", &imgfile1)<<endl;
    cout<<system1.addFile("imgfile2", &imgfile2)<<endl;
    cout<<system1.addFile("textfile1", &textfile1)<<endl;
    cout<<system1.createFile("lol.txt")<<endl;
    cout<<system1.createFile("lol.img")<<endl;
    cout<<system1.createFile("lol.im3")<<endl;
    cout<<system1.addFile("file1", &file1)<<endl;
    cout<<system1.openFile("textfile1")<<endl;
    cout<<system1.openFile("textfile1")<<endl;
    cout<<system1.openFile("imgfile2")<<endl;
    cout<<system1.deleteFile("lol.img")<<endl;
    cout<<system1.deleteFile("imgfile2")<<endl;








    return 0;
}