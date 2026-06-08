#include "glos.h"

#include <GL/gl.h>
#include <GL/glu.h>
#include <GL/glaux.h>

void myinit(void);
void CALLBACK display(void);
void CALLBACK myReshape(GLsizei w, GLsizei h);
void CALLBACK IdleFunction(void);

static GLfloat animatie = 0;
GLUquadricObj* quadobject = gluNewQuadric();

GLfloat pozSursa[] = { 150.0, 300.0, 150.0, 1.0 };

void myinit(void) {
	glClearColor(0.0, 0.0, 0.0, 0.0);
	glEnable(GL_DEPTH_TEST);

	glEnable(GL_LIGHTING);
	glEnable(GL_LIGHT0);
	glLightfv(GL_LIGHT0, GL_POSITION, pozSursa);

	glEnable(GL_COLOR_MATERIAL);
	glColorMaterial(GL_FRONT, GL_DIFFUSE);
}

void CALLBACK IdleFunction(void)
{
	animatie += 10;
	if (animatie > 360) animatie = 0;
	display();
	Sleep(100);
}

void palarie() {
	int slices = 40;
	int stacks = 40;

	gluQuadricDrawStyle(quadobject, GLU_FILL);
	gluQuadricNormals(quadobject, GLU_SMOOTH);

	GLdouble taiere[] = { 0.0, 1.0, 0.0, 0.0 };
	// Partea de sus
	glPushMatrix();
	glTranslatef(0, 40, 0);
	glClipPlane(GL_CLIP_PLANE0, taiere);
	glEnable(GL_CLIP_PLANE0);
	gluSphere(quadobject, 50, slices, stacks);
	glDisable(GL_CLIP_PLANE0);
	glPopMatrix();

	// Corpul pălăriei
	glColor3f(0.9, 0.8, 0.4);
	glPushMatrix();
	glTranslatef(0, 40, 0);
	glRotatef(90, 1, 0, 0);
	gluCylinder(quadobject, 50, 50, 40, slices, stacks);
	glPopMatrix();

	// Partea Rosie
	glColor3f(0.8, 0.0, 0.0);
	glPushMatrix();
	glTranslatef(0, 15, 0);
	glRotatef(90, 1, 0, 0);
	gluCylinder(quadobject, 51, 51, 20, slices, stacks);
	glPopMatrix();

	// Baza pălăriei
	glColor3f(0.9, 0.8, 0.4);
	//glPushMatrix();
	//glTranslatef(0, 0, 0);
	//glRotatef(90, 1, 0, 0); 
	//// gluDisk(obiect, rază_interioară, rază_exterioară, felii, inele)
	//gluDisk(quadobject, 50, 100, slices, 1);
	//glPopMatrix();

	//glPushMatrix();
	//glTranslatef(0, -10, 0);
	//glRotatef(90, 1, 0, 0);
	//gluDisk(quadobject, 50, 100, slices, 1);
	//glPopMatrix();
	for (int i = 50;i < 101;i++) {
		glPushMatrix();
		glRotatef(90, 1, 0, 0);
		gluCylinder(quadobject, i, i, 10, slices, stacks);
		glPopMatrix();
	}
}

void CALLBACK display(void)
{
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

	glLoadIdentity();

	gluLookAt(400.0, 300.0, 400.0, 0.0, 0.0, 0.0, 0.0, 1.0, 0.0);

	//glLightfv(GL_LIGHT0, GL_POSITION, pozSursa);

	glTranslatef(0.0, 0.0, 0.0);

	glEnable(GL_LIGHTING);
	glPushMatrix();
	glRotatef(animatie, 1, 0, 1);
	palarie();
	glPopMatrix();

	auxSwapBuffers();
}

void CALLBACK myReshape(GLsizei w, GLsizei h)
{
	if (!h) return;
	glViewport(0, 0, w, h);
	glMatrixMode(GL_PROJECTION);
	glLoadIdentity();
	if (w <= h)
		glOrtho(-200.0, 200.0, 200.0 * (GLfloat)h / (GLfloat)w,
			-200.0 * (GLfloat)h / (GLfloat)w, -1000.0, 1000.0);
	else
		glOrtho(-200.0 * (GLfloat)w / (GLfloat)h,
			200.0 * (GLfloat)w / (GLfloat)h, -200.0, 200.0, -1000.0, 1000.0);
	glMatrixMode(GL_MODELVIEW);
}

int main(int argc, char** argv)
{
	auxInitDisplayMode(AUX_DOUBLE | AUX_RGB | AUX_DEPTH);
	auxInitPosition(0, 0, 800, 600);
	auxInitWindow("Palarie");
	myinit();
	auxIdleFunc(IdleFunction);

	auxReshapeFunc(myReshape);
	auxMainLoop(display);
	return 0;
}