#include "mockos/BasicDisplayVisitor.h"
#include <iostream>
#include "mockos/ImageFile.h"

using namespace std;


void BasicDisplayVisitor::visit_TextFile(TextFile* file) {
    for (auto & element : file->read()) {
        cout<<element;
    }
    cout<<endl;
}

void BasicDisplayVisitor::visit_ImageFile(ImageFile* file) {
    int size_ = file->read()[file->read().size() - 1] - '0';
    for (int i = 0; i < size_; i++) {
        for (int j = 0; j < size_; j++) {
            cout<<file->read()[i*size_+j];
        }
        cout<<endl;
    }
}


