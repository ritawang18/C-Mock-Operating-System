//
// This file contains member functions declarations for the BasicDisplayVisitor class (used for formatted use of DisplayCommand)
//

#pragma once

#include "AbstractFileVisitor.h"

class BasicDisplayVisitor: public AbstractFileVisitor{
public:
    void visit_TextFile(TextFile*) override;
    void visit_ImageFile(ImageFile*) override;
    void visit_VideoFile(VideoFile*) override;
};
