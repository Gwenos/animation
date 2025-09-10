#include "face.h"
using namespace qglviewer;

Face::Face(GLuint i, GLuint j, GLuint k){
    indices[0] = i;
    indices[1] = j;
    indices[2] = k;
}

void Face::setNormale(Vec p1, Vec p2, Vec p3){
	GLfloat nx = (p2.y - p1.y) * (p3.z - p1.z) - (p2.z - p1.z) * (p3.y - p1.y);
	GLfloat ny = (p2.z - p1.z)*(p3.x - p1.x) - (p2.x - p1.x) * (p3.z - p1.z);
	GLfloat nz = (p2.x - p1.x) * (p2.y - p1.y) - (p2.y - p1.y) * (p3.x - p1.x);
	normale = Vec(nx, ny, nz);
}

GLuint* Face::getIndices(){
    return indices;
}

Vec Face::getNormal(){
    return normale;
}