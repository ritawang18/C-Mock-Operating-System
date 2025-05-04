//
// This file contains member functions declarations for the AbstractFileVisitor interface
//

#pragma once

class ImageFile;
class TextFile;
class VideoFile;

class AbstractFileVisitor {
public:
    virtual void visit_TextFile(TextFile*)=0;
    virtual void visit_ImageFile(ImageFile*)=0;
    virtual void visit_VideoFile(VideoFile*)=0;
    virtual ~AbstractFileVisitor() = default;
};
