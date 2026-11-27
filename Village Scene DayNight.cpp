#include <GL/glut.h>
#include <GL/glu.h>
#include <cmath>

// ---------------- Animation variables ----------------
float carPos = 0.0f;
float carSpeed = 0.010f;

float birdPos = 0.0f;
float birdSpeed = 0.008f;

float cloudPos = 0.0f;
float cloudSpeed = 0.004f;

const float PI = 3.1415926f;

// Day/Night mode: true = Day, false = Night
bool isDay = true;

// ---------------- Basic drawing functions ----------------

// Draw a filled circle using normal coordinates (no matrix).
void drawCircle(float x, float y, float radius)
{
    glBegin(GL_POLYGON);
    for (int i = 0; i < 40; i++)
    {
        float angle = 2.0f * PI * i / 40;
        glVertex2f(x + radius * cos(angle),
                   y + radius * sin(angle));
    }
    glEnd();
}

// Draw a rectangle.
void drawRectangle(float x1, float y1, float x2, float y2)
{
    glBegin(GL_QUADS);
        glVertex2f(x1, y1);
        glVertex2f(x2, y1);
        glVertex2f(x2, y2);
        glVertex2f(x1, y2);
    glEnd();
}

// ---------------- Animation timer ----------------
void update(int value)
{
    carPos += carSpeed;
    if (carPos > 2.10f)
        carPos = -2.10f;

    birdPos += birdSpeed;
    if (birdPos > 2.10f)
        birdPos = -2.10f;

    cloudPos -= cloudSpeed;
    if (cloudPos < -2.10f)
        cloudPos = 2.10f;

    glutPostRedisplay();
    glutTimerFunc(16, update, 0);
}

// ---------------- Sky, Sun and Moon ----------------
void drawSky()
{
    // Change the sky colour according to Day/Night mode.
    if (isDay)
        glColor3f(0.02f, 0.75f, 0.90f);   // Day sky
    else
        glColor3f(0.015f, 0.025f, 0.16f);  // Night sky

    drawRectangle(-1.0f, 0.20f, 1.0f, 1.0f);

    if (isDay)
    {
        // Sun during the day
        glColor3f(1.0f, 0.92f, 0.02f);
        drawCircle(0.73f, 0.78f, 0.19f);
    }
    else
    {
        // Small stars during the night
        glColor3f(1.0f, 1.0f, 0.85f);
        glPointSize(3.0f);
        glBegin(GL_POINTS);
            glVertex2f(-0.88f, 0.86f);
            glVertex2f(-0.70f, 0.70f);
            glVertex2f(-0.48f, 0.91f);
            glVertex2f(-0.25f, 0.78f);
            glVertex2f(-0.08f, 0.94f);
            glVertex2f( 0.12f, 0.72f);
            glVertex2f( 0.32f, 0.88f);
            glVertex2f( 0.48f, 0.68f);
            glVertex2f( 0.92f, 0.91f);
            glVertex2f(-0.92f, 0.55f);
            glVertex2f(-0.35f, 0.62f);
            glVertex2f( 0.22f, 0.58f);
        glEnd();

        // Crescent moon
        glColor3f(1.0f, 1.0f, 0.78f);
        drawCircle(0.73f, 0.78f, 0.16f);

        // Cover part of the moon with the night-sky colour.
        glColor3f(0.015f, 0.025f, 0.16f);
        drawCircle(0.80f, 0.84f, 0.15f);
    }
}

// ---------------- Clouds ----------------
void drawCloud(float x, float y)
{
    glColor3f(0.82f, 0.84f, 0.85f);
    drawCircle(x - 0.09f, y, 0.075f);
    drawCircle(x, y + 0.025f, 0.085f);
    drawCircle(x + 0.09f, y, 0.075f);

    glColor3f(1.0f, 1.0f, 1.0f);
    drawCircle(x - 0.07f, y + 0.015f, 0.065f);
    drawCircle(x + 0.015f, y + 0.045f, 0.070f);
    drawCircle(x + 0.09f, y + 0.015f, 0.060f);
}

void drawClouds()
{
    drawCloud(cloudPos - 0.90f, 0.72f);
    drawCloud(cloudPos - 0.05f, 0.83f);
    drawCloud(cloudPos + 0.75f, 0.66f);
    drawCloud(cloudPos + 1.35f, 0.76f);
}

// ---------------- Birds ----------------
void drawBird(float x, float y)
{
    glColor3f(0.08f, 0.12f, 0.18f);
    glLineWidth(2.0f);

    glBegin(GL_LINES);
        glVertex2f(x - 0.025f, y);
        glVertex2f(x, y + 0.025f);

        glVertex2f(x, y + 0.025f);
        glVertex2f(x + 0.025f, y);
    glEnd();
}

