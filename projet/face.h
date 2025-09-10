#ifndef FACE_H
#define FACE_H

#include <QGLViewer/qglviewer.h>
#include "glm.h"
using namespace qglviewer;

class Face {
    private :
        GLuint indices[3];
        Vec normale;
    public :
        Face(GLuint i, GLuint j, GLuint k);
        void setNormale(Vec p1, Vec p2, Vec p3);
        GLuint* getIndices();
        Vec getNormal();
};
#endif 