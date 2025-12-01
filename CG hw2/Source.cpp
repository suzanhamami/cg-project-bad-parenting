#include <GL/glut.h>
#include <math.h>
#include <stdlib.h>   
#include <time.h>     
#include <cstdlib>

double th = 0;
int r = 1;
double atx = 0;
double atz = 0;
double ex = 0;
double ez = 0;
int l = 0;
bool timerActivate = false;
bool thunderActive = false;
float thunderScale = 1;

GLUquadricObj* obj = gluNewQuadric();
void InitGL(void)
{
	glShadeModel(GL_SMOOTH);                           // Enable Smooth Shading
	glClearColor(0.05f, 0.05f, 0.1f, 1.0f);


	glClearDepth(1.0f);                                // Depth Buffer Setup
	glEnable(GL_DEPTH_TEST);                           // Enables Depth Testing
	glDepthFunc(GL_LEQUAL);                            // The Type Of Depth Testing To Do
	glHint(GL_PERSPECTIVE_CORRECTION_HINT, GL_NICEST);  // Really Nice Perspective Calculations

	glEnable(GL_COLOR_MATERIAL);
	glColorMaterial(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE);


	glEnable(GL_FOG);
	GLfloat fogColor[] = { 0.1f, 0.1f, 0.1f, 0.1f };
	glFogfv(GL_FOG_COLOR, fogColor);
	glFogi(GL_FOG_MODE, GL_EXP);
	glFogf(GL_FOG_DENSITY, 0.02f);
	glEnable(GL_BLEND);
	glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
}


void Thunder(int value) {
	if (!thunderActive) {
		if (rand() % 6 == 0) {
			thunderActive = true;
			thunderScale = 5;
		}
	}
	else {
		thunderScale -= 0.9;
		if (thunderScale <= 1)
			thunderActive = false;
	}
	glutPostRedisplay();
	glutTimerFunc(50, Thunder, 0);
}
void drawThunder(void) {
	if (thunderActive) {
		glPushMatrix();
		glColor4f(1.0f, 1.0f, 0.9f, 1.0f); // Bright white with a slight yellow tint
		glTranslatef(-301.5, 13, -42);
		glScalef(0.1, 2, 5);
		glScalef(thunderScale, thunderScale, thunderScale);
		glutSolidCube(5);
		glPopMatrix();






	}
}

void timer(int value) {
	if (!timerActivate) return;
	if (l > -90) {
		l -= 5;
		glutPostRedisplay();
		glutTimerFunc(100, timer, 0);
	}
}

void timer2(int) {
	if (timerActivate) return;
	if (l < 0) {
		l += 5;
		glutPostRedisplay();
		glutTimerFunc(100, timer2, 0);
	}
}

void keyboard(unsigned char key, int x, int y)
{
	switch (key)
	{
	case 'c': {
		timerActivate = false;
		timer2(0);
		break;
	}
	case 'o': {
		timerActivate = true;
		timer(0);
		break;
	}
	default:
		break;
	}
	glutPostRedisplay();
}

void special(int key, int x, int y) {

	switch (key) {
	case GLUT_KEY_RIGHT:
		th = th + 0.1;
		break;
	case GLUT_KEY_LEFT:
		th = th - 0.1;
		break;
	case GLUT_KEY_UP:
		ex = ex + cos(th);
		ez = ez + sin(th);
		break;
	case GLUT_KEY_DOWN:
		ex = ex - cos(th);
		ez = ez - sin(th);
		break;
	default:
		break;
	}
	glutPostRedisplay();
}

void ReSizeGLScene(int w, int h)
{
	glViewport(0, 0, (GLsizei)w, (GLsizei)h);
	glMatrixMode(GL_PROJECTION);
	glLoadIdentity();
	gluPerspective(60.0, (GLfloat)w / (GLfloat)h, 2.0f, 1000.0f);
	glMatrixMode(GL_MODELVIEW);
	glLoadIdentity();
}

void RonEyes() {
	//eyebrow
	glPushMatrix();
	glRotatef(8, 1, 0, 0);
	glPushMatrix();
	glColor3f(0, 0, 0);
	glTranslatef(0.56, 1.74, -9.1);
	glScalef(0.4, 0.3, 1);
	gluPartialDisk(obj, 0.4, 0.5, 50, 50, 50, -110);
	glPopMatrix();
	glPopMatrix();
	//eyelid
	glPushMatrix();
	glRotatef(8, 1, 0, 0);
	glPushMatrix();
	glTranslatef(0.55, 1.54, -9.1);
	glScalef(0.22, 0.4, 1);
	gluPartialDisk(obj, 0.4, 0.5, 50, 50, 50, -110);
	glPopMatrix();
	glPopMatrix();
	//eyeball
	glPushMatrix();
	glTranslatef(0.53, 2.8, -9);
	glScalef(0.7, 1.2, 1);
	glutSolidSphere(0.2, 50, 50);
	glPopMatrix();
	//iris
	glPushMatrix();
	glColor3f(1, 1, 1);
	glTranslatef(0.54, 2.8, -8.9);
	glScalef(0.3, 1.1, 1.2);
	glutSolidSphere(0.1, 50, 50);
	glPopMatrix();
	//eyelid
	glPushMatrix();
	glColor3f(0, 0, 0);
	glRotatef(8, 1, 0, 0);
	glPushMatrix();
	glTranslatef(0.55, 1.48, -9.1);
	glScalef(0.22, 0.4, 1);
	gluPartialDisk(obj, 0.4, 0.5, 50, 50, 130, 110);
	glPopMatrix();
	glPopMatrix();
}

void RonHead() {
	//face
	glPushMatrix();
	glColor3f(181.0f / 255.0f, 219.0f / 255.0f, 75.0f / 255.0f);
	glTranslatef(0, 3, -10);
	glutSolidSphere(1.3, 50, 50);
	glPopMatrix();

	//hair
	glPushMatrix();
	glColor3f(0, 0, 0);
	glTranslatef(0.1, 3.5, -10);
	glScalef(1.6, 1.7, 2.9);
	glutSolidSphere(0.5, 50, 50);
	glPopMatrix();

	glPushMatrix();
	glTranslatef(0.4, 3.7, -10);
	glRotatef(30, 0, 0, -1);
	glScalef(1.8, 1.2, 2.3);
	glutSolidSphere(0.5, 50, 50);
	glPopMatrix();

	glPushMatrix();
	glTranslatef(-0.5, 3.6, -10);
	glRotatef(45, 0, 0, 1);
	glScalef(1.9, 1.2, 2.4);
	glutSolidSphere(0.5, 50, 50);
	glPopMatrix();
	glPushMatrix();
	glColor3f(0, 0, 0);
	glTranslatef(0, 3, -10.85);
	glScalef(1, 1, 0.5);
	glutSolidSphere(1, 50, 50);
	glPopMatrix();
	//nose
	glPushMatrix();
	glTranslatef(0.07, 2.3, -8.9);
	glScalef(1, 0.7, 1.2);
	glutSolidSphere(0.04, 50, 50);
	glPopMatrix();
	glPushMatrix();
	glTranslatef(-0.07, 2.3, -8.9);
	glScalef(1, 0.7, 1.2);
	glutSolidSphere(0.04, 50, 50);
	glPopMatrix();
	glPushMatrix();
	glTranslatef(-0.08, 2.2, -8.9);
	glRotatef(90, -1, 0, 0);
	gluCylinder(obj, 0.01, 0.01, 0.1, 50, 50);
	glPopMatrix();
	//mouth
	glPushMatrix();
	glTranslatef(0, 2, -9.1);
	glScalef(0.5, 0.3, 1);
	glRotatef(8, 1, 0, 0);
	gluPartialDisk(obj, 0.25, 0.3, 50, 50, 50, -110);
	glPopMatrix();
	//cheeks
	glPushMatrix();
	glColor3f(0.949, 0.369, 0.369);
	glTranslatef(0.6, 2.3, -9);
	glScalef(1.4, 0.8, 1);
	glutSolidSphere(0.12, 50, 50);
	glPopMatrix();
	glPushMatrix();
	glTranslatef(-0.6, 2.3, -9);
	glScalef(1.4, 0.8, 1);
	glutSolidSphere(0.12, 50, 50);
	glPopMatrix();
	//eyes
	glPushMatrix();
	RonEyes();
	glPopMatrix();
	glPushMatrix();
	glScalef(-1, 1, 1);
	RonEyes();
	glPopMatrix();
}

void RonArms() {
	glPushMatrix();
	glColor3f(0, 0, 0);
	glTranslatef(0.6, 1.6, -10);
	glRotatef(115, 1, 1, 0);
	glScalef(0.4, 0.4, 1);
	gluCylinder(obj, 0.5, 0.8, 2, 50, 50);
	glPopMatrix();
	glPushMatrix();
	glColor3f(181.0f / 255.0f, 219.0f / 255.0f, 75.0f / 255.0f);
	glTranslatef(2, 0.2, -10.8);
	glScalef(0.8, 0.7, 1);
	glutSolidSphere(0.5, 50, 50);
	glPopMatrix();
}

void RonLegs() {
	glPushMatrix();
	glColor3f(0, 0, 0);
	glTranslatef(1, -3, -10);
	glRotatef(90, -1, 0, 0);
	glRotatef(10, 0, -1, 0);
	gluCylinder(obj, 0.5, 0.4, 2.5, 50, 50);
	glPopMatrix();
	glPushMatrix();
	glTranslatef(0.95, -2.8, -10);
	glScalef(1.2, 0.6, 1);
	glutSolidCube(0.9);
	glPopMatrix();
}

void RonBody() {

	glPushMatrix();

	double y = 1.5;
	double topradius = 0.6;
	double bottomradius = 0.7;

	for (int i = 0;i < 5;i++) {
		glPushMatrix();
		glColor3f(1, 1, 1);
		glTranslatef(0, y, -10);
		glRotatef(90, -1, 0, 0);
		gluCylinder(obj, bottomradius, topradius, 0.25, 50, 50);
		glPopMatrix();
		y -= 0.25;
		topradius = bottomradius;
		bottomradius += 0.1;
		if (i == 4)
			break;
		glPushMatrix();
		glColor3f(1, 0, 0);
		glTranslatef(0, y, -10);
		glRotatef(90, -1, 0, 0);
		gluCylinder(obj, bottomradius, topradius, 0.25, 50, 50);
		glPopMatrix();
		y -= 0.25;
		topradius = bottomradius;
		bottomradius += 0.1;
	}

	glPushMatrix();
	glColor3f(0, 0, 0);
	glTranslatef(0, y - 0.112, -10);
	glRotatef(90, -1, 0, 0);
	gluCylinder(obj, bottomradius, topradius, 0.3, 50, 50);
	glPopMatrix();

	glPushMatrix();
	glColor3f(0, 0, 0);
	glTranslatef(0, y - 0.112, -10);
	glRotatef(180, 0, -1, 1);
	glScalef(1, 1, 0.5);
	glutSolidCone(bottomradius, 2, 50, 50);
	glPopMatrix();

	glPopMatrix();

	//arms
	glPushMatrix();
	RonArms();
	glPopMatrix();
	glPushMatrix();
	glScalef(-1, 1, 1);
	RonArms();
	glPopMatrix();
	//legs
	glPushMatrix();
	RonLegs();
	glPopMatrix();
	glPushMatrix();
	glScalef(-1, 1, 1);
	RonLegs();
	glPopMatrix();
}

