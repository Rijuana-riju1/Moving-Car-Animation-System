
#include <GL/glut.h>
#include <cmath>

float carPosition = -1.2;
float wheelAngle = 0;

// Draw Circle
void drawCircle(float radius)
{
    glBegin(GL_TRIANGLE_FAN);

    glVertex2f(0, 0);

    for(int i = 0; i <= 360; i++)
    {
        float a = i * 3.1416 / 180;

        glVertex2f(radius * cos(a),
                   radius * sin(a));
    }

    glEnd();
}

// Draw Road
void drawRoad()
{
    // Road Body
    glColor3f(0.25, 0.25, 0.25);

    glBegin(GL_QUADS);
    glVertex2f(-1, -0.3);
    glVertex2f(1, -0.3);
    glVertex2f(1, -0.8);
    glVertex2f(-1, -0.8);
    glEnd();

    // Road Boundary Lines
    glColor3f(1, 1, 1);
    glLineWidth(3);

    glBegin(GL_LINES);

    glVertex2f(-1, -0.32);
    glVertex2f(1, -0.32);

    glVertex2f(-1, -0.78);
    glVertex2f(1, -0.78);

    glEnd();

    // Dashed Middle Lines
    glLineWidth(4);

    for(float x = -0.95; x < 1; x += 0.3)
    {
        glBegin(GL_LINES);

        glVertex2f(x, -0.55);
        glVertex2f(x + 0.15, -0.55);

        glEnd();
    }
}

// Draw Tree
void drawTree(float x)
{
    // Tree Trunk
    glColor3f(0.4, 0.2, 0);

    glBegin(GL_QUADS);

    glVertex2f(x - 0.03, -0.3);
    glVertex2f(x + 0.03, -0.3);
    glVertex2f(x + 0.03, 0.15);
    glVertex2f(x - 0.03, 0.15);

    glEnd();

    // Tree Leaves
    glColor3f(0, 0.5, 0);

    glBegin(GL_TRIANGLES);

    glVertex2f(x - 0.18, 0.1);
    glVertex2f(x + 0.18, 0.1);
    glVertex2f(x, 0.5);

    glEnd();

    glBegin(GL_TRIANGLES);

    glVertex2f(x - 0.15, 0.25);
    glVertex2f(x + 0.15, 0.25);
    glVertex2f(x, 0.65);

    glEnd();
}

// Draw Traffic Light
void drawTrafficLight()
{
    // Pole
    glColor3f(0.2, 0.2, 0.2);

    glBegin(GL_QUADS);

    glVertex2f(0.65, -0.3);
    glVertex2f(0.69, -0.3);
    glVertex2f(0.69, 0.55);
    glVertex2f(0.65, 0.55);

    glEnd();

    // Signal Box
    glColor3f(0, 0, 0);

    glBegin(GL_QUADS);

    glVertex2f(0.57, 0.2);
    glVertex2f(0.77, 0.2);
    glVertex2f(0.77, 0.65);
    glVertex2f(0.57, 0.65);

    glEnd();

    // Red Light
    glColor3f(1, 0, 0);

    glPushMatrix();
    glTranslatef(0.67, 0.56, 0);
    drawCircle(0.06);
    glPopMatrix();

    // Yellow Light
    glColor3f(1, 1, 0);

    glPushMatrix();
    glTranslatef(0.67, 0.42, 0);
    drawCircle(0.06);
    glPopMatrix();

    // Green Light
    glColor3f(0, 1, 0);

    glPushMatrix();
    glTranslatef(0.67, 0.28, 0);
    drawCircle(0.06);
    glPopMatrix();
}

// Draw Wheel
void drawWheel(float x)
{
    glPushMatrix();

    glTranslatef(x, -0.36, 0);

    // Outer Wheel
    glColor3f(0, 0, 0);
    drawCircle(0.075);

    // Inner Wheel
    glColor3f(0.5, 0.5, 0.5);
    drawCircle(0.045);

    // Rotating Spokes
    glRotatef(wheelAngle, 0, 0, 1);

    glColor3f(1, 1, 1);
    glLineWidth(2);

    glBegin(GL_LINES);

    glVertex2f(-0.04, 0);
    glVertex2f(0.04, 0);

    glVertex2f(0, -0.04);
    glVertex2f(0, 0.04);

    glVertex2f(-0.03, -0.03);
    glVertex2f(0.03, 0.03);

    glVertex2f(-0.03, 0.03);
    glVertex2f(0.03, -0.03);

    glEnd();

    glPopMatrix();
}

// Draw Car
void drawCar()
{
    glPushMatrix();

    glTranslatef(carPosition, 0, 0);

    // Car Body
    glColor3f(1, 0, 0);

    glBegin(GL_QUADS);

    glVertex2f(-0.3, -0.35);
    glVertex2f(0.3, -0.35);
    glVertex2f(0.3, -0.15);
    glVertex2f(-0.3, -0.15);

    glEnd();

    // Upper Body
    glColor3f(0, 0.3, 1);

    glBegin(GL_QUADS);

    glVertex2f(-0.18, -0.15);
    glVertex2f(0.18, -0.15);
    glVertex2f(0.1, 0);
    glVertex2f(-0.1, 0);

    glEnd();

    // Car Window
    glColor3f(0.7, 0.9, 1);

    glBegin(GL_QUADS);

    glVertex2f(-0.14, -0.14);
    glVertex2f(0.14, -0.14);
    glVertex2f(0.08, -0.03);
    glVertex2f(-0.08, -0.03);

    glEnd();

    // Headlight
    glColor3f(1, 1, 0);

    glBegin(GL_QUADS);

    glVertex2f(0.27, -0.23);
    glVertex2f(0.3, -0.23);
    glVertex2f(0.3, -0.18);
    glVertex2f(0.27, -0.18);

    glEnd();

    // Wheels
    drawWheel(-0.2);
    drawWheel(0.2);

    glPopMatrix();
}

// Animation
void update(int value)
{
    carPosition += 0.01;

    wheelAngle -= 10;

    if(carPosition > 1.3)
    {
        carPosition = -1.2;
    }

    glutPostRedisplay();

    glutTimerFunc(30, update, 0);
}

// Display
void display()
{
    glClear(GL_COLOR_BUFFER_BIT);

    // Trees
    drawTree(-0.8);
    drawTree(-0.45);
    drawTree(0.85);

    // Traffic Light
    drawTrafficLight();

    // Road
    drawRoad();

    // Car
    drawCar();

    glutSwapBuffers();
}

// Main Function
int main(int argc, char** argv)
{
    glutInit(&argc, argv);

    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);

    glutInitWindowSize(800, 600);

    glutInitWindowPosition(100, 100);

    glutCreateWindow("Moving Car Animation System");

    glClearColor(0.5, 0.8, 1, 1);

    gluOrtho2D(-1, 1, -1, 1);

    glutDisplayFunc(display);

    glutTimerFunc(30, update, 0);

    glutMainLoop();

    return 0;
}
