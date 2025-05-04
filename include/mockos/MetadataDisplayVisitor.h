//
// This file contains member functions declarations for the MetaDisplayVisitor class
//

#pragma once

#include "AbstractFileVisitor.h"

class MetadataDisplayVisitor: public AbstractFileVisitor {
public:
    void visit_TextFile(TextFile*) override;
    void visit_ImageFile(ImageFile*) override;
    void visit_VideoFile(VideoFile*) override;
};