void Ron() {
	glPushMatrix();
	RonHead();
	glPopMatrix();
	glPushMatrix();
	RonBody();
	glPopMatrix();
}


void RobinEyes() {
	//eyebrow
	glPushMatrix();
	glRotatef(8, 1, 0, 0);
	glPushMatrix();
	glColor3f(0, 0, 0);
	glTranslatef(0.56, 1.66, -9.1);
	glScalef(0.4, 0.3, 1);
	gluPartialDisk(obj, 0.5, 0.7, 50, 50, 50, -110);
	glPopMatrix();
	glPopMatrix();
	//eyeball
	glPushMatrix();
	glColor3f(1, 1, 1);
	glTranslatef(0.54, 2.7, -9);
	glScalef(0.5, 1, 1);
	glutSolidSphere(0.3, 50, 50);
	glPopMatrix();
	//eyelids
	glPushMatrix();
	glColor3f(0, 0, 0);
	glTranslatef(0.54, 2.66, -8.87);
	glScalef(1.8, 3.3, 1);
	glRotatef(20, 1, 0, 0);
	glRotatef(10, 0, -1, 0);
	gluDisk(obj, 0.08, 0.09, 50, 50);
	glPopMatrix();
	glPushMatrix();
	double x = 0.5;
	for (double i = 0; i < 3; i++)
	{
		glPushMatrix();
		glTranslatef(x, 2.41, -9);
		glScalef(0.1, 0.5, 1);
		glutSolidCube(0.2);
		x += 0.05;
		glPopMatrix();
	}
	glPopMatrix();
	glPushMatrix();
	double y = 0.5;
	for (double i = 0; i < 3; i++)
	{
		glPushMatrix();
		glTranslatef(y, 2.95, -8.9);
		glScalef(0.1, 0.4, 1);
		glutSolidCube(0.2);
		y += 0.05;
		glPopMatrix();
	}
	glPopMatrix();
	//iris
	glPushMatrix();
	glColor3f(0, 0, 0);
	glTranslatef(0.54, 2.65, -8.9);
	glScalef(0.4, 0.8, 1);
	glutSolidSphere(0.25, 50, 50);
	glPopMatrix();

	//freckles
	glPushMatrix();
	glColor3f(0.5411, 0.4588, 0.1882);
	glTranslatef(0.5, 2.25, -9.2);
	glScalef(1.2, 1.2, 1);
	glutSolidSphere(0.04, 50, 50);
	glPopMatrix();
	glPushMatrix();
	glColor3f(0.5411, 0.4588, 0.1882);
	glTranslatef(0.75, 2.25, -9.4);
	glScalef(1.2, 1.2, 1);
	glutSolidSphere(0.04, 50, 50);
	glPopMatrix();
	glPushMatrix();
	glColor3f(0.5411, 0.4588, 0.1882);
	glTranslatef(0.65, 2.15, -9.4);
	glScalef(1.2, 1.2, 1);
	glutSolidSphere(0.04, 50, 50);
	glPopMatrix();

}

void RobinHead() {
	glPushMatrix();
	double a[] = { 0,1,0,-2.4 };
	glEnable(GL_CLIP_PLANE0);
	glClipPlane(GL_CLIP_PLANE0, a);
	glColor3f(223.0f / 255.0f, 206.0f / 255.0f, 83.0f / 255.0f);
	glTranslatef(0, 3, -10);
	glutSolidSphere(1.3, 50, 50);
	glDisable(GL_CLIP_PLANE0);
	glPopMatrix();
	glPushMatrix();
	glTranslatef(0, 1.63, -10);
	glRotatef(90, -1, 0, 0);
	gluCylinder(obj, 0.2, 1.17, 0.78, 50, 50);
	glPopMatrix();

	glPushMatrix();
	glColor3f(0, 0, 0);
	glTranslatef(0.35, 3.67, -9.9);
	glRotatef(35, 0, 0, -1);
	glScalef(1.9, 1.1, 2.6);
	glutSolidSphere(0.6, 50, 50);
	glPopMatrix();

	glPushMatrix();
	glTranslatef(-0.65, 3.63, -9.85);
	glRotatef(45, 0, 0, 1);
	glScalef(1.5, 0.8, 2.5);
	glutSolidSphere(0.6, 50, 50);
	glPopMatrix();

	glPushMatrix();
	glColor3f(0, 0, 0);
	glTranslatef(0, 2.9, -10.9);
	//glRotatef(38, 0, 0, -1);
	glScalef(1.55, 1.5, 0.75);
	glutSolidSphere(1, 50, 50);
	glPopMatrix();

	glPushMatrix();
	RobinEyes();
	glPopMatrix();
	glPushMatrix();
	glScalef(-1, 1, 1);
	RobinEyes();
	glPopMatrix();

	//nose
	glPushMatrix();
	glColor3f(215.0f / 255.0f, 195.0f / 255.0f, 40.0f / 255.0f);
	glTranslatef(0, 2.3, -8.91);
	glRotatef(60, -1, 0, 0);
	glScalef(0.5, 0.5, 1);
	gluCylinder(obj, 0.05, 0.07, 0.29, 50, 50);
	glPopMatrix();
	glPushMatrix();
	glTranslatef(0, 2.18, -9.05);
	glRotatef(45, -1, 0, 0);
	glScalef(0.5, 0.5, 1);
	gluCylinder(obj, 0.15, 0.05, 0.25, 50, 50);
	glPopMatrix();

	glPushMatrix();
	glColor3f(0, 0, 0);
	glTranslatef(0.04, 2.18, -9.05);
	glRotatef(45, 1, 0, 0);
	glScalef(0.9, 0.5, 1.5);
	glutSolidSphere(0.04, 50, 50);
	glPopMatrix();
	glPushMatrix();
	glColor3f(0, 0, 0);
	glTranslatef(-0.04, 2.18, -9.05);
	glRotatef(45, 1, 0, 0);
	glScalef(0.9, 0.5, 1.5);
	glutSolidSphere(0.04, 50, 50);
	glPopMatrix();

	//mouth
	glPushMatrix();
	glColor3f(128.0f / 255.0f, 23.0f / 255.0f, 16.0f / 255.0f);
	glTranslatef(0, 2, -9.3);
	glScalef(1, 0.2, 1);
	glutSolidSphere(0.1, 50, 50);
	glPopMatrix();

	glPushMatrix();
	glTranslatef(0, 1.98, -9.4);
	glScalef(1, 0.2, 1);
	glutSolidSphere(0.1, 50, 50);
	glPopMatrix();

}

void RobinArms() {
	glPushMatrix();
	glColor3f(181.0f / 255.0f, 27.0f / 255.0f, 49.0f / 255.0f);
	glTranslatef(0.6, 1.2, -10);
	glRotatef(90, 1, 0, 0);
	glRotatef(50, 0, 1, 0);
	glScalef(0.3, 0.6, 1);
	gluCylinder(obj, 0.3, 0.3, 1.7, 50, 50);
	glPopMatrix();
	glPushMatrix();
	glColor3f(181.0f / 255.0f, 27.0f / 255.0f, 49.0f / 255.0f);
	glTranslatef(1.87, 0.2, -10);
	glRotatef(90, 1, 0, 0);
	glRotatef(20, 0, -1, 0);
	glScalef(0.3, 0.6, 1);
	gluCylinder(obj, 0.3, 0.2, 1.6, 50, 50);
	glPopMatrix();
	glPushMatrix();
	glColor3f(223.0f / 255.0f, 206.0f / 255.0f, 83.0f / 255.0f);
	glTranslatef(1.28, -1.2, -10);
	glScalef(0.3, 0.8, 1);
	glutSolidSphere(0.4, 50, 50);
	glPopMatrix();
}

void RobinLegs() {
	glPushMatrix();
	glColor3f(0.1234, 0.2, 0.3);
	glTranslatef(0.5, -4, -10);
	glRotatef(90, -1, 0, 0);
	gluCylinder(obj, 0.3, 0.4, 2.5, 50, 50);
	glPopMatrix();
	glPushMatrix();
	glColor3f(0, 0, 0);
	glTranslatef(0.5, -4.2, -10);
	glScalef(0.5, 0.3, 0.8);
	glutSolidCube(1.5);
	glPopMatrix();
}

void RobinBody() {
	glPushMatrix();
	glColor3f(223.0f / 255.0f, 206.0f / 255.0f, 83.0f / 255.0f);
	glTranslatef(0, 1, -10);
	glRotatef(90, -1, 0, 0);
	gluCylinder(obj, 0.2, 0.2, 1, 50, 50);
	glPopMatrix();

	glPushMatrix();
	glColor3f(181.0f / 255.0f, 27.0f / 255.0f, 49.0f / 255.0f);
	glTranslatef(0, 0, -10);
	glRotatef(90, -1, 0, 0);
	gluCylinder(obj, 1.1, 0.7, 1.22, 50, 50);
	glPopMatrix();

	glPushMatrix();
	glTranslatef(0, -0.5, -10);
	glRotatef(90, -1, 0, 0);
	gluCylinder(obj, 0.9, 1.1, 0.5, 50, 50);
	glPopMatrix();

	glPushMatrix();
	glTranslatef(0, -1.3, -10);
	glRotatef(90, -1, 0, 0);
	gluCylinder(obj, 1.2, 0.9, 0.8, 50, 50);
	glPopMatrix();

	glPushMatrix();
	glColor3f(0, 0, 0);
	glTranslatef(0, -1.9, -10);
	glRotatef(90, -1, 0, 0);
	gluCylinder(obj, 1, 1.2, 0.6, 50, 50);
	glPopMatrix();

	glPushMatrix();
	glTranslatef(0, -2.2, -10);
	glRotatef(90, -1, 0, 0);
	gluCylinder(obj, 0.2, 0.7, 0.4, 50, 50);
	glPopMatrix();

	glPushMatrix();
	glColor3f(185.0f / 255.0f, 30.0f / 255.0f, 52.0f / 255.0f);
	glTranslatef(0.44, 0.55, -9.3);
	glRotatef(28, 0, 0, 1);
	glScalef(0.67, 1.1, 1);
	glutSolidSphere(0.6, 50, 50);
	glPopMatrix();
	glPushMatrix();
	glTranslatef(-0.44, 0.55, -9.3);
	glRotatef(28, 0, 0, -1);
	glScalef(0.67, 1.1, 1);
	glutSolidSphere(0.6, 50, 50);
	glPopMatrix();
	//arms
	glPushMatrix();
	RobinArms();
	glPopMatrix();
	glPushMatrix();
	glScalef(-1, 1, 1);
	RobinArms();
	glPopMatrix();
	//legs
	glPushMatrix();
	RobinLegs();
	glPopMatrix();
	glPushMatrix();
	glScalef(-1, 1, 1);
	RobinLegs();
	glPopMatrix();
}

