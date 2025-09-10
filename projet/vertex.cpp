#include "vertex.h"
using namespace qglviewer;


Vertex::Vertex(GLfloat x,GLfloat y,GLfloat z) {
    pos = Vec(x, y, z);
    normale = computeNormal(pos);
}

Vec Vertex::computeNormal(Vec point){
	int hypo = sqrt(pow(point.x, 2) + pow(point.y, 2) + pow(point.z, 2));
	GLfloat nx = point.x / hypo;
	GLfloat ny = point.y / hypo;
	GLfloat nz = point.z / hypo;
	return Vec(nx, ny, nz);
}

Vec Vertex::getPos(){
    return pos;
}

Vec Vertex::getNormale(){
    return normale;
}

