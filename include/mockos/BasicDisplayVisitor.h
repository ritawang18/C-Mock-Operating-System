#pragma once

#include "AbstractFileVisitor.h"

class BasicDisplayVisitor {
public:
    void visit_TextFile(TextFile*);
    void visit_ImageFile(ImageFile*);
};
