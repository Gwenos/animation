#ifndef BLOC_H
#define BLOC_H
#include <QGLViewer/qglviewer.h>

using namespace qglviewer;

class Bloc{
    public :
        virtual void draw(GLuint texture);
};
#endif 