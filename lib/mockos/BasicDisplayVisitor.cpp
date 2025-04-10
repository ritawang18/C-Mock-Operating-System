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
    for (auto element : contents) {
        cout<<element;
    }
    /*
    int size = file->getImageSize();
    cout<<size;
    for (int i = 0; i < size; ++i) {
        for (int j = 0; j < size; ++j) {
            cout<<contents[i*size+j];
        }
        cout<<endl;
    }
    */
}


