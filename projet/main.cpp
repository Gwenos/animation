#include "projet.h"
#include "GL/glut.h"
#include <qapplication.h>

int main(int argc, char **argv) {
	glutInit(&argc, argv);
	QApplication application(argc, argv);
	Projet projet;
	projet.setWindowTitle("Mini Projet");
	projet.show();
	return application.exec();
}
