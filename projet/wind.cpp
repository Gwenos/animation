#include "wind.h"
using namespace qglviewer;

Wind::Wind(Vec from, Vec to) {

    GLfloat height = rand()%9+2;// [2,10]
    from.y = height;
    to.y = height;

	m0 = Vec(25.0, 20.0, 0.0);
	m1 = Vec(25.0, 20.0, 0.0);

    this->from = from;
    this->to = to;
    visible = rand()%2; // [0, 1]
    speed = (rand()%3+1)/100.0; // [0.01, 0.03]
}

Vec Wind::curve(GLfloat t) {
	GLfloat H00 = 2*pow(t, 3) - 3*pow(t, 2) + 1;
	GLfloat H10 = pow(t, 3) - 2*pow(t, 2) + t;
	GLfloat H01 = -2*pow(t, 3) + 3*pow(t, 2);
	GLfloat H11 = pow(t, 3) - pow(t, 2);
	Vec CHermite = H00*from + H10*m0 + H01*to + H11*m1;
	return CHermite;
}

void Wind::draw(){
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glColor4f(0.4, 0.4, 0.8, 0.75);
    glPointSize(3);
    glBegin(GL_LINE_STRIP);
    for(GLfloat t=0.0; t<=1.0; t+=0.01){
        if(visible > t-0.1 && visible <t+0.1){
            Vec vec = curve(t);
            glVertex3f(vec.x, vec.y, vec.z);
        }
    }
    glEnd();
    glDisable(GL_BLEND);
}

void Wind::animate(){
    if(visible>=1.1) visible = -0.1;
    visible += speed;
}
