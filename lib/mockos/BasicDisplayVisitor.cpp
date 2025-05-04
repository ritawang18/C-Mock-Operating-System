//
// This file contains member functions definitions for the BasicDisplayVisitor class (used for formatted use of DisplayCommand)
//

#include "mockos/BasicDisplayVisitor.h"
#include <iostream>
#include "mockos/ImageFile.h"
#include "mockos/TextFile.h"
#include "mockos/VideoFile.h"

using namespace std;


void BasicDisplayVisitor::visit_TextFile(TextFile* file) {
    for (auto & element : file->read()) {
        cout<<element;
    }
    cout<<endl;
}

void BasicDisplayVisitor::visit_ImageFile(ImageFile* file) {
    vector<char> contents = file->read();
    /*
    for (auto element : contents) {
        cout<<element;
    }
    */

    int size = sqrt(file->getSize());
    for (int i = 0; i < size; ++i) {
        for (int j = 0; j < size; ++j) {
            cout<<contents[i*size+j];
        }
        cout<<endl;
    }

}

void BasicDisplayVisitor::visit_VideoFile(VideoFile* file) {
    auto frames = file->readFrames();
    BasicDisplayVisitor visitor;
    for (auto frame : frames) {
        frame->accept(&visitor);
        cout<<endl<<endl<<endl;;
    }
}

