#include "mockos/MetadataDisplayVisitor.h"
#include <iostream>
#include "mockos/ImageFile.h"
#include "mockos/TextFile.h"

using namespace std;


void MetadataDisplayVisitor::visit_TextFile(TextFile* file) {
    cout<<file->getName()<<endl;
    cout<<file->getSize()<<endl;
    cout<<"text"<<endl;
}

void MetadataDisplayVisitor::visit_ImageFile(ImageFile* file) {
    cout<<file->getName()<<endl;
    cout<<file->getSize()<<endl;
    cout<<"image"<<endl;
}