void Robin() {
	glPushMatrix();
	glRotatef(45, 0, 0, -1);
	glRotatef(20, 0, 1, 0);
	glTranslatef(2.15, -0.36, 0.15);
	RobinHead();
	glPopMatrix();
	glPushMatrix();
	RobinBody();
	glPopMatrix();
}


void BruceEyes() {
	//eyeball
	glPushMatrix();
	glColor3f(1, 1, 1);
	glTranslatef(0.4, 2.6, -9.3);
	glScalef(1.5, 0.4, 1);
	glutSolidSphere(0.6, 50, 50);
	glPopMatrix();
	//iris
	glPushMatrix();
	glColor3f(0, 0, 0);
	glTranslatef(0.85, 2.572, -8.93);
	glutSolidSphere(0.14, 50, 50);
	glPopMatrix();
	//eyebrow
	glPushMatrix();
	double x = 0.2;
	double z = -8.6;
	glColor3f(0, 0, 0);
	for (int i = 0; i < 14; i++)
	{
		glPushMatrix();
		if (i % 2 == 0) {
			glTranslatef(x, 3.03, z);
			glutSolidSphere(0.04, 50, 50);
			x += 0.065;
			z -= 0.045;
		}
		else {
			glTranslatef(x, 3.01, z);
			glutSolidSphere(0.04, 50, 50);
			x += 0.065;
			z -= 0.01;
		}
		glPopMatrix();
	}
	glPopMatrix();
	glPushMatrix();
	glTranslatef(0.15, 2.9, -8.5);
	glRotatef(15, 0, 1, 0);
	gluPartialDisk(obj, 0.1, 0.12, 50, 50, -40, -150);
	glPopMatrix();

	glPushMatrix();
	glTranslatef(0.8, 2.25, -9.05);
	glScalef(1.2, 0.6, 1);
	glRotatef(40, 1, 1, 0);
	gluPartialDisk(obj, 0.1, 0.12, 50, 50, 90, 180);
	glPopMatrix();

}

void BruceHead() {
	glPushMatrix();
	double a[] = { 0,-1,0,3.2 };
	glEnable(GL_CLIP_PLANE0);
	glClipPlane(GL_CLIP_PLANE0, a);
	glColor3f(0.9019, 0.7686, 0.4745);
	glTranslatef(0, 3, -10);
	glScalef(0.9, 1.2, 1);
	glutSolidSphere(1.4, 50, 50);
	glDisable(GL_CLIP_PLANE0);
	glPopMatrix();
	//nose
	glPushMatrix();
	glColor3f(0.9819, 0.7686, 0.4745);
	glTranslatef(0, 2, -8.7);
	glScalef(0.8, 1.1, 1);
	glRotatef(90, -1, 0, 0);
	glutSolidCone(0.3, 0.8, 50, 50);
	glPopMatrix();

	//mouth
	glPushMatrix();
	glColor3f(0, 0, 0);
	glTranslatef(0, 1.6, -9.18);
	glScalef(1.5, 0.4, 2);
	glRotatef(8, 1, 0, 0);
	gluPartialDisk(obj, 0.15, 0.3, 50, 50, 60, -120);
	glPopMatrix();
	//Eyes
	glPushMatrix();
	BruceEyes();
	glPopMatrix();
	glPushMatrix();
	glScalef(-1, 1, 1);
	BruceEyes();
	glPopMatrix();
}

void BruceArms() {
	glPushMatrix();
	glColor3f(0.9019, 0.7686, 0.4745);
	glTranslatef(0.6, 0.5, -10);
	glRotatef(90, 1, 0, 0);
	glRotatef(50, 0, 1, 0);
	glScalef(0.3, 0.6, 1);
	gluCylinder(obj, 0.4, 0.4, 1.7, 50, 50);
	glPopMatrix();
	glPushMatrix();
	glColor3f(0.9019, 0.7686, 0.4745);
	glTranslatef(1.87, -0.5, -10);
	glRotatef(90, 1, 0, 0);
	glRotatef(7, 0, -1, 0);
	glScalef(0.3, 0.6, 1);
	gluCylinder(obj, 0.4, 0.3, 1.6, 50, 50);
	glPopMatrix();
	glPushMatrix();
	glColor3f(0.9019, 0.7686, 0.4745);
	glTranslatef(1.67, -2.3, -10);
	glScalef(0.5, 0.8, 1);
	glutSolidSphere(0.4, 50, 50);
	glPopMatrix();
}

void BruceLegs() {
	glPushMatrix();
	glColor3f(0.9019, 0.7686, 0.4745);
	glTranslatef(0.5, -5, -10);
	glRotatef(90, -1, 0, 0);
	gluCylinder(obj, 0.2, 0.2, 3, 50, 50);
	glPopMatrix();
	glPushMatrix();
	glColor3f(0.9019, 0.7686, 0.4745);
	glTranslatef(0.5, -5.2, -10);
	glScalef(0.4, 0.4, 0.8);
	glutSolidCube(1.5);
	glPopMatrix();
}

void BruceBody() {
	glPushMatrix();
	glColor3f(0.9019, 0.7686, 0.4745);
	glTranslatef(0, 0.5, -10);
	glRotatef(90, -1, 0, 0);
	gluCylinder(obj, 0.3, 0.3, 2.5, 50, 50);
	glPopMatrix();

	glPushMatrix();
	glColor3f(0.9019, 0.7686, 0.4745);
	glTranslatef(0.5, 0.3, -10);
	glRotatef(90, 0, -1, 0);
	gluCylinder(obj, 0.3, 0.3, 1, 50, 50);
	glPopMatrix();

	glPushMatrix();
	glColor3f(0.56467, 0.74906, 0.03529);
	glTranslatef(0.63, 0.15, -10);
	glScalef(0.4, 1, 1);
	glutSolidSphere(0.5, 50, 50);
	glPopMatrix();

	glPushMatrix();
	glColor3f(0.56467, 0.74906, 0.03529);
	glTranslatef(-0.63, 0.15, -10);
	glScalef(0.4, 1, 1);
	glutSolidSphere(0.5, 50, 50);
	glPopMatrix();

	glPushMatrix();
	glColor3f(0.56467, 0.74906, 0.03529);
	glTranslatef(0, -1.8, -10);
	glRotatef(90, -1, 0, 0);
	glScalef(0.77, 0.4, 1);
	gluCylinder(obj, 2, 0.97, 2, 50, 50);
	glPopMatrix();

	glPushMatrix();
	glColor3f(0, 0, 0);
	glTranslatef(0, -2.44, -10);
	glRotatef(90, -1, 0, 0);
	glScalef(0.77, 0.4, 1);
	gluCylinder(obj, 1.5, 2, 0.65, 50, 50);
	glPopMatrix();

	//Arms
	glPushMatrix();
	BruceArms();
	glPopMatrix();
	glPushMatrix();
	glScalef(-1, 1, 1);
	BruceArms();
	glPopMatrix();

	//Legs
	glPushMatrix();
	BruceLegs();
	glPopMatrix();
	glPushMatrix();
	glScalef(-1, 1, 1);
	BruceLegs();
	glPopMatrix();
}

void Bruce() {
	glPushMatrix();
	BruceHead();
	glPopMatrix();
	glPushMatrix();
	BruceBody();
	glPopMatrix();
}


void MrRedFaceLegs() {
	glPushMatrix();
	glColor3f(0, 0, 0);
	glTranslatef(2, -7, -10);
	glRotatef(90, -1, 0, 0);
	gluCylinder(obj, 0.5, 0.5, 5, 50, 50);
	glPopMatrix();
}

void MrRedFaceArms() {
	glPushMatrix();
	glColor3f(0, 0, 0);
	glTranslatef(1.15, 1.2, -10);
	glRotatef(90, 1, 0, 0);
	glRotatef(35, 0, 1, 0);
	glScalef(0.5, 1, 1);
	gluCylinder(obj, 0.8, 0.8, 7, 50, 50);
	glPopMatrix();
	glPushMatrix();
	glColor3f(0, 0, 0);
	glTranslatef(5.5, -5, -10);
	glScalef(0.8, 0.8, 1);
	glutSolidSphere(1, 50, 50);
	glPopMatrix();
	glPushMatrix();
	glColor3f(0, 0, 0);
	glTranslatef(-1.15, 1.2, -10);
	glRotatef(90, 1, 0, 0);
	glRotatef(45, 0, -1, 0);
	glScalef(0.5, 1, 1);
	gluCylinder(obj, 0.8, 0.8, 4, 50, 50);
	glPopMatrix();
	glPushMatrix();
	glColor3f(0, 0, 0);
	glTranslatef(-3.7, -1.5, -10);
	glRotatef(90, -1, 0, 0);
	glRotatef(45, 0, -1, 0);
	glScalef(0.5, 1, 1);
	gluCylinder(obj, 0.8, 0.8, 4, 50, 50);
	glPopMatrix();
	glPushMatrix();
	glTranslatef(-6.3, 1.5, -7);
	glScalef(0.2, 0.2, 0.2);
	Ron();
	glPopMatrix();
}

void MrRedFaceBody() {
	glPushMatrix();
	glTranslatef(0, -2.7, -10);
	glRotatef(90, -1, 0, 0);
	glScalef(0.7, 1, 1);
	gluCylinder(obj, 4, 2, 4, 50, 50);
	glPopMatrix();
	//arms
	glPushMatrix();
	MrRedFaceArms();
	glPopMatrix();
	//legs
	glPushMatrix();
	MrRedFaceLegs();
	glPopMatrix();
	glPushMatrix();
	glScalef(-1, 1, 1);
	MrRedFaceLegs();
	glPopMatrix();
}

