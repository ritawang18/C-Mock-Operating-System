#include <iostream>
#include "mockos/ImageFile.h"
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
    cout<<file1.append(lol)<<endl;




    return 0;
}