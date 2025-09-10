#ifndef BEE_H
#define BEE_H
#include <QGLViewer/qglviewer.h>

using namespace qglviewer;

class Bee {
    private :
        GLfloat bee_x;
        GLfloat bee_y;
        GLfloat bee_z;

        GLfloat angle;
       	GLfloat radius;

        GLfloat amplitude;
        GLfloat vitesse;
        GLfloat vertical_vitesse;
    public :
        Bee();
        void draw();
        void animate();
};
#endif 