void MrRedFaceTeeth() {
	glColor3f(0, 0, 0);
	for (int i = -5; i <= 5; i++) {
		glPushMatrix();
		glTranslatef(i * 0.13, 1.7, -9);
		glScalef(0.1, 0.2, 0.1);
		glRotatef(90, 1, 1, 0);
		glutSolidCube(1);
		glPopMatrix();
	}
}

void MrRedFaceEyes() {
	glPushMatrix();
	glColor3f(1, 1, 1);
	glTranslatef(0.8, 3, -8.9);
	glutSolidSphere(0.5, 50, 50);
	glPopMatrix();
	glPushMatrix();
	glColor3f(0, 0, 0);
	glTranslatef(0.8, 2.9, -8.6);
	glScalef(0.3, 1.3, 1);
	glutSolidSphere(0.3, 50, 50);
	glPopMatrix();
}

void MrRedFaceHead() {
	glPushMatrix();
	glColor3f(0.4823, 0.1294, 0.1294);
	glTranslatef(0, 3, -10);
	glScalef(1.3, 1.5, 1);
	glutSolidSphere(1.3, 50, 50);
	glPopMatrix();
	//eyes
	glPushMatrix();
	MrRedFaceEyes();
	glPopMatrix();
	glPushMatrix();
	glScalef(-1, 1, 1);
	MrRedFaceEyes();
	glPopMatrix();
	//teeth
	glPushMatrix();
	MrRedFaceTeeth();
	glPopMatrix();
}

void MrRedFace() {
	glPushMatrix();
	MrRedFaceHead();
	glPopMatrix();
	glPushMatrix();
	MrRedFaceBody();
	glPopMatrix();


}

void Windows() {
	glPushMatrix();
	glColor4f(0.4, 0.4, 1.0, 0.2);
	glBegin(GL_QUADS);
	glVertex3f(-300, 0, -92);
	glVertex3f(-300, 15, -92);
	glVertex3f(-300, 15, -70);
	glVertex3f(-300, 0, -70);
	glEnd();
	glPopMatrix();

	glPushMatrix();
	glColor3f(0.9, 0.9, 0.9);
	glTranslatef(-300, 0, -81);
	glScalef(1, 0.5, 22);
	glutSolidCube(1);
	glPopMatrix();

	glPushMatrix();
	glColor3f(0.9, 0.9, 0.9);
	glTranslatef(-300, 7.3, -70);
	glRotatef(90, 1, 0, 0);
	glScalef(1, 0.5, 15);
	glutSolidCube(1);
	glPopMatrix();

	glPushMatrix();
	glColor3f(0.9, 0.9, 0.9);
	glTranslatef(-300, 7.3, -92);
	glRotatef(90, 1, 0, 0);
	glScalef(1, 0.5, 15);
	glutSolidCube(1);
	glPopMatrix();


	glPushMatrix();
	glColor3f(0.9, 0.9, 0.9);
	glTranslatef(-300, 14.6, -81);
	glScalef(1, 0.5, 22);
	glutSolidCube(1);
	glPopMatrix();


	glPushMatrix();
	glColor3f(0.9, 0.9, 0.9);
	glTranslatef(-300, 7.3, -81);
	glRotatef(90, 1, 0, 0);
	glScalef(1, 0.5, 14);
	glutSolidCube(1);
	glPopMatrix();


	glPushMatrix();
	glColor3f(0, 0, 0);
	glTranslatef(-300, 7.3, -92);
	glRotatef(90, 1, 0, 0);
	glScalef(1, 0.5, 3);
	glutSolidCube(1);
	glPopMatrix();



	glPushMatrix();
	glColor3f(0, 0, 0);
	glTranslatef(-300, 7.3, -70);
	glRotatef(90, 1, 0, 0);
	glScalef(1, 0.5, 3);
	glutSolidCube(1);
	glPopMatrix();



	glPushMatrix();
	glColor4f(0.4, 0.4, 1.0, 0.2);
	glBegin(GL_QUADS);
	glVertex3f(-300, 0, -40);
	glVertex3f(-300, 15, -40);
	glVertex3f(-300, 15, -8);
	glVertex3f(-300, 0, -8);
	glEnd();
	glPopMatrix();
	glPopMatrix();

	glPushMatrix();
	glColor3f(0.9, 0.9, 0.9);
	glTranslatef(-300, 0, -24);
	glScalef(1, 0.5, 32);
	glutSolidCube(1);
	glPopMatrix();



	glPushMatrix();
	glColor3f(0.9, 0.9, 0.9);
	glTranslatef(-300, 7.3, -40);
	glRotatef(90, 1, 0, 0);
	glScalef(1, 0.5, 15);
	glutSolidCube(1);
	glPopMatrix();



	glPushMatrix();
	glColor3f(0.9, 0.9, 0.9);
	glTranslatef(-300, 7.3, -8);
	glRotatef(90, 1, 0, 0);
	glScalef(1, 0.5, 15);
	glutSolidCube(1);
	glPopMatrix();



	glPushMatrix();
	glColor3f(0.9, 0.9, 0.9);
	glTranslatef(-300, 15, -24);
	glScalef(1, 0.5, 32);
	glutSolidCube(1);
	glPopMatrix();


	glPushMatrix();
	glColor3f(0.9, 0.9, 0.9);
	glTranslatef(-300, 7.3, -24);
	glRotatef(90, 1, 0, 0);
	glScalef(1, 0.5, 15);
	glutSolidCube(1);
	glPopMatrix();

	glPushMatrix();
	glColor3f(0, 0, 0);
	glTranslatef(-300, 7.3, -40);
	glRotatef(90, 1, 0, 0);
	glScalef(1, 0.5, 3);
	glutSolidCube(1);
	glPopMatrix();



	glPushMatrix();
	glColor3f(0, 0, 0);
	glTranslatef(-300, 7.3, -8);
	glRotatef(90, 1, 0, 0);
	glScalef(1, 0.5, 3);
	glutSolidCube(1);
	glPopMatrix();

}
void Walls() {
	//livingroom right
	glPushMatrix();
	glColor3f(0.87f, 0.79f, 0.68f);
	//glColor3f(0.72f, 0.65f, 0.55f);
	glBegin(GL_QUADS);
	glVertex3f(-100, -15, -57);
	glVertex3f(-100, 30, -57);
	glVertex3f(-40, 30, -57);
	glVertex3f(-40, -15, -57);
	glEnd();
	glPopMatrix();
	//kitchen right
	glPushMatrix();
	glBegin(GL_QUADS);
	glVertex3f(-100, -15, -107);
	glVertex3f(-100, 30, -107);
	glVertex3f(-100, 30, -57);
	glVertex3f(-100, -15, -57);
	glEnd();
	glPopMatrix();
	//kitchen and bedroom shared wall 
	glPushMatrix();
	glBegin(GL_QUADS);
	glVertex3f(-300, -15, -107);
	glVertex3f(-300, 30, -107);
	glVertex3f(-100, 30, -107);
	glVertex3f(-100, -15, -107);
	glEnd();
	glPopMatrix();

}
void Floor_Ceiling() {
	//livingroom floor
	glPushMatrix();
	//glColor3f(0.72f, 0.65f, 0.55f);
	glBegin(GL_QUADS);
	glVertex3f(-40, -15, -57);
	glVertex3f(-100, -15, -57);
	glVertex3f(-100, -15, 57);
	glVertex3f(-40, -15, 57);
	glEnd();
	glPopMatrix();
	//rest of floor
	glPushMatrix();
	//glColor3f(0.72f, 0.65f, 0.55f);
	glBegin(GL_QUADS);
	glVertex3f(-100, -15, -107);
	glVertex3f(-300, -15, -107);
	glVertex3f(-300, -15, 7);
	glVertex3f(-100, -15, 7);
	glEnd();
	glPopMatrix();
}

