#include "mockos/BasicDisplayVisitor.h"
#include <iostream>
#include "mockos/ImageFile.h"
#include "mockos/TextFile.h"

using namespace std;


void BasicDisplayVisitor::visit_TextFile(TextFile* file) {
    for (auto & element : file->read()) {
        cout<<element;
    }
    cout<<endl;
}

void BasicDisplayVisitor::visit_ImageFile(ImageFile* file) {
    vector<char> contents = file->read();
    int size = contents.back() - '0';
    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            char c = contents[i*size+j];

            cout<<c;
        }
        cout<<endl;
    }
}


