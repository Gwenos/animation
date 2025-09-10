#include "bee.h"
using namespace qglviewer;


Bee::Bee() {
    bee_x = 0.0;
    bee_y = 0.0;
    bee_z = 0.0;

    angle = rand()%10;
    radius = rand()%4+4; //[4, 7]

    amplitude = rand()%2+1; // [1, 2]
    vitesse = (rand()%4+3)/100.0; // [0.03, 0.06]
    vertical_vitesse = rand()%3+1; // [1, 3]
}

void Bee::draw(){
    glPushMatrix();

    //----------DEPLACEMENT----------
    glTranslatef(bee_x, bee_y, bee_z);
    glRotatef(-angle * (180.0 / M_PI), 0.0, 1.0, 0.0);

    //----------FACES----------
    glColor3f(0.6, 0.2, 0.2);
    glBegin(GL_QUADS);
    glVertex3f(0.0, 0.0, 0.0);//fond
    glVertex3f(0.5, 0.0, 0.0);
    glVertex3f(0.5, 0.5, 0.0);
    glVertex3f(0.0, 0.5, 0.0);

    glColor3f(1.0, 1.0, 0.0);

    glVertex3f(0.0, 0.0, 0.7);//devant
    glVertex3f(0.5, 0.0, 0.7);
    glVertex3f(0.5, 0.5, 0.7);
    glVertex3f(0.0, 0.5, 0.7);

    glVertex3f(0.0, 0.0, 0.0);//gauche
    glVertex3f(0.0, 0.0, 0.7);
    glVertex3f(0.0, 0.5, 0.7);
    glVertex3f(0.0, 0.5, 0.0);

    glVertex3f(0.5, 0.0, 0.0);//droite
    glVertex3f(0.5, 0.0, 0.7);
    glVertex3f(0.5, 0.5, 0.7);
    glVertex3f(0.5, 0.5, 0.0);

    glVertex3f(0.0, 0.0, 0.0);//bas
    glVertex3f(0.5, 0.0, 0.0);
    glVertex3f(0.5, 0.0, 0.7);
    glVertex3f(0.0, 0.0, 0.7);

    glVertex3f(0.0, 0.5, 0.0); //top
    glVertex3f(0.5, 0.5, 0.0); 
    glVertex3f(0.5, 0.5, 0.7); 
    glVertex3f(0.0, 0.5, 0.7); 
    glEnd();

    //----------YEUX----------
    glColor3f(0.0, 0.0, 0.0);
    glBegin(GL_QUADS);
    glVertex3f(0.1, 0.3, 0.71);
    glVertex3f(0.2, 0.3, 0.71);
    glVertex3f(0.2, 0.1, 0.71);
    glVertex3f(0.1, 0.1, 0.71);
    glEnd();

    glBegin(GL_QUADS);
    glVertex3f(0.3, 0.3, 0.71);
    glVertex3f(0.4, 0.3, 0.71);
    glVertex3f(0.4, 0.1, 0.71);
    glVertex3f(0.3, 0.1, 0.71);
    glEnd();

    //----------1ER RAYURE----------
    glColor3f(0.6, 0.2, 0.2);
    glBegin(GL_QUADS);
    glVertex3f(-0.01, -0.01, 0.0);//gauche
    glVertex3f(-0.01, -0.01, 0.1);
    glVertex3f(-0.01, 0.51, 0.1);
    glVertex3f(-0.01, 0.51, 0.0);

    glVertex3f(0.51, -0.01, 0.0);//droite
    glVertex3f(0.51, -0.01, 0.1);
    glVertex3f(0.51, 0.51, 0.1);
    glVertex3f(0.51, 0.51, 0.0);

    glVertex3f(-0.01, -0.01, 0.0);//bas
    glVertex3f(0.51, -0.01, 0.0);
    glVertex3f(0.51, -0.01, 0.1);
    glVertex3f(-0.01, -0.01, 0.1);

    glVertex3f(-0.01, 0.51, 0.0); //top
    glVertex3f(0.51, 0.51, 0.0); 
    glVertex3f(0.51, 0.51, 0.1); 
    glVertex3f(-0.01, 0.51, 0.1); 
    glEnd();

    //----------2E RAYURE----------
    glBegin(GL_QUADS);
    glVertex3f(-0.01, -0.01, 0.2);//gauche
    glVertex3f(-0.01, -0.01, 0.3);
    glVertex3f(-0.01, 0.51, 0.3);
    glVertex3f(-0.01, 0.51, 0.2);

    glVertex3f(0.51, -0.01, 0.2);//droite
    glVertex3f(0.51, -0.01, 0.3);
    glVertex3f(0.51, 0.51, 0.3);
    glVertex3f(0.51, 0.51, 0.2);

    glVertex3f(-0.01, -0.01, 0.2);//bas
    glVertex3f(0.51, -0.01, 0.2);
    glVertex3f(0.51, -0.01, 0.3);
    glVertex3f(-0.01, -0.01, 0.3);

    glVertex3f(-0.01, 0.51, 0.2); //top
    glVertex3f(0.51, 0.51, 0.2); 
    glVertex3f(0.51, 0.51, 0.3); 
    glVertex3f(-0.01, 0.51, 0.3); 
    glEnd();

    //----------3E RAYURE----------
    glBegin(GL_QUADS);
    glVertex3f(-0.01, -0.01, 0.4);//gauche
    glVertex3f(-0.01, -0.01, 0.5);
    glVertex3f(-0.01, 0.51, 0.5);
    glVertex3f(-0.01, 0.51, 0.4);

    glVertex3f(0.51, -0.01, 0.4);//droite
    glVertex3f(0.51, -0.01, 0.5);
    glVertex3f(0.51, 0.51, 0.5);
    glVertex3f(0.51, 0.51, 0.4);

    glVertex3f(-0.01, -0.01, 0.4);//bas
    glVertex3f(0.51, -0.01, 0.4);
    glVertex3f(0.51, -0.01, 0.5);
    glVertex3f(-0.01, -0.01, 0.5);

    glVertex3f(-0.01, 0.51, 0.4); //top
    glVertex3f(0.51, 0.51, 0.4); 
    glVertex3f(0.51, 0.51, 0.5); 
    glVertex3f(-0.01, 0.51, 0.5); 
    glEnd();

    //----------AILES----------
    glColor3f(0.7, 0.7, 0.7);
    glBegin(GL_QUADS);
    glVertex3f(0.0, 0.5, 0.1);//gauche
    glVertex3f(0.0, 0.5, 0.6);
    glVertex3f(-0.25, 0.5, 0.6);
    glVertex3f(-0.25, 0.5, 0.1);
    glEnd();

    glBegin(GL_QUADS);
    glVertex3f(0.5, 0.5, 0.1);//droite
    glVertex3f(0.5, 0.5, 0.6);
    glVertex3f(0.75, 0.5, 0.6);
    glVertex3f(0.75, 0.5, 0.1);
    glEnd();

    glPopMatrix();
}

void Bee::animate(){
    angle += vitesse;

    bee_x = radius * cos(angle);
    bee_y = amplitude * sin(vertical_vitesse * angle);
    bee_z = radius * sin(angle);
}