void Chair() {
	glPushMatrix();
	glPushMatrix();
	glColor3f(0.0705f, 0.1137f, 0.2745f);
	glTranslatef(-94, -12.5, 30);
	glScalef(0.98, 0.4, 1.2);
	glutSolidCube(10);
	glPopMatrix();

	glPushMatrix();
	glColor3f(0.0705f, 0.1137f, 0.2745f);
	glTranslatef(-94, -10, 24);
	glScalef(1, 0.9, 0.1);
	glutSolidCube(10);
	glPopMatrix();

	glPushMatrix();
	glTranslatef(0, 0, 12);
	glColor3f(0.0705f, 0.1137f, 0.2745f);
	glTranslatef(-94, -10, 24);
	glScalef(1, 0.9, 0.1);
	glutSolidCube(10);
	glPopMatrix();

	glPushMatrix();
	glColor3f(0.0705f, 0.1137f, 0.2745f);
	glTranslatef(-99, -4.8, 30);
	glScalef(0.1, 1.8, 1.1);
	glutSolidCube(10);
	glPopMatrix();
	glPushMatrix();
	glColor3f(1, 0, 0);

	double a[] = { 1,0,0,99 };
	glEnable(GL_CLIP_PLANE0);
	glClipPlane(GL_CLIP_PLANE0, a);
	glColor3f(0.6549f, 0.6705f, 0.7254f);
	glTranslatef(-98, -3, 30);
	glScalef(1.1, 1.8, 1.3);
	glutSolidSphere(4, 50, 50);
	glDisable(GL_CLIP_PLANE0);
	glPopMatrix();

	glPushMatrix();
	glColor3f(0.6549f, 0.6705f, 0.7254f);
	glTranslatef(-94, -9.5, 30);
	glScalef(0.98, 0.2, 1.1);
	glutSolidCube(10);
	glPopMatrix();

	glPushMatrix();
	glTranslatef(-99, -6, 24);
	glRotatef(90, 0, 1, 0);
	glColor3f(0.0705f, 0.1137f, 0.2745f);
	gluCylinder(obj, 1, 1, 10, 50, 50);
	glPopMatrix();

	glPushMatrix();
	glTranslatef(0, 0, 12);
	glTranslatef(-99, -6, 24);
	glRotatef(90, 0, 1, 0);
	glColor3f(0.0705f, 0.1137f, 0.2745f);
	gluCylinder(obj, 1, 1, 10, 50, 50);
	glPopMatrix();

	glPopMatrix();
}
void Sofa() {
	glPushMatrix();
	glTranslatef(94, 0, -30);
	glRotatef(90, 0, 1, 0);
	glTranslatef(13, 0, -194);
	glPushMatrix();
	glColor3f(0.0705f, 0.1137f, 0.2745f);
	glTranslatef(-94, -12.5, 30);
	glScalef(0.98, 0.4, 2.4);
	glutSolidCube(10);
	glPopMatrix();

	glPushMatrix();
	glColor3f(0.6549f, 0.6705f, 0.7254f);
	glTranslatef(-94, -9.5, 30);
	glScalef(0.98, 0.2, 2.2);
	glutSolidCube(10);
	glPopMatrix();

	glPushMatrix();
	glColor3f(0.0705f, 0.1137f, 0.2745f);
	glTranslatef(-94, -10, 17.6);
	glScalef(1, 0.9, 0.1);
	glutSolidCube(10);
	glPopMatrix();

	glPushMatrix();
	glTranslatef(0, 0, 24);
	glColor3f(0.0705f, 0.1137f, 0.2745f);
	glTranslatef(-94, -10, 17.6);
	glScalef(1, 0.9, 0.1);
	glutSolidCube(10);
	glPopMatrix();

	glPushMatrix();
	glColor3f(0.0705f, 0.1137f, 0.2745f);
	glTranslatef(-99, -4.8, 30);
	glScalef(0.1, 1.8, 2.4);
	glutSolidCube(10);
	glPopMatrix();
	glPushMatrix();
	glColor3f(0.6549f, 0.6705f, 0.7254f);
	double a[] = { 1,0,0,99 };
	glEnable(GL_CLIP_PLANE0);
	glClipPlane(GL_CLIP_PLANE0, a);
	glTranslatef(-98, -3, 30);
	glScalef(1.1, 1.8, 2.8);
	glutSolidSphere(4, 50, 50);
	glDisable(GL_CLIP_PLANE0);
	glPopMatrix();



	glPushMatrix();
	glTranslatef(-99, -6, 17.6);
	glRotatef(90, 0, 1, 0);
	glColor3f(0.0705f, 0.1137f, 0.2745f);
	gluCylinder(obj, 1, 1, 10, 50, 50);
	glPopMatrix();

	glPushMatrix();
	glTranslatef(0, 0, 24);
	glTranslatef(-99, -6, 17.6);
	glRotatef(90, 0, 1, 0);
	glColor3f(0.0705f, 0.1137f, 0.2745f);
	gluCylinder(obj, 1, 1, 10, 50, 50);
	glPopMatrix();

	glPopMatrix();
}
void Drawer()
{
	glPushMatrix();
	glColor3f(0.55f, 0.27f, 0.07f);
	//glColor3f(146.0f / 255.0f, 68.0f / 255.0f, 12.0f / 255.0f);
	glTranslatef(-70, -8.3, -52.5);
	glScalef(1.5, 1.3, 0.8);
	glutSolidCube(10);
	glPopMatrix();
	glPushMatrix();
	//glColor3f(0.30f, 0.15f, 0.04f);
	glColor3f(0.40f, 0.20f, 0.05f);
	glBegin(GL_QUADS);
	glVertex3f(-63.2, -14.2, -48.45);
	glVertex3f(-63.2, -11.2, -48.45);
	glVertex3f(-76.7, -11.2, -48.45);
	glVertex3f(-76.7, -14.2, -48.45);
	glEnd();
	glPopMatrix();
	glPushMatrix();
	glColor3f(0.40f, 0.20f, 0.05f);
	glTranslatef(0, 3.5, 0);
	glBegin(GL_QUADS);
	glVertex3f(-63.2, -14.2, -48.45);
	glVertex3f(-63.2, -11.2, -48.45);
	glVertex3f(-76.7, -11.2, -48.45);
	glVertex3f(-76.7, -14.2, -48.45);
	glEnd();
	glPopMatrix();
	glPushMatrix();
	glColor3f(0.40f, 0.20f, 0.05f);
	glTranslatef(-32.9, 13.5, 0);
	glScalef(0.48, 1.45, 1);
	glBegin(GL_QUADS);
	glVertex3f(-63.2, -14.2, -48.45);
	glVertex3f(-63.2, -11.2, -48.45);
	glVertex3f(-76.7, -11.2, -48.45);
	glVertex3f(-76.7, -14.2, -48.45);
	glEnd();
	glPopMatrix();
	glPushMatrix();
	glColor3f(0.40f, 0.20f, 0.05f);
	glTranslatef(-39.8, 13.5, 0);
	glScalef(0.48, 1.45, 1);
	glBegin(GL_QUADS);
	glVertex3f(-63.2, -14.2, -48.45);
	glVertex3f(-63.2, -11.2, -48.45);
	glVertex3f(-76.7, -11.2, -48.45);
	glVertex3f(-76.7, -14.2, -48.45);
	glEnd();
	glPopMatrix();
	glPushMatrix();
	glColor3f(0.72f, 0.53f, 0.04f);  // RGB(184, 135, 10)
	glTranslatef(-69.95, -11.5, -48.7);
	glutSolidSphere(0.3, 50, 50);
	glPopMatrix();
	glPushMatrix();
	glTranslatef(0, 3.5, 0);
	glColor3f(0.72f, 0.53f, 0.04f);  // RGB(184, 135, 10)
	glTranslatef(-69.95, -11.5, -48.7);
	glutSolidSphere(0.3, 50, 50);
	glPopMatrix();
	glPushMatrix();
	glTranslatef(1, 6.5, 0);
	glColor3f(0.72f, 0.53f, 0.04f);  // RGB(184, 135, 10)
	glTranslatef(-69.95, -11.5, -48.7);
	glutSolidSphere(0.3, 50, 50);
	glPopMatrix();
	glPushMatrix();
	glTranslatef(-1, 6.5, 0);
	glColor3f(0.72f, 0.53f, 0.04f);  // RGB(184, 135, 10)
	glTranslatef(-69.95, -11.5, -48.7);
	glutSolidSphere(0.3, 50, 50);
	glPopMatrix();

}
void Table() {
	glPushMatrix();
	glColor3f(0.55f, 0.27f, 0.07f);
	glTranslatef(-71, -10, 30);
	glScalef(2.2, 0.25, 1);
	glutSolidSphere(5, 50, 50);
	glPopMatrix();

	glPushMatrix();
	glTranslatef(-79, -10, 27);
	glRotatef(90, 1, 0, 0);
	gluCylinder(obj, 0.4, 0.4, 5, 50, 50);
	glPopMatrix();

	glPushMatrix();
	glTranslatef(-79, -10, 33);
	glRotatef(90, 1, 0, 0);
	gluCylinder(obj, 0.4, 0.4, 5, 50, 50);
	glPopMatrix();

	glPushMatrix();
	glTranslatef(-63, -10, 33);
	glRotatef(90, 1, 0, 0);
	gluCylinder(obj, 0.4, 0.4, 5, 50, 50);
	glPopMatrix();

	glPushMatrix();
	glTranslatef(-63, -10, 27);
	glRotatef(90, 1, 0, 0);
	gluCylinder(obj, 0.4, 0.4, 5, 50, 50);
	glPopMatrix();

}
void Tv() {
	glPushMatrix();
	glColor3f(0, 0, 0);
	glTranslatef(-70, -1.8, -52);
	glRotatef(90, -1, 0, 0);
	glutSolidCone(2, 2, 50, 50);
	glPopMatrix();

	glPushMatrix();
	glColor3f(0, 0, 0);
	glTranslatef(-70, 4.7, -52.5);
	glScalef(2, 1, 0.1);
	glutSolidCube(10);
	glPopMatrix();

	glPushMatrix();
	glColor3f(1, 0, 0);
	glTranslatef(-70, 0.2, -52);
	glScalef(0.1, 0.1, 0.1);
	glutSolidCube(7);
	glPopMatrix();

}
void LivingRoom() {
	glPushMatrix();
	Chair();
	glPopMatrix();

	glPushMatrix();
	glTranslatef(94, 0, -30);
	glRotatef(180, 0, 1, 0);
	glTranslatef(234, 0, -90);
	Chair();
	glPopMatrix();

	glPushMatrix();
	Sofa();
	glPopMatrix();

	glPushMatrix();
	Drawer();
	glPopMatrix();

	glPushMatrix();
	Table();
	glPopMatrix();

	glPushMatrix();
	Tv();
	glPopMatrix();
}

