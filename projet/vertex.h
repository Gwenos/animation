#ifndef VERTEX_H
#define VERTEX_H

#include <QGLViewer/qglviewer.h>
#include "glm.h"
using namespace qglviewer;

class Vertex {
    private :
        Vec pos;
        Vec normale;
    public :
        Vertex(GLfloat x,GLfloat y,GLfloat z);
        Vec computeNormal(Vec point);
        Vec getPos();
        Vec getNormale();
        
};
#endif 