void drawBirds()
{
    drawBird(birdPos - 0.85f, 0.82f);
    drawBird(birdPos - 0.65f, 0.90f);
    drawBird(birdPos - 0.40f, 0.84f);
    drawBird(birdPos + 0.05f, 0.91f);
    drawBird(birdPos + 0.30f, 0.86f);
    drawBird(birdPos + 0.60f, 0.93f);
    drawBird(birdPos + 0.82f, 0.85f);
}

// ---------------- Trees ----------------
void drawTree(float x, float baseY, float size)
{
    // Brown tree trunk
    glColor3f(0.42f, 0.22f, 0.08f);
    drawRectangle(x - 0.025f * size, baseY,
                  x + 0.025f * size, baseY + 0.25f * size);

    // Round green leaves
    glColor3f(0.05f, 0.48f, 0.16f);
    drawCircle(x, baseY + 0.31f * size, 0.105f * size);
    drawCircle(x - 0.075f * size, baseY + 0.27f * size, 0.085f * size);
    drawCircle(x + 0.075f * size, baseY + 0.27f * size, 0.085f * size);

    // Lighter green circles for a layered look
    glColor3f(0.08f, 0.62f, 0.17f);
    drawCircle(x - 0.035f * size, baseY + 0.34f * size, 0.065f * size);
    drawCircle(x + 0.065f * size, baseY + 0.30f * size, 0.060f * size);
}

void drawTrees()
{
    drawTree(-0.88f, 0.20f, 1.00f);
    drawTree(-0.68f, 0.20f, 0.85f);
    drawTree(-0.43f, 0.20f, 1.05f);
    drawTree(-0.18f, 0.20f, 0.90f);
    drawTree( 0.08f, 0.20f, 1.00f);
    drawTree( 0.35f, 0.20f, 0.92f);
    drawTree( 0.58f, 0.20f, 1.05f);
    drawTree( 0.83f, 0.20f, 0.95f);
}

// ---------------- Grass behind the road ----------------
void drawGrass()
{
    glColor3f(0.20f, 0.55f, 0.08f);
    glBegin(GL_POLYGON);
        glVertex2f(-1.0f, 0.20f);
        glVertex2f(-1.0f, 0.34f);
        glVertex2f(-0.92f, 0.27f);
        glVertex2f(-0.86f, 0.40f);
        glVertex2f(-0.82f, 0.27f);
        glVertex2f(-0.72f, 0.36f);
        glVertex2f(-0.67f, 0.25f);
        glVertex2f(-0.55f, 0.39f);
        glVertex2f(-0.48f, 0.25f);
        glVertex2f(-0.35f, 0.37f);
        glVertex2f(-0.28f, 0.24f);
        glVertex2f(-0.15f, 0.39f);
        glVertex2f(-0.08f, 0.24f);
        glVertex2f( 0.05f, 0.38f);
        glVertex2f( 0.13f, 0.24f);
        glVertex2f( 0.28f, 0.40f);
        glVertex2f( 0.35f, 0.24f);
        glVertex2f( 0.50f, 0.38f);
        glVertex2f( 0.58f, 0.24f);
        glVertex2f( 0.72f, 0.40f);
        glVertex2f( 0.80f, 0.24f);
        glVertex2f( 0.92f, 0.37f);
        glVertex2f( 1.0f, 0.25f);
        glVertex2f( 1.0f, 0.20f);
    glEnd();
}

// ---------------- Road and railway ----------------
void drawRoad()
{
    // Road
    glColor3f(0.38f, 0.38f, 0.39f);
    drawRectangle(-1.0f, -0.06f, 1.0f, 0.18f);

    // Road edge
    glColor3f(0.22f, 0.22f, 0.22f);
    drawRectangle(-1.0f, 0.17f, 1.0f, 0.19f);

    // White dashed road markings
    glColor3f(1.0f, 1.0f, 1.0f);
    for (float x = -0.95f; x < 1.0f; x += 0.28f)
        drawRectangle(x, 0.045f, x + 0.10f, 0.065f);

    // Railway sleepers and two rails behind the road
    glColor3f(0.25f, 0.20f, 0.12f);
    drawRectangle(-1.0f, 0.205f, 1.0f, 0.215f);
    drawRectangle(-1.0f, 0.245f, 1.0f, 0.255f);

    glColor3f(0.12f, 0.12f, 0.12f);
    for (float x = -1.0f; x < 1.0f; x += 0.045f)
        drawRectangle(x, 0.195f, x + 0.012f, 0.265f);
}

// ---------------- Cars ----------------
void drawCar(float x, float y, float r, float g, float b)
{
    // Main body
    glColor3f(r, g, b);
    drawRectangle(x - 0.14f, y, x + 0.14f, y + 0.075f);

    // Upper cabin
    glBegin(GL_POLYGON);
        glVertex2f(x - 0.105f, y + 0.075f);
        glVertex2f(x - 0.075f, y + 0.145f);
        glVertex2f(x + 0.075f, y + 0.145f);
        glVertex2f(x + 0.115f, y + 0.075f);
    glEnd();

    // Window borders
    glColor3f(0.05f, 0.05f, 0.05f);
    drawRectangle(x - 0.075f, y + 0.085f, x - 0.005f, y + 0.132f);
    drawRectangle(x + 0.012f, y + 0.085f, x + 0.080f, y + 0.132f);

    // Blue glass windows
    glColor3f(0.35f, 0.85f, 0.95f);
    drawRectangle(x - 0.068f, y + 0.092f, x - 0.012f, y + 0.125f);
    drawRectangle(x + 0.019f, y + 0.092f, x + 0.073f, y + 0.125f);

    // Wheels
    glColor3f(0.04f, 0.04f, 0.04f);
    drawCircle(x - 0.085f, y, 0.040f);
    drawCircle(x + 0.085f, y, 0.040f);

    // Wheel centers
    glColor3f(0.65f, 0.65f, 0.65f);
    drawCircle(x - 0.085f, y, 0.018f);
    drawCircle(x + 0.085f, y, 0.018f);

    // Headlight
    glColor3f(1.0f, 0.95f, 0.35f);
    drawCircle(x + 0.14f, y + 0.045f, 0.012f);
}

void drawCars()
{
    drawCar(carPos - 0.55f, -0.015f, 0.90f, 0.08f, 0.08f); // Red
    drawCar(carPos,         -0.015f, 0.10f, 0.18f, 0.90f); // Blue
    drawCar(carPos + 0.55f, -0.015f, 0.98f, 0.82f, 0.08f); // Yellow
}

// ---------------- Ground ----------------
void drawGround()
{
    glColor3f(0.72f, 0.70f, 0.43f);
    drawRectangle(-1.0f, -1.0f, 1.0f, -0.06f);
}

// ---------------- Pond and muddy bank ----------------
void drawPond()
{
    // Blue pond water
    glColor3f(0.42f, 0.78f, 0.90f);
    glBegin(GL_POLYGON);
        glVertex2f(0.38f, -1.0f);
        glVertex2f(1.0f, -1.0f);
        glVertex2f(1.0f, -0.22f);
        glVertex2f(0.78f, -0.24f);
        glVertex2f(0.58f, -0.34f);
        glVertex2f(0.43f, -0.55f);
        glVertex2f(0.34f, -0.78f);
    glEnd();

    // Thick brown muddy bank around the pond
    glColor3f(0.48f, 0.25f, 0.10f);
    glBegin(GL_POLYGON);
        glVertex2f(0.18f, -1.0f);
        glVertex2f(0.38f, -1.0f);
        glVertex2f(0.38f, -0.78f);
        glVertex2f(0.48f, -0.55f);
        glVertex2f(0.62f, -0.37f);
        glVertex2f(0.82f, -0.25f);
        glVertex2f(1.0f, -0.22f);
        glVertex2f(1.0f, -0.06f);
        glVertex2f(0.78f, -0.10f);
        glVertex2f(0.58f, -0.22f);
        glVertex2f(0.40f, -0.42f);
        glVertex2f(0.28f, -0.68f);
    glEnd();

    // Small green plants near the water
    glColor3f(0.05f, 0.48f, 0.18f);
    drawCircle(0.82f, -0.88f, 0.035f);
    drawCircle(0.87f, -0.85f, 0.030f);
    drawCircle(0.92f, -0.90f, 0.040f);
    drawCircle(0.95f, -0.84f, 0.028f);
}