void Fridge() {
	glPushMatrix();
	glColor3f(0.7725f, 0.7725f, 0.7882f);
	glTranslatef(-113, -1.5, -100);
	glScalef(0.8, 1.3, 0.6);
	glutSolidCube(20);
	glPopMatrix();
	glPushMatrix();
	glColor3f(0, 0, 0);
	glTranslatef(-113, 0.5, -100);
	glScalef(0.8, 0.05, 0.6);
	glutSolidCube(20);
	glPopMatrix();
	glPushMatrix();
	glColor3f(0, 0, 0);
	glTranslatef(-120, 6, -94);
	glScalef(0.5, 1.7, 1);
	glutSolidCube(1);
	glPopMatrix();
	glPushMatrix();
	glTranslatef(0, -8, 0);
	glColor3f(0, 0, 0);
	glTranslatef(-120, 6, -94);
	glScalef(0.5, 2, 1);
	glutSolidCube(1);
	glPopMatrix();

}
void Table2() {
	glPushMatrix();
	glColor3f(0.55f, 0.27f, 0.07f);
	glTranslatef(-182.4, -7, -70);
	glScalef(3.5, 0.2, 2);
	glutSolidCube(10);
	glPopMatrix();

	glPushMatrix();
	glTranslatef(-198, -7, -79);
	glRotatef(90, 1, 0, 0);
	gluCylinder(obj, 0.4, 0.4, 8, 50, 50);
	glPopMatrix();

	glPushMatrix();
	glTranslatef(-166.8, -7, -79);
	glRotatef(90, 1, 0, 0);
	gluCylinder(obj, 0.4, 0.4, 8, 50, 50);
	glPopMatrix();

	glPushMatrix();
	glTranslatef(-198, -7, -61);
	glRotatef(90, 1, 0, 0);
	gluCylinder(obj, 0.4, 0.4, 8, 50, 50);
	glPopMatrix();

	glPushMatrix();
	glTranslatef(-166.8, -7, -61);
	glRotatef(90, 1, 0, 0);
	gluCylinder(obj, 0.4, 0.4, 8, 50, 50);
	glPopMatrix();



}
void TableObjects() {
	glPushMatrix();
	glColor3f(0.1372, 0.3137, 0.2705);
	glTranslatef(-166.8, -4, -61);
	glRotatef(90, 1, 0, 0);
	gluCylinder(obj, 0.6, 0.6, 4, 20, 20);
	glPopMatrix();


	glPushMatrix();
	glColor3f(0.1372, 0.3137, 0.2705);
	glTranslatef(-166.8, -2, -61);
	glRotatef(90, 1, 0, 0);
	gluCylinder(obj, 0.2, 0.5, 2, 20, 20);
	glPopMatrix();

	glPushMatrix();
	glColor3f(0.5882, 0.4137, 0.3705);
	glTranslatef(-166.8, -1.6, -61);
	glRotatef(90, 1, 0, 0);
	gluCylinder(obj, 0.2, 0.1, 0.5, 20, 20);
	glPopMatrix();


	glPushMatrix();
	glColor3f(1, 1, 1);
	glTranslatef(-166.8, -6, -65);
	glScalef(1, 0.1, 1);
	glutSolidSphere(0.79, 20, 20);
	glPopMatrix();


	glPushMatrix();
	glColor3f(0, 0, 0);
	glTranslatef(-166.8, -5.5, -65);
	glRotatef(90, 1, 0, 0);
	gluCylinder(obj, 0.8, 0.8, 0.5, 20, 20);
	glPopMatrix();

	glPushMatrix();
	glColor3f(1, 1, 1);
	glTranslatef(-166.8, -5.3, -65);
	glRotatef(90, 1, 1, 1);
	gluCylinder(obj, 0.1, 0.1, 1.5, 20, 20);
	glPopMatrix();


	glPushMatrix();
	glColor3f(1, 0, 0);
	glTranslatef(-166.8, -5.3, -65);
	glRotatef(90, 1, 1, 1);
	glScalef(1, 1, -1);
	gluCylinder(obj, 0.13, 0.13, 0.3, 20, 20);
	glPopMatrix();



}
void Sink() {
	glPushMatrix();
	glColor3f(0.5, 0.5, 0.5);
	glTranslatef(-184.9, -7.4, -100.9);
	glScalef(2, 1, 0.8);
	glutSolidCube(15);
	glPopMatrix();

	glPushMatrix();
	glTranslatef(45, 0, 0);
	glPushMatrix();
	glColor3f(0.5, 0.5, 0.5);
	glTranslatef(-184.9, -7.4, -100.9);
	glScalef(2, 1, 0.8);
	glutSolidCube(15);
	glPopMatrix();
	glPopMatrix();

	glPushMatrix();
	glColor3f(0.7, 0.7, 0.7);
	glTranslatef(-169.8, -7.1, -100.9);
	glScalef(0.05, 0.9, 0.75);
	glutSolidCube(15);
	glPopMatrix();

	glPushMatrix();
	glColor3f(0.7, 0.7, 0.7);
	glTranslatef(-155, -7.1, -100.9);
	glScalef(0.05, 0.9, 0.75);
	glutSolidCube(15);
	glPopMatrix();

	glPushMatrix();
	glColor3f(0, 0, 0);
	glTranslatef(-162.3, -7.1, -106.5);
	glScalef(0.95, 0.9, 0.05);
	glutSolidCube(15);
	glPopMatrix();

	glPushMatrix();
	glColor3f(0.5, 0.5, 0.5);
	glTranslatef(-162.4, -7.6, -95.2);
	glScalef(1, 0.97, 0.05);
	glutSolidCube(15);
	glPopMatrix();

	//washing machine
	glPushMatrix();
	glTranslatef(52, 0, 0);
	glPushMatrix();
	glColor3f(1, 1, 1);
	glTranslatef(-184.9, -7.4, -100);
	glScalef(1, 0.9, 0.8);
	glutSolidCube(15);
	glPopMatrix();
	glPopMatrix();

	glPushMatrix();
	glTranslatef(52, 0, 0);
	glPushMatrix();
	glColor3f(0.5, 0.5, 1);
	glTranslatef(-184.9, -7.4, -94);
	glScalef(5, 5, 1);
	glutSolidSphere(1, 50, 50);
	glPopMatrix();
	glPopMatrix();

	glPushMatrix();
	glTranslatef(52, 0, 0);
	glPushMatrix();
	glColor3f(0, 0, 0);
	glTranslatef(-184.9, -1.5, -94);
	glScalef(1.2, 1.2, 1);
	glutSolidSphere(0.5, 50, 50);
	glPopMatrix();
	glPopMatrix();

	glPushMatrix();
	double p = 56;
	for (int i = 1;i <= 4;i++) {
		glPushMatrix();
		glTranslatef(p, 0, 0);
		glPushMatrix();
		glColor3f(0, 0, 0);
		glTranslatef(-184.9, -1.3, -94);
		glutSolidSphere(0.3, 50, 50);
		glPopMatrix();
		p += 1;
		glPopMatrix();
	}
	glPopMatrix();

	glPushMatrix();
	glTranslatef(48, 0, 0);
	glPushMatrix();
	glColor3f(1, 0, 0);
	glTranslatef(-184.9, -1.3, -94);
	glutSolidSphere(0.5, 50, 50);
	glPopMatrix();
	glPopMatrix();

	glPushMatrix();
	glTranslatef(46, 0, 0);
	glPushMatrix();
	glColor3f(0, 1, 0);
	glTranslatef(-184.9, -1.3, -94);
	glutSolidSphere(0.5, 50, 50);
	glPopMatrix();
	glPopMatrix();

	glPushMatrix();
	glTranslatef(56, 0, 0);
	glPushMatrix();
	glColor3f(0, 0, 0);
	glTranslatef(-184.9, -7.2, -93.2);
	glScalef(0.2, 1.2, 0.3);
	glutSolidCube(2);
	glPopMatrix();
	glPopMatrix();




	glPushMatrix();
	glTranslatef(25, 0, 0);
	glPushMatrix();
	glColor3f(0, 0, 0);
	glTranslatef(-184.9, 3, -106.6);
	glScalef(1.2, 0.7, 0.8);
	glutSolidSphere(0.5, 50, 50);
	glPopMatrix();
	glPopMatrix();


	glPushMatrix();
	glTranslatef(25, 0, 0);
	glPushMatrix();
	glColor3f(0, 0, 1);
	glTranslatef(-184.9, 3, -106.3);
	glScalef(1.2, 0.7, 0.8);
	glutSolidSphere(0.3, 50, 50);
	glPopMatrix();
	glPopMatrix();

	glPushMatrix();
	glTranslatef(20, 0, 0);
	glPushMatrix();
	glColor3f(0, 0, 0);
	glTranslatef(-184.9, 3, -106.6);
	glScalef(1.2, 0.7, 0.8);
	glutSolidSphere(0.5, 50, 50);
	glPopMatrix();
	glPopMatrix();



	glPushMatrix();
	glTranslatef(20, 0, 0);
	glPushMatrix();
	glColor3f(1, 0, 0);
	glTranslatef(-184.9, 3, -106.3);
	glScalef(1.2, 0.7, 0.8);
	glutSolidSphere(0.3, 50, 50);
	glPopMatrix();
	glPopMatrix();



	glPushMatrix();
	glTranslatef(22.5, 0, 0);
	glPushMatrix();
	glColor3f(0, 0, 0);
	glTranslatef(-184.9, 5, -107);
	glScalef(1.2, 1.2, 1);
	gluCylinder(obj, 0.5, 0.5, 4, 20, 20);
	glPopMatrix();
	glPopMatrix();


	glPushMatrix();
	glTranslatef(22.5, 0, 0);
	glPushMatrix();
	glColor3f(0, 0, 0);
	glTranslatef(-184.9, 5.5, -103);
	glScalef(1.2, 1.2, 1);
	glRotatef(90, 1, 0, 0);
	gluCylinder(obj, 0.5, 0.5, 1.5, 20, 20);
	glPopMatrix();
	glPopMatrix();



	glPushMatrix();
	glTranslatef(22.5, 0, 0);
	glPushMatrix();
	glColor4f(0, 1, 1, 0.7);
	glTranslatef(-184.9, 5, -103);
	glScalef(1.2, 1.2, 1);
	glRotatef(90, 1, 0, 0);
	gluCylinder(obj, 0.3, 0.3, 8, 20, 20);
	glPopMatrix();
	glPopMatrix();




	glPushMatrix();
	glTranslatef(0, 0, 0);
	glPushMatrix();
	glColor3f(0, 0, 0);
	glTranslatef(-184.9, -7.4, -100);
	glScalef(1, 0.9, 0.8);
	glutSolidCube(15);
	glPopMatrix();
	glPopMatrix();


	glPushMatrix();
	glTranslatef(0, 0, 0);
	glPushMatrix();
	glColor3f(0.5, 0.5, 0.5);
	glTranslatef(-184.9, -7.4, -97.5);
	glScalef(1, 0.9, 0.8);
	glutSolidCube(10);
	glPopMatrix();
	glPopMatrix();

	glPushMatrix();
	p = -1.5;
	for (int i = 1;i <= 4;i++) {
		glPushMatrix();
		glTranslatef(p, 0, 0);
		glPushMatrix();
		glColor3f(0.3, 0.3, 0.3);
		glTranslatef(-184.9, -1, -94);
		glutSolidSphere(0.3, 50, 50);
		glPopMatrix();
		p += 1;
		glPopMatrix();
	}
	glPopMatrix();



	glPushMatrix();
	glTranslatef(0, 0, 0);
	glPushMatrix();
	glColor3f(0.5, 0.5, 0.5);
	glTranslatef(-184.9, -1.98, -94);
	glScalef(1.2, 1.2, 1);
	glutSolidSphere(0.5, 50, 50);
	glPopMatrix();
	glPopMatrix();




	glPushMatrix();
	glTranslatef(0, 0, 0);
	glPushMatrix();
	glColor3f(0, 0, 0);
	glTranslatef(-184.7, -4, -93);
	glScalef(4, 0.2, 0.3);
	glutSolidCube(2);
	glPopMatrix();
	glPopMatrix();




	glPushMatrix();
	glTranslatef(0, 0, 0);
	glPushMatrix();
	glColor3f(0, 0, 0);
	glTranslatef(-184.7, 0, -100.5);
	glScalef(2, 0.2, 0.6);
	glutSolidCube(13);
	glPopMatrix();
	glPopMatrix();


	glPushMatrix();
	p = -2.8;
	for (int i = 1;i <= 4;i++) {
		glPushMatrix();
		glTranslatef(p, 0, 0);
		glPushMatrix();
		glColor3f(0.3, 0.3, 0.3);
		glTranslatef(-184.9, 1, -96.5);
		glutSolidSphere(0.4, 50, 50);
		glPopMatrix();
		p += 2;
		glPopMatrix();
	}
	glPopMatrix();




	glPushMatrix();
	p = -5.8;
	for (int i = 1;i <= 4;i++) {
		glPushMatrix();
		glTranslatef(p, 0, 0);
		glPushMatrix();
		glColor3f(0.3, 0.3, 0.3);
		glTranslatef(-184.9, 1.5, -100);
		glScalef(1.5, 0.3, 1.5);
		glutSolidSphere(1, 50, 50);
		glPopMatrix();
		glPushMatrix();
		glColor3f(0, 0, 0);
		glTranslatef(-184.9, 1.9, -100);
		glutSolidCube(0.5);
		glPopMatrix();
		p += 4;
		glPopMatrix();
	}
	glPopMatrix();


	glPushMatrix();
	glTranslatef(45, 0, 0);
	glPushMatrix();
	glColor3f(1, 1, 1);
	glTranslatef(-180.9, 0, -101.5);
	glScalef(2.8, 2.5, 0.8);
	glutSolidCube(5);
	glPopMatrix();
	glPopMatrix();



	glPushMatrix();
	glTranslatef(45, 0, 0);
	glPushMatrix();
	glColor3f(0.5, 0.5, 0.5);
	glTranslatef(-182, 3, -100);
	glScalef(4, 2, 0.8);
	glutSolidCube(2);
	glPopMatrix();
	glPopMatrix();



	glPushMatrix();
	p = 45;
	for (int i = 1;i <= 3;i++) {
		glPushMatrix();
		glTranslatef(p, 0, 0);
		glPushMatrix();
		glColor3f(0.3, 0.3, 0.3);
		glTranslatef(-176.9, 5.2, -99.5);
		glutSolidSphere(0.2, 50, 50);
		glPopMatrix();
		p += 1;
		glPopMatrix();
	}

	glPopMatrix();

	glPushMatrix();
	p = 45;
	for (int i = 1;i <= 3;i++) {
		glPushMatrix();
		glTranslatef(p, 0, 0);
		glPushMatrix();
		glColor3f(0.3, 0.3, 0.3);
		glTranslatef(-176.9, 4.2, -99.5);
		glutSolidSphere(0.2, 50, 50);
		glPopMatrix();
		p += 1;
		glPopMatrix();
	}

	glPopMatrix();

	glPushMatrix();
	p = 45;
	for (int i = 1;i <= 3;i++) {
		glPushMatrix();
		glTranslatef(p, 0, 0);
		glPushMatrix();
		glColor3f(0.3, 0.3, 0.3);
		glTranslatef(-176.9, 3.2, -99.5);
		glutSolidSphere(0.2, 50, 50);
		glPopMatrix();
		p += 1;
		glPopMatrix();
	}

	glPopMatrix();


	glPushMatrix();
	glTranslatef(46, 0, 0);
	glPushMatrix();
	glColor3f(0.3, 0.3, 0.3);
	glTranslatef(-176.9, 2.4, -99.5);
	glutSolidSphere(0.2, 50, 50);
	glPopMatrix();
	p += 1;
	glPopMatrix();




	glPushMatrix();
	glTranslatef(46, 0, 0);
	glPushMatrix();
	glColor3f(0.3, 0.3, 0.3);
	glTranslatef(-176.9, 1.5, -99.7);
	glScalef(1.5, 1, 0.8);
	glutSolidCube(1);
	glPopMatrix();
	glPopMatrix();



	glPushMatrix();
	glTranslatef(45.5, 0, 0);
	glPushMatrix();
	glColor3f(0, 0, 0);
	glTranslatef(-178.9, 3, -99.2);
	glScalef(0.2, 1.8, 0.3);
	glutSolidCube(1);
	glPopMatrix();
	glPopMatrix();

}
void KitchenCloset() {
	glPushMatrix();
	glTranslatef(-170, 28, -51.9);
	glPushMatrix();
	glColor3f(0.55f, 0.27f, 0.07f);
	glTranslatef(-20, -8.3, -52.5);
	glScalef(1.2, 1, 0.5);
	glutSolidCube(10);
	glPopMatrix();
	glPushMatrix();
	glColor3f(0.40f, 0.20f, 0.05f);
	glBegin(GL_QUADS);
	glVertex3f(-20.2, -12.8, -49.9);
	glVertex3f(-20.2, -4, -49.9);
	glVertex3f(-25.7, -4, -49.9);
	glVertex3f(-25.7, -12.8, -49.9);
	glEnd();
	glPopMatrix();
	glPopMatrix();



	glPushMatrix();
	glTranslatef(-165, 28, -51.9);
	glColor3f(0.40f, 0.20f, 0.05f);
	glBegin(GL_QUADS);
	glVertex3f(-19.2, -12.8, -49.9);
	glVertex3f(-19.2, -4, -49.9);
	glVertex3f(-24.7, -4, -49.9);
	glVertex3f(-24.7, -12.8, -49.9);
	glEnd();
	glPopMatrix();


	glPushMatrix();
	glColor3f(0.72f, 0.53f, 0.04f);  // RGB(184, 135, 10)
	glTranslatef(-191, 20, -101.9);
	glutSolidSphere(0.3, 50, 50);
	glPopMatrix();


	glPushMatrix();
	glTranslatef(2, 0, 0);
	glPushMatrix();
	glColor3f(0.72f, 0.53f, 0.04f);  // RGB(184, 135, 10)
	glTranslatef(-191, 20, -101.9);
	glutSolidSphere(0.3, 50, 50);
	glPopMatrix();
	glPopMatrix();

}
void Kitchen() {
	glPushMatrix();
	glTranslatef(4.9, 0, 0);
	Fridge();
	glPopMatrix();
	glPushMatrix();
	Table2();
	glPopMatrix();
	glPushMatrix();
	Sink();
	glPopMatrix();

	glPushMatrix();
	KitchenCloset();
	glPopMatrix();

	glPushMatrix();
	glTranslatef(12, 0, 0);
	KitchenCloset();
	glPopMatrix();


	glPushMatrix();
	glTranslatef(24, 0, 0);
	KitchenCloset();
	glPopMatrix();


	glPushMatrix();
	glTranslatef(36, 0, 0);
	KitchenCloset();
	glPopMatrix();


	glPushMatrix();
	glTranslatef(48, 0, 0);
	KitchenCloset();
	glPopMatrix();


	glPushMatrix();
	glScalef(0.3, 0.6, 0.5);
	glTranslatef(-340, -10, -70);
	Table2();
	glPopMatrix();

	glPushMatrix();
	TableObjects();
	glPopMatrix();

}

