#ifndef WIND_H
#define WIND_H

#include <QGLViewer/qglviewer.h>
using namespace qglviewer;

class Wind {
    private :
        Vec from;
        Vec to;
        Vec m0;
        Vec m1;
        GLfloat visible;
        GLfloat speed;
    public :
        Wind(Vec from, Vec to);
        virtual Vec curve(GLfloat t);
        virtual void draw();
        virtual void animate();
};
#endif 