//
// This file contains member functions definitions for the MetaDisplayVisitor class
//

#include "mockos/MetadataDisplayVisitor.h"
#include <iostream>
#include "mockos/ImageFile.h"
#include "mockos/TextFile.h"
#include "mockos/VideoFile.h"

using namespace std;

//display the file name, type and size
void MetadataDisplayVisitor::visit_TextFile(TextFile* file) {
    cout<<file->getName();
    cout<<" text ";
    cout<<file->getSize()<<endl;
}

void MetadataDisplayVisitor::visit_ImageFile(ImageFile* file) {
    cout<<file->getName();
    cout<<" image ";
    cout<<file->getSize()<<endl;
}

void MetadataDisplayVisitor::visit_VideoFile(VideoFile* file) {
    cout<<file->getName();
    cout<<" video ";
    cout<<file->getSize()<<endl;
}