void Bed() {
	glPushMatrix();
	glColor3f(0.55f, 0.27f, 0.07f);
	glTranslatef(-280.1, -11.2, -69.9);
	glScalef(4, 0.8, 2.8);
	glutSolidCube(9);
	glPopMatrix();


	glPushMatrix();
	glColor3f(1, 1, 1);
	glTranslatef(-280.1, -7.15, -69.9);
	glScalef(4, 0.1, 2.8);
	glutSolidCube(9);
	glPopMatrix();

	glPushMatrix();
	glColor3f(0.55f, 0.27f, 0.07f);
	glTranslatef(-299, -7.5, -69.9);
	glScalef(0.2, 1.6, 2.8);
	glutSolidCube(9);
	glPopMatrix();


	glPushMatrix();
	glColor3f(0.3, 0.3, 0.3);
	glTranslatef(-294, -5, -69.9);
	glScalef(3, 1, 3);
	glRotatef(90, -1, 1, 1);
	glutSolidSphere(2, 10, 10);
	glPopMatrix();
}
void Closet() {
	glPushMatrix();
	glColor3f(0.55f, 0.27f, 0.07f);
	glTranslatef(-205.4, -0.98, -96.8);
	glScalef(0.5, 1.4, 1);
	glutSolidCube(20);
	glPopMatrix();

	glPushMatrix();
	glColor3f(0.40f, 0.20f, 0.05f);
	glBegin(GL_QUADS);
	glVertex3f(-210.45, -14.2, -106);
	glVertex3f(-210.45, -11.2, -106);
	glVertex3f(-210.45, -11.2, -87.5);
	glVertex3f(-210.45, -14.2, -87.5);
	glEnd();
	glPopMatrix();
	glPushMatrix();
	glColor3f(0.40f, 0.20f, 0.05f);
	glTranslatef(0, 3.5, 0);
	glBegin(GL_QUADS);
	glVertex3f(-210.45, -14.2, -106);
	glVertex3f(-210.45, -11.2, -106);
	glVertex3f(-210.45, -11.2, -87.5);
	glVertex3f(-210.45, -14.2, -87.5);
	glEnd();
	glPopMatrix();
	glPushMatrix();
	glColor3f(0.40f, 0.20f, 0.05f);
	glBegin(GL_QUADS);
	glVertex3f(-210.45, -7.2, -106);
	glVertex3f(-210.45, 12.3, -106);
	glVertex3f(-210.45, 12.3, -97);
	glVertex3f(-210.45, -7.2, -97);
	glEnd();
	glPopMatrix();
	glPushMatrix();
	glTranslatef(0, 0, 9.5);
	glColor3f(0.40f, 0.20f, 0.05f);
	glBegin(GL_QUADS);
	glVertex3f(-210.45, -7.2, -106);
	glVertex3f(-210.45, 12.3, -106);
	glVertex3f(-210.45, 12.3, -97);
	glVertex3f(-210.45, -7.2, -97);
	glEnd();
	glPopMatrix();
	glPushMatrix();
	glColor3f(0.72f, 0.53f, 0.04f);  // RGB(184, 135, 10)
	glTranslatef(-210.7, -11.5, -96.75);
	glutSolidSphere(0.3, 50, 50);
	glPopMatrix();
	glPushMatrix();
	glTranslatef(0, 3.5, 0);
	glColor3f(0.72f, 0.53f, 0.04f);  // RGB(184, 135, 10)
	glTranslatef(-210.7, -11.5, -96.75);
	glutSolidSphere(0.3, 50, 50);
	glPopMatrix();
	glPushMatrix();
	glTranslatef(0, 13, 1);
	glColor3f(0.72f, 0.53f, 0.04f);  // RGB(184, 135, 10)
	glTranslatef(-210.7, -11.5, -96.75);
	glutSolidSphere(0.3, 50, 50);
	glPopMatrix();
	glPushMatrix();
	glTranslatef(0, 13, -1);
	glColor3f(0.72f, 0.53f, 0.04f);  // RGB(184, 135, 10)
	glTranslatef(-210.7, -11.5, -96.75);
	glutSolidSphere(0.3, 50, 50);
	glPopMatrix();
}

