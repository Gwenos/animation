#include <QGLViewer/qglviewer.h>
#include "bloc.h"
#include "bee.h"
#include "glm.h"
#include "vertex.h"
#include "face.h"
#include "wind.h"

using namespace qglviewer;

class Projet : public QGLViewer {
	private :
	    GLfloat land_size;
		std::vector<Bee*> bees;
		std::vector<std::vector<Bloc*>> blocs;
		std::vector<Wind*> winds;

		GLfloat posLight[4];
		GLfloat angle;
		GLfloat radius;
		GLuint texture;

		GLMmodel* model;
		std::vector<Vertex*> points;
		std::vector<Face*> faces;
	protected:
		virtual void draw();
		virtual void init();
		virtual void animate();
		virtual QString helpString() const;
};