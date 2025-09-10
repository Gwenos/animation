#include "projet.h"
#include "GL/glut.h"
#include <unistd.h>
#include <QKeyEvent>
#include "bloc.h"
#include "bee.h"
#include "wind.h"

using namespace std;

void Projet::init(){
    restoreStateFromFile();
    land_size = 20.0;
    angle = 0.0;
    radius = land_size;

    // ========== LUMIERE ==========
    glEnable(GL_LIGHTING);
    glEnable(GL_LIGHT0);
    glEnable(GL_BLEND);
    glEnable(GL_DEPTH_TEST);
    GLfloat yellowLight[4] = {0.7, 0.7, 0.5, 1};
    glLightfv(GL_LIGHT0, GL_AMBIENT, yellowLight);
    glLightfv(GL_LIGHT0, GL_DIFFUSE, yellowLight);
    glLightfv(GL_LIGHT0, GL_SPECULAR, yellowLight);

    //========== ABEILLE ==========
    bees = vector<Bee*>();
    int nb_bee = 5;
    for(int i=0; i<nb_bee; i++){
        Bee* bee = new Bee();
        bees.push_back(bee);
    }

    //========== BLOC ==========
    blocs = vector<vector<Bloc*>>();
    for(int i=0; i<land_size; i++){
        vector<Bloc*> row = vector<Bloc*>();
        for(int j=0; j<land_size; j++){
            Bloc* bloc = new Bloc();
            row.push_back(bloc);
        }
        blocs.push_back(row);
    }

    //========== ARBRE ==========
    model = glmReadOBJ("Lowpoly_tree_sample.obj");
    points = vector<Vertex*>();	
    for(GLuint i=3; i < (model->numvertices+1)*3; i+=3){
        Vertex* point = new Vertex(model->vertices[i], model->vertices[i+1], model->vertices[i+2]);
        points.push_back(point);
    }
    faces = vector<Face*>();
    for(GLuint i=0; i<model->numtriangles; i++){
        GLuint* idx = model->triangles[i].vindices;
        Face* face = new Face(idx[0]-1, idx[1]-1, idx[2]-1);
        face->setNormale(points.at(idx[0]-1)->getPos(), points.at(idx[1]-1)->getPos(), points.at(idx[2]-1)->getPos());
        faces.push_back(face);
    }

    //========== VENT ==========
    winds = vector<Wind*>();
    for(int i=0; i<land_size; i++){
        Wind* wind = new Wind(Vec(-5.0, 5.0, i), Vec(land_size+5.0, 5.0, i));
        winds.push_back(wind);
    }

    //========== TEXTURE ==========
    QImage* img = new QImage();
    img->load("texture_herbe.jpg", "jpg");

    QImage image = img->convertToFormat(QImage::Format_RGB888);
    image = image.mirrored(false, true);

    glGenTextures(1, &texture);
    glBindTexture(GL_TEXTURE_2D, texture);

    glTexParameterf(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameterf(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

    glTexParameterf(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP);
    glTexParameterf(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP);

    glHint(GL_POLYGON_SMOOTH_HINT, GL_NICEST);
    glTexEnvf(GL_TEXTURE_ENV, GL_RGB_SCALE, GL_INTERPOLATE);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, image.width(), image.height(), 0, GL_RGB, GL_UNSIGNED_BYTE, image.bits());

    glClearColor(0.698, 0.941, 0.925, 1.0);
    setSceneRadius(land_size/2);
    startAnimation();
    help();
}

void Projet::draw(){ 

    glTranslatef(-land_size/2, 0, -land_size/2); // centre la scene

    // ========== LUMIERE ==========
    glLightfv(GL_LIGHT0, GL_POSITION, posLight); 
    drawLight(GL_LIGHT0);

    // ========== BLOCS ==========
    glPushMatrix();
        glTranslatef(0.0, -1.0, 0.0);
        for(int i=0; i<land_size; i++){
            for(int j=0; j<land_size; j++){
                blocs.at(i).at(j)->draw(texture);  
                glTranslatef(1.0, 0.0, 0.0);
            }
            glTranslatef(-land_size, 0.0, 1.0);
        }
    glPopMatrix();

    // ========== ABEILLES ==========
    glPushMatrix();
        glTranslatef(land_size/2, 5.0, land_size/2);//position de départ
        for(Bee* bee : bees){
            bee->draw();
        }
    glPopMatrix();

    // ========== SOLEIL ==========
    glPushMatrix();
        glColor3f(1.0, 1.0, 0.0);
        glTranslatef(posLight[0], posLight[1], posLight[2]);//position de départ
        glutWireSphere(1, 30, 30);
    glPopMatrix();

    // ========== ARBRE ==========
    glPushMatrix();
    glTranslatef(land_size/2, 0, land_size/2);
    glColor3f(0.0, 1.0, 0.0);
    glBegin(GL_TRIANGLES);
	for(GLuint i=0; i<faces.size(); i++){
		Vertex* point0 = points.at(faces.at(i)->getIndices()[0]);
		Vertex* point1 = points.at(faces.at(i)->getIndices()[1]);
		Vertex* point2 = points.at(faces.at(i)->getIndices()[2]);

        if(point0->getPos().y < 10){
            glColor3f(0.612, 0.243, 0.043);
        }else{
            glColor3f(0.161, 0.561, 0.271);
        }

		glNormal3f(point0->getNormale().x, point0->getNormale().y, point0->getNormale().z );
		glVertex3f(point0->getPos().x/2, point0->getPos().y/2, point0->getPos().z/2);
		glNormal3f(point1->getNormale().x, point1->getNormale().y, point1->getNormale().z);
		glVertex3f(point1->getPos().x/2, point1->getPos().y/2, point1->getPos().z/2);
		glNormal3f(point2->getNormale().x, point2->getNormale().y, point2->getNormale().z);
		glVertex3f(point2->getPos().x/2, point2->getPos().y/2, point2->getPos().z/2);
	}
    glEnd();
    glPopMatrix();

    // ==========VENT ==========
    glPushMatrix();
        for(Wind* wind : winds){
            wind->draw();
        }
    glPopMatrix();

}

void Projet::animate(){
    //animation abeilles
    for(Bee* bee : bees){
        bee->animate();
    }

    //animation soleil
    angle += 0.05;
    posLight[0] = (land_size/2) + radius * cos(angle);
    posLight[1] = radius * sin(angle);
    posLight[2] = land_size/2;
    posLight[3] = 1.0;

    //animation vent
    for(Wind* wind : winds){
        wind->animate();
    }
    
}

QString Projet::helpString() const {
	QString text("<h2>S i m p l e V i e w e r</h2>");
	text += "Use the mouse to move the camera around the object. ";
	text += "You can respectively revolve around, zoom and translate with the "
			"three mouse buttons. ";
	text += "Left and middle buttons pressed together rotate around the camera "
			"view direction axis<br><br>";
	text += "Pressing <b>Alt</b> and one of the function keys "
			"(<b>F1</b>..<b>F12</b>) defines a camera keyFrame. ";
	text += "Simply press the function key again to restore it. Several "
			"keyFrames define a ";
	text += "camera path. Paths are saved when you quit the application and "
			"restored at next start.<br><br>";
	text +=
		"Press <b>F</b> to display the frame rate, <b>A</b> for the world axis, ";
	text += "<b>Alt+Return</b> for full screen mode and <b>Control+S</b> to save "
			"a snapshot. ";
	text += "See the <b>Keyboard</b> tab in this window for a complete shortcut "
			"list.<br><br>";
	text += "Double clicks automates single click actions: A left button double "
			"click aligns the closer axis with the camera (if close enough). ";
	text += "A middle button double click fits the zoom of the camera and the "
			"right button re-centers the scene.<br><br>";
	text += "A left button double click while holding right button pressed "
			"defines the camera <i>Revolve Around Point</i>. ";
	text += "See the <b>Mouse</b> tab and the documentation web pages for "
			"details.<br><br>";
	text += "Press <b>Escape</b> to exit the viewer.";
	return text;
}