void RonRoom() {
	glPushMatrix();
	Bed();
	glPopMatrix();

	glPushMatrix();
	Closet();
	glPopMatrix();

	glPushMatrix();
	glTranslatef(-222.4, 0, -50.4);
	Drawer();
	glPopMatrix();

}
void Door() {

	glPushMatrix();
	glColor3f(0.55f, 0.27f, 0.07f);
	glBegin(GL_QUADS);
	glVertex3f(-40, -15, -7);
	glVertex3f(-40, 12, -7);
	glVertex3f(-40, 12, 7);
	glVertex3f(-40, -15, 7);
	glEnd();
	glPopMatrix();


	glPushMatrix();
	glColor3f(0.40f, 0.20f, 0.05f);
	glTranslatef(-40, 4, -3);
	glScalef(0.1, 2, 1);
	glutSolidCube(4);
	glPopMatrix();

	glPushMatrix();
	glColor3f(0.40f, 0.20f, 0.05f);
	glTranslatef(-40, 4, 3);
	glScalef(0.1, 2, 1);
	glutSolidCube(4);
	glPopMatrix();


	glPushMatrix();
	glColor3f(0.40f, 0.20f, 0.05f);
	glTranslatef(-40, -5, 3);
	glScalef(0.1, 2, 1);
	glutSolidCube(4);
	glPopMatrix();


	glPushMatrix();
	glColor3f(0.40f, 0.20f, 0.05f);
	glTranslatef(-40, -5, -3);
	glScalef(0.1, 2, 1);
	glutSolidCube(4);
	glPopMatrix();







}
void Characters() {

	glPushMatrix();
	glTranslatef(-40, -3.2, -17);
	glScalef(3, 3, 3);
	glRotatef(90, 0, 1, 0);
	glPushMatrix();
	glTranslatef(-10, 0, -5);
	glPushMatrix();
	glTranslatef(3, -2, 2);
	glScalef(0.6, 0.6, 0.6);
	glRotatef(192, 0, 1, 0);
	glTranslatef(0, 0, 19);
	Ron();
	glPopMatrix();
	glPushMatrix();
	glTranslatef(0, 0.5, 0);
	Robin();
	glPopMatrix();
	glPopMatrix();
	glPopMatrix();

	glPushMatrix();
	glTranslatef(-80, 4.3, -10);
	glScalef(3.5, 3.5, 3.5);
	glRotatef(10, 0, 1, 0);
	Bruce();
	glPopMatrix();


	glPushMatrix();
	glTranslatef(-250, 6, -65);
	glScalef(3, 3, 3);
	MrRedFace();
	glPopMatrix();
}
void Home() {
	//front wall
	glPushMatrix();
	glColor3f(0.87f, 0.79f, 0.68f);
	glBegin(GL_QUADS);
	glVertex3f(-40, -15, -57);
	glVertex3f(-40, 30, -57);
	glVertex3f(-40, 30, -7);
	glVertex3f(-40, -15, -7);
	glEnd();
	glPopMatrix();

	glPushMatrix();
	glScalef(1, 1, -1);
	glBegin(GL_QUADS);
	glVertex3f(-40, -15, -57);
	glVertex3f(-40, 30, -57);
	glVertex3f(-40, 30, -7);
	glVertex3f(-40, -15, -7);
	glEnd();
	glPopMatrix();

	glPushMatrix();
	glBegin(GL_QUADS);
	glVertex3f(-40, 12, -7);
	glVertex3f(-40, 30, -7);
	glVertex3f(-40, 30, 7);
	glVertex3f(-40, 12, 7);
	glEnd();
	glPopMatrix();



	//left and right walls
	glPushMatrix();
	Walls();
	glPopMatrix();
	glPushMatrix();
	glTranslatef(0, 0, 114);
	Walls();
	glPopMatrix();


	//home door
	glPushMatrix();
	glTranslatef(-40, 0, -7);
	glRotatef(l, 0, 1, 0);
	glTranslatef(40, 0, 7);
	glPushMatrix();
	Door();
	glPushMatrix();
	glColor3f(0.40f, 0.20f, 0.05f);
	glTranslatef(-40, -1, 6);
	glScalef(0.1, 1, 0.5);
	glutSolidCube(3);
	glPopMatrix();
	glPushMatrix();
	glColor3f(0.72f, 0.53f, 0.04f);  // RGB(184, 135, 10)
	glTranslatef(-39.5, -0.15, 5.93);
	glScalef(1, 1, 0.8);
	glutSolidSphere(0.5, 50, 50);
	glPopMatrix();
	glPushMatrix();
	glColor3f(0.72f, 0.53f, 0.04f);  // RGB(184, 135, 10)
	glTranslatef(-40.5, -0.15, 5.93);
	glScalef(1, 1, 0.8);
	glutSolidSphere(0.5, 50, 50);
	glPopMatrix();
	glPopMatrix();
	glPopMatrix();

	//bedroom and hallway back 
	glPushMatrix();
	glColor3f(0.87f, 0.79f, 0.68f);
	glBegin(GL_QUADS);
	glVertex3f(-300, -15, -107);
	glVertex3f(-300, 0, -107);
	glVertex3f(-300, 0, 7);
	glVertex3f(-300, -15, 7);
	glEnd();
	glPopMatrix();

	glPushMatrix();
	glColor3f(0.87f, 0.79f, 0.68f);
	glBegin(GL_QUADS);
	glVertex3f(-300, 15, -107);
	glVertex3f(-300, 30, -107);
	glVertex3f(-300, 30, 7);
	glVertex3f(-300, 15, 7);
	glEnd();
	glPopMatrix();
	glPushMatrix();
	glColor3f(0.87f, 0.79f, 0.68f);
	glBegin(GL_QUADS);
	glVertex3f(-300, 0, -107);
	glVertex3f(-300, 15, -107);
	glVertex3f(-300, 15, -92);
	glVertex3f(-300, 0, -92);
	glEnd();
	glPopMatrix();

	glPushMatrix();
	glColor3f(0.87f, 0.79f, 0.68f);
	glBegin(GL_QUADS);
	glVertex3f(-300, 0, -8);
	glVertex3f(-300, 15, -8);
	glVertex3f(-300, 15, 7);
	glVertex3f(-300, 0, 7);
	glEnd();
	glPopMatrix();
	glPushMatrix();
	glColor3f(0.87f, 0.79f, 0.68f);
	glBegin(GL_QUADS);
	glVertex3f(-300, 0, -70);
	glVertex3f(-300, 15, -70);
	glVertex3f(-300, 15, -40);
	glVertex3f(-300, 0, -40);
	glEnd();
	glPopMatrix();

	//bedroom right
	glPushMatrix();
	glColor3f(0.87f, 0.79f, 0.68f);
	glBegin(GL_QUADS);
	glVertex3f(-200, -15, -107);
	glVertex3f(-200, 30, -107);
	glVertex3f(-200, 30, -57);
	glVertex3f(-200, -15, -57);
	glEnd();
	glPopMatrix();

	//bedroom left
	glPushMatrix();
	glColor3f(0.87f, 0.79f, 0.68f);
	glBegin(GL_QUADS);
	glVertex3f(-300, -15, -57);
	glVertex3f(-300, 30, -57);
	glVertex3f(-227, 30, -57);
	glVertex3f(-227, -15, -57);
	glEnd();
	glPopMatrix();

	//bedrom door right wall
	glPushMatrix();
	glColor3f(0.87f, 0.79f, 0.68f);
	glBegin(GL_QUADS);
	glVertex3f(-213, -15, -57);
	glVertex3f(-213, 30, -57);
	glVertex3f(-200, 30, -57);
	glVertex3f(-200, -15, -57);
	glEnd();
	glPopMatrix();

	//floor and ceiling
	glPushMatrix();
	glColor3f(0.3764f, 0.2392f, 0.1960f);
	Floor_Ceiling();
	glPopMatrix();
	glPushMatrix();
	glColor3f(0.72f, 0.65f, 0.55f);
	glTranslatef(0, 45, 0);
	Floor_Ceiling();
	glPopMatrix();

	//bedroom door
	glPushMatrix();
	glTranslatef(-160, 0, -45.25);
	glPushMatrix();
	glColor3f(0.55f, 0.27f, 0.07f);
	glTranslatef(-40, 0, -7);
	glRotatef(110, 0, -1, 0);
	glTranslatef(40, 0, 7);
	Door();
	glPushMatrix();
	glColor3f(0.40f, 0.20f, 0.05f);
	glTranslatef(-40, -1, -6);
	glScalef(0.1, 1, 0.5);
	glutSolidCube(3);
	glPopMatrix();
	glPushMatrix();
	glColor3f(0.72f, 0.53f, 0.04f);  // RGB(184, 135, 10)
	glTranslatef(-39.5, -0.15, -5.93);
	glScalef(1, 1, 0.8);
	glutSolidSphere(0.5, 50, 50);
	glPopMatrix();
	glPushMatrix();
	glColor3f(0.72f, 0.53f, 0.04f);  // RGB(184, 135, 10)
	glTranslatef(-40.5, -0.15, -5.93);
	glScalef(1, 1, 0.8);
	glutSolidSphere(0.5, 50, 50);
	glPopMatrix();
	glPopMatrix();
	glPopMatrix();


	//above door
	glPushMatrix();
	glColor3f(0.87f, 0.79f, 0.68f);
	glBegin(GL_QUADS);
	glVertex3f(-227, 9, -57);
	glVertex3f(-227, 30, -57);
	glVertex3f(-213, 30, -57);
	glVertex3f(-213, 9, -57);
	glEnd();
	glPopMatrix();

	glPushMatrix();
	LivingRoom();
	glPopMatrix();

	glPushMatrix();
	Kitchen();
	glPopMatrix();

	glPushMatrix();
	RonRoom();
	glPopMatrix();

	glPushMatrix();
	drawThunder();
	glPopMatrix();

	glPushMatrix();
	Windows();
	glPopMatrix();


	glPushMatrix();
	Characters();
	glPopMatrix();

}


void DrawGLScene(void)
{
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
	glLoadIdentity();
	atx = ex + cos(th);
	atz = ez + sin(th);
	gluLookAt(ex, 0, ez, atx, 0, atz, 0, 1, 0);
	glPushMatrix();
	glTranslatef(0, -4, 0);
	glRotatef(180, 0, 1, 0);
	glPushMatrix();
	Home();
	glPopMatrix();



	glEnd();
	glFlush();
}


int main(int argc, char** argv)
{
	// Seed the random number generator for flicker
	srand(time(NULL));
	glutInit(&argc, argv);
	glutInitDisplayMode(GLUT_SINGLE); // Use single display buffer.
	glutInitWindowSize(1420, 700);
	glutInitWindowPosition(50, 50);
	glutCreateWindow("EMPTY WINDOW");
	InitGL();
	glutReshapeFunc(ReSizeGLScene);
	glutDisplayFunc(DrawGLScene);
	glutKeyboardFunc(keyboard);
	glutSpecialFunc(special);
	Thunder(0);
	glutMainLoop();
	return 0;
}