// ---------------- Houses ----------------
void drawHouse(float x, float y, float width, float height,
               float bodyR, float bodyG, float bodyB)
{
    // House body
    glColor3f(bodyR, bodyG, bodyB);
    drawRectangle(x, y, x + width, y + height);

    // Red triangular roof
    glColor3f(0.85f, 0.08f, 0.08f);
    glBegin(GL_TRIANGLES);
        glVertex2f(x - 0.035f, y + height);
        glVertex2f(x + width + 0.035f, y + height);
        glVertex2f(x + width / 2.0f, y + height + 0.16f);
    glEnd();

    // Roof inner face
    glColor3f(0.95f, 0.25f, 0.18f);
    glBegin(GL_TRIANGLES);
        glVertex2f(x + 0.025f, y + height + 0.015f);
        glVertex2f(x + width - 0.025f, y + height + 0.015f);
        glVertex2f(x + width / 2.0f, y + height + 0.125f);
    glEnd();

    // Door
    glColor3f(0.35f, 0.15f, 0.08f);
    drawRectangle(x + width * 0.42f, y,
                  x + width * 0.60f, y + height * 0.48f);

    glColor3f(0.45f, 0.20f, 0.08f);
    drawRectangle(x + width * 0.44f, y,
                  x + width * 0.58f, y + height * 0.45f);

    // Two blue windows
    glColor3f(0.02f, 0.35f, 0.55f);
    drawRectangle(x + width * 0.10f, y + height * 0.30f,
                  x + width * 0.30f, y + height * 0.58f);
    drawRectangle(x + width * 0.70f, y + height * 0.30f,
                  x + width * 0.90f, y + height * 0.58f);

    glColor3f(0.10f, 0.75f, 0.90f);
    drawRectangle(x + width * 0.12f, y + height * 0.32f,
                  x + width * 0.28f, y + height * 0.56f);
    drawRectangle(x + width * 0.72f, y + height * 0.32f,
                  x + width * 0.88f, y + height * 0.56f);
}

void drawHouses()
{
    // House 1
    drawHouse(-0.88f, -0.78f, 0.28f, 0.24f,
              1.0f, 0.82f, 0.05f);

    // House 2
    drawHouse(-0.25f, -0.57f, 0.25f, 0.22f,
              1.0f, 0.82f, 0.05f);

    // House 3
    drawHouse(-0.28f, -0.98f, 0.20f, 0.28f,
              0.95f, 0.95f, 0.92f);

    // New House 4
    drawHouse(-0.61f, -0.92f, 0.17f, 0.16f,
              1.0f, 0.82f, 0.05f);

    // New House 5
    drawHouse(0.00f, -0.92f, 0.13f, 0.16f,
              0.95f, 0.95f, 0.92f);
}

// Trees beside the houses
void drawHouseTrees()
{
    drawTree(-0.98f, -0.75f, 0.55f);
    drawTree(-0.48f, -0.76f, 0.48f);
    drawTree(-0.36f, -0.78f, 0.45f);
    drawTree(0.17f, -0.72f, 0.48f);
}

// ---------------- Foreground bushes ----------------
void drawBush(float x, float y)
{
    glColor3f(0.04f, 0.42f, 0.15f);
    drawCircle(x, y, 0.075f);
    drawCircle(x - 0.06f, y + 0.015f, 0.060f);
    drawCircle(x + 0.06f, y + 0.020f, 0.060f);

    glColor3f(0.08f, 0.60f, 0.20f);
    drawCircle(x - 0.025f, y + 0.035f, 0.045f);
}

void drawForeground()
{
    drawBush(-0.95f, -0.48f);
    drawBush(-0.78f, -0.90f);
    drawBush(-0.48f, -0.84f);
    drawBush(-0.38f, -0.48f);
}

// ---------------- Display ----------------
void display()
{
    glClear(GL_COLOR_BUFFER_BIT);

    drawSky();
    drawClouds();
    drawBirds();

    drawGrass();
    drawTrees();
    drawRoad();

    drawGround();
    drawPond();
    drawForeground();
    drawHouseTrees();
    drawHouses();

    // Cars are drawn after the road so they appear on top of it.
    drawCars();

    glFlush();
}

// ---------------- Mouse click: Day/Night toggle ----------------
void mouseClick(int button, int state, int x, int y)
{
    // Left mouse button changes Day to Night and Night to Day.
    if (button == GLUT_LEFT_BUTTON && state == GLUT_DOWN)
    {
        isDay = !isDay;
        glutPostRedisplay();
    }
}

// ---------------- Main function ----------------
int main(int argc, char** argv)
{
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);
    glutInitWindowSize(1200, 700);
    glutInitWindowPosition(100, 50);
    glutCreateWindow("Village Scene - No Matrix Transformation");

    glClearColor(0.02f, 0.75f, 0.90f, 1.0f);

    // Set the coordinate range.
    gluOrtho2D(-1.0, 1.0, -1.0, 1.0);

    glutDisplayFunc(display);
    glutMouseFunc(mouseClick);  // Enable left-click Day/Night change
    glutTimerFunc(0, update, 0);

    glutMainLoop();
    return 0;
}
