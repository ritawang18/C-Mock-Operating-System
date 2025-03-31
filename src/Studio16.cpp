#include <iostream>
#include "mockos/TextFile.h"
#include "mockos/AbstractFile.h"
#include <vector>
using namespace std;

int main() {
    TextFile file1("file1");

    vector<char> hi;
    for (int i  = 65; i < 70; i++) {
        hi.push_back(i);
    }

    AbstractFile & alias = file1;
    alias.write(hi);
    alias.read();
    cout << alias.getSize() << endl;
    alias.append(hi);
    alias.read();
    cout << alias.getSize() << endl;
    cout << alias.getName() << endl;


    return 0;
}