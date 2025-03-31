#include <iostream>
#include "mockos/TextFile.h"
#include "mockos/AbstractFile.h"
#include <vector>
using namespace std;

int main() {
    TextFile file1("file1");
    TextFile file2("file2");
    vector<char> hi;
    for (int i  = 65; i < 70; i++) {
        hi.push_back(i);

    }
    AbstractFile & alias = file1;
    alias.write(hi);
    alias.read();
    cout << file1.getSize() << endl;


    return 0;
}