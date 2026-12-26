#include <windows.h>
#include <mmsystem.h>

#define GLUT_DISABLE_ATEXIT_HACK
#include <GL/glut.h>

// ================= Bangladesh Village Scenario =================
// Drawing area: X = -1 to 1, Y = -1 to 1
// All shapes use manually written glVertex2f coordinates.
// Animation uses teacher's translation, rotation, scaling
// and GLUT timer methods.

// ================= GLOBAL VARIABLES =================

// 1 = Rainy Morning
// 2 = Rainy Night
// 3 = Summer Morning
// 4 = Summer Night

int mode = 3;
int paused = 0;

GLfloat shade = 1.0f;

GLfloat birdPos = -1.0f;
GLfloat birdSpeed = 0.012f;

GLfloat wingAngle = 0.0f;
GLfloat wingSpeed = 5.0f;

GLfloat cloudPos = 0.0f;
GLfloat cloudSpeed = 0.005f;

GLfloat rainPos = 0.0f;
GLfloat rainSpeed = 0.04f;

GLfloat boatPos = 0.0f;
GLfloat boatSpeed = 0.01f;

GLfloat movingBoatPos = 0.0f;
GLfloat movingBoatSpeed = 0.015f;

GLfloat fireflyPos = 0.0f;
GLfloat fireflySpeed = 0.01f;

GLfloat flowerAngle = 0.0f;
GLfloat flowerSpeed = 1.0f;

GLfloat rayAngle = 0.0f;
GLfloat raySpeed = 0.5f;

GLfloat sunScale = 1.0f;
GLfloat sunScaleSpeed = 0.01f;


// ================= SOUND =================

void sound()
{
    // Stop previous sound
    PlaySound(NULL, NULL, 0);

    if (paused)
        return;

    if (mode == 1)
    {
        PlaySound(TEXT("sounds\\rain_day.wav"), NULL,
                  SND_ASYNC | SND_FILENAME | SND_LOOP);
    }
    else if (mode == 2)
    {
        PlaySound(TEXT("sounds\\rain_night.wav"), NULL,
                  SND_ASYNC | SND_FILENAME | SND_LOOP);
    }
    else if (mode == 3)
    {
        PlaySound(TEXT("sounds\\summer_day.wav"), NULL,
                  SND_ASYNC | SND_FILENAME | SND_LOOP);
    }
    else if (mode == 4)
    {
        PlaySound(TEXT("sounds\\summer_night.wav"), NULL,
                  SND_ASYNC | SND_FILENAME | SND_LOOP);
    }
}


// ================= ANIMATION =================

void update(int value)
{
    if (!paused)
    {
        // Bird movement and wing animation
        if (mode == 3)
        {
            birdPos += birdSpeed;

            if (birdPos > 1.2f)
                birdPos = -1.2f;

            wingAngle += wingSpeed;

            if (wingAngle > 25.0f)
                wingSpeed = -5.0f;

            if (wingAngle < -25.0f)
                wingSpeed = 5.0f;
        }

        // Cloud movement
        cloudPos += cloudSpeed;

        if (cloudPos > 2.0f)
            cloudPos = 0.0f;

        // Rain movement
        if (mode == 1 || mode == 2)
        {
            rainPos -= rainSpeed;

            if (rainPos < -0.20f)
                rainPos = 0.0f;
        }

        // Stationary boat bobbing
        boatPos += boatSpeed;

        if (boatPos > 0.06f)
            boatSpeed = -0.01f;

        if (boatPos < -0.06f)
            boatSpeed = 0.01f;

        // Second boat
        if (mode == 3)
        {
            movingBoatPos += movingBoatSpeed;

            if (movingBoatPos > 1.0f)
                movingBoatPos = 0.0f;
        }

        // Fireflies
        if (mode == 2 || mode == 4)
        {
            fireflyPos += fireflySpeed;

            if (fireflyPos > 0.06f)
                fireflySpeed = -0.01f;

            if (fireflyPos < -0.06f)
                fireflySpeed = 0.01f;
        }

        // Kashful and cow tail
        flowerAngle += flowerSpeed;

        if (flowerAngle > 8.0f)
            flowerSpeed = -1.0f;

        if (flowerAngle < -8.0f)
            flowerSpeed = 1.0f;

        // Sun rotation
        rayAngle += raySpeed;

        if (rayAngle >= 360.0f)
            rayAngle = 0.0f;

        // Sun scaling
        sunScale += sunScaleSpeed;

        if (sunScale > 1.15f)
            sunScaleSpeed = -0.01f;

        if (sunScale < 0.90f)
            sunScaleSpeed = 0.01f;
    }

    glutPostRedisplay();
    glutTimerFunc(100, update, 0);
}


// ================= SUN =================

void drawSun()
{
    glPushMatrix();

    glTranslatef(0.764f, 0.8675f, 0.0f);

    // Glow
    glPushMatrix();

    glScalef(sunScale, sunScale, 1.0f);

    glBegin(GL_POLYGON);

    glColor3f(1.0f, 0.95f, 0.55f);

    glVertex2f(0.15f, 0.00f);
    glVertex2f(0.13f, 0.095f);
    glVertex2f(0.076f, 0.1625f);
    glVertex2f(0.00f, 0.1875f);
    glVertex2f(-0.076f, 0.1625f);
    glVertex2f(-0.13f, 0.095f);
    glVertex2f(-0.15f, 0.00f);
    glVertex2f(-0.13f, -0.095f);
    glVertex2f(-0.076f, -0.1625f);
    glVertex2f(0.00f, -0.1875f);
    glVertex2f(0.076f, -0.1625f);
    glVertex2f(0.13f, -0.095f);

    glEnd();

    glPopMatrix();

    // Rotating rays
    glPushMatrix();

    glRotatef(rayAngle, 0.0f, 0.0f, 1.0f);

    glBegin(GL_TRIANGLES);

    glColor3f(1.0f, 0.65f, 0.0f);

    glVertex2f(-0.016f, 0.1625f);
    glVertex2f(0.016f, 0.1625f);
    glVertex2f(0.00f, 0.25f);

    glVertex2f(-0.016f, -0.1625f);
    glVertex2f(0.016f, -0.1625f);
    glVertex2f(0.00f, -0.25f);

    glVertex2f(0.13f, -0.02f);
    glVertex2f(0.13f, 0.02f);
    glVertex2f(0.20f, 0.00f);

    glVertex2f(-0.13f, -0.02f);
    glVertex2f(-0.13f, 0.02f);
    glVertex2f(-0.20f, 0.00f);

    glVertex2f(0.09f, 0.1125f);
    glVertex2f(0.12f, 0.0875f);
    glVertex2f(0.15f, 0.1875f);

    glVertex2f(-0.09f, 0.1125f);
    glVertex2f(-0.12f, 0.0875f);
    glVertex2f(-0.15f, 0.1875f);

    glVertex2f(0.09f, -0.1125f);
    glVertex2f(0.12f, -0.0875f);
    glVertex2f(0.15f, -0.1875f);

    glVertex2f(-0.09f, -0.1125f);
    glVertex2f(-0.12f, -0.0875f);
    glVertex2f(-0.15f, -0.1875f);

    glEnd();

    glPopMatrix();

    // Sun center
    glBegin(GL_POLYGON);

    glColor3f(1.0f, 0.85f, 0.05f);

    glVertex2f(0.11f, 0.00f);
    glVertex2f(0.096f, 0.07f);
    glVertex2f(0.056f, 0.12f);
    glVertex2f(0.00f, 0.1375f);
    glVertex2f(-0.056f, 0.12f);
    glVertex2f(-0.096f, 0.07f);
    glVertex2f(-0.11f, 0.00f);
    glVertex2f(-0.096f, -0.07f);
    glVertex2f(-0.056f, -0.12f);
    glVertex2f(0.00f, -0.1375f);
    glVertex2f(0.056f, -0.12f);
    glVertex2f(0.096f, -0.07f);

    glEnd();

    glPopMatrix();
}


// ================= MOON =================

void drawMoon()
{
    glBegin(GL_POLYGON);

    glColor3f(0.82f, 0.82f, 0.75f);

    glVertex2f(0.856f, 0.8675f);
    glVertex2f(0.844f, 0.925f);
    glVertex2f(0.81f, 0.9675f);
    glVertex2f(0.764f, 0.9825f);
    glVertex2f(0.718f, 0.9675f);
    glVertex2f(0.684f, 0.925f);
    glVertex2f(0.672f, 0.8675f);
    glVertex2f(0.684f, 0.81f);
    glVertex2f(0.718f, 0.7675f);
    glVertex2f(0.764f, 0.7525f);
    glVertex2f(0.81f, 0.7675f);
    glVertex2f(0.844f, 0.81f);

    glEnd();
}


// ================= STARS =================

void drawStars()
{
    glColor3f(0.90f, 0.90f, 0.85f);

    glBegin(GL_QUADS);

    glVertex2f(-0.95f, 0.94f);
    glVertex2f(-0.93f, 0.94f);
    glVertex2f(-0.93f, 0.96f);
    glVertex2f(-0.95f, 0.96f);

    glVertex2f(-0.81f, 0.84f);
    glVertex2f(-0.79f, 0.84f);
    glVertex2f(-0.79f, 0.86f);
    glVertex2f(-0.81f, 0.86f);

    glVertex2f(-0.65f, 0.94f);
    glVertex2f(-0.63f, 0.94f);
    glVertex2f(-0.63f, 0.96f);
    glVertex2f(-0.65f, 0.96f);

    glVertex2f(-0.47f, 0.865f);
    glVertex2f(-0.45f, 0.865f);
    glVertex2f(-0.45f, 0.885f);
    glVertex2f(-0.47f, 0.885f);

    glVertex2f(-0.27f, 0.915f);
    glVertex2f(-0.25f, 0.915f);
    glVertex2f(-0.25f, 0.935f);
    glVertex2f(-0.27f, 0.935f);

    glVertex2f(0.07f, 0.94f);
    glVertex2f(0.09f, 0.94f);
    glVertex2f(0.09f, 0.96f);
    glVertex2f(0.07f, 0.96f);

    glVertex2f(0.25f, 0.865f);
    glVertex2f(0.27f, 0.865f);
    glVertex2f(0.27f, 0.885f);
    glVertex2f(0.25f, 0.885f);

    glVertex2f(0.43f, 0.915f);
    glVertex2f(0.45f, 0.915f);
    glVertex2f(0.45f, 0.935f);
    glVertex2f(0.43f, 0.935f);

    glVertex2f(0.91f, 0.79f);
    glVertex2f(0.93f, 0.79f);
    glVertex2f(0.93f, 0.81f);
    glVertex2f(0.91f, 0.81f);

    glEnd();
}


// ================= CLOUDS =================

void drawClouds()
{
    glPushMatrix();

    glTranslatef(cloudPos, 0.0f, 0.0f);

    if (mode == 1)
        glColor3f(0.42f, 0.42f, 0.47f);
    else if (mode == 2 || mode == 4)
        glColor3f(0.13f, 0.15f, 0.22f);
    else
        glColor3f(1.0f, 1.0f, 1.0f);

    // Cloud 1
    glBegin(GL_POLYGON);

    glVertex2f(-0.72f, 0.8625f);
    glVertex2f(-0.72f, 0.90f);
    glVertex2f(-0.69f, 0.9375f);
    glVertex2f(-0.65f, 0.9625f);
    glVertex2f(-0.60f, 0.95f);
    glVertex2f(-0.56f, 0.9125f);
    glVertex2f(-0.55f, 0.8625f);

    glEnd();

    // Cloud 2
    glBegin(GL_POLYGON);

    glVertex2f(-0.48f, 0.875f);
    glVertex2f(-0.47f, 0.925f);
    glVertex2f(-0.43f, 0.975f);
    glVertex2f(-0.38f, 0.9875f);
    glVertex2f(-0.33f, 0.95f);
    glVertex2f(-0.30f, 0.8875f);
    glVertex2f(-0.31f, 0.875f);

    glEnd();

    // Cloud 3
    glBegin(GL_POLYGON);

    glVertex2f(0.40f, 0.8875f);
    glVertex2f(0.42f, 0.9375f);
    glVertex2f(0.47f, 0.9875f);
    glVertex2f(0.53f, 0.995f);
    glVertex2f(0.58f, 0.95f);
    glVertex2f(0.61f, 0.90f);
    glVertex2f(0.60f, 0.8875f);

    glEnd();

    glPopMatrix();
}


// ================= FLAPPING BIRDS =================

void drawBirds()
{
    glPushMatrix();

    glTranslatef(birdPos, 0.8875f, 0.0f);

    glColor3f(0.10f, 0.10f, 0.15f);

    // Left wing
    glPushMatrix();

    glRotatef(wingAngle, 0.0f, 0.0f, 1.0f);

    glBegin(GL_TRIANGLES);

    glVertex2f(0.00f, 0.00f);
    glVertex2f(-0.11f, 0.0375f);
    glVertex2f(-0.06f, 0.055f);

    glEnd();

    glPopMatrix();

    // Right wing
    glPushMatrix();

    glRotatef(-wingAngle, 0.0f, 0.0f, 1.0f);

    glBegin(GL_TRIANGLES);

    glVertex2f(0.00f, 0.00f);
    glVertex2f(0.11f, 0.0375f);
    glVertex2f(0.06f, 0.055f);

    glEnd();

    glPopMatrix();

    glPopMatrix();

    // Second bird
    glPushMatrix();

    glTranslatef(birdPos - 0.15f, 0.9625f, 0.0f);

    glColor3f(0.10f, 0.10f, 0.15f);

    glPushMatrix();

    glRotatef(wingAngle, 0.0f, 0.0f, 1.0f);

    glBegin(GL_TRIANGLES);

    glVertex2f(0.00f, 0.00f);
    glVertex2f(-0.05f, 0.03f);
    glVertex2f(-0.03f, 0.045f);

    glEnd();

    glPopMatrix();

    glPushMatrix();

    glRotatef(-wingAngle, 0.0f, 0.0f, 1.0f);

    glBegin(GL_TRIANGLES);

    glVertex2f(0.00f, 0.00f);
    glVertex2f(0.05f, 0.03f);
    glVertex2f(0.03f, 0.045f);

    glEnd();

    glPopMatrix();

    glPopMatrix();
}


// ================= FOREST =================

void drawForest()
{
    glBegin(GL_QUADS);

    glColor3f(
        0.12f * shade,
        0.38f * shade,
        0.15f * shade
    );

    glVertex2f(-1.00f, 0.625f);
    glVertex2f(1.00f, 0.625f);
    glVertex2f(1.00f, 0.75f);
    glVertex2f(-1.00f, 0.75f);

    glEnd();

    glBegin(GL_TRIANGLES);

    glVertex2f(-1.00f, 0.75f);
    glVertex2f(-0.78f, 0.75f);
    glVertex2f(-0.89f, 0.84f);

    glVertex2f(-0.78f, 0.75f);
    glVertex2f(-0.56f, 0.75f);
    glVertex2f(-0.67f, 0.85f);

    glVertex2f(-0.56f, 0.75f);
    glVertex2f(-0.34f, 0.75f);
    glVertex2f(-0.45f, 0.83f);

    glVertex2f(-0.34f, 0.75f);
    glVertex2f(-0.12f, 0.75f);
    glVertex2f(-0.23f, 0.85f);

    glVertex2f(-0.12f, 0.75f);
    glVertex2f(0.10f, 0.75f);
    glVertex2f(-0.01f, 0.83f);

    glVertex2f(0.10f, 0.75f);
    glVertex2f(0.32f, 0.75f);
    glVertex2f(0.21f, 0.85f);

    glVertex2f(0.32f, 0.75f);
    glVertex2f(0.54f, 0.75f);
    glVertex2f(0.43f, 0.83f);

    glVertex2f(0.54f, 0.75f);
    glVertex2f(0.76f, 0.75f);
    glVertex2f(0.65f, 0.85f);

    glVertex2f(0.76f, 0.75f);
    glVertex2f(1.00f, 0.75f);
    glVertex2f(0.88f, 0.84f);

    glEnd();
}


// ================= GROUND =================

void drawGround()
{
    glBegin(GL_QUADS);

    glColor3f(
        0.40f * shade,
        0.70f * shade,
        0.30f * shade
    );

    glVertex2f(-1.00f, 0.375f);
    glVertex2f(1.00f, 0.375f);
    glVertex2f(1.00f, 0.625f);
    glVertex2f(-1.00f, 0.625f);

    glColor3f(
        0.30f * shade,
        0.60f * shade,
        0.22f * shade
    );

    glVertex2f(-1.00f, -1.00f);
    glVertex2f(1.00f, -1.00f);
    glVertex2f(1.00f, 0.375f);
    glVertex2f(-1.00f, 0.375f);

    glEnd();
}


// ================= RIVER =================

void drawRiver()
{
    glBegin(GL_QUADS);

    glColor3f(
        0.18f * shade,
        0.48f * shade,
        0.85f * shade
    );

    glVertex2f(-0.74f, -1.00f);
    glVertex2f(-0.072f, -1.00f);
    glVertex2f(0.00f, 0.00f);
    glVertex2f(-0.47f, 0.00f);

    glColor3f(
        0.30f * shade,
        0.62f * shade,
        0.92f * shade
    );

    glVertex2f(-0.47f, 0.00f);
    glVertex2f(0.00f, 0.00f);
    glVertex2f(0.68f, 0.625f);
    glVertex2f(0.136f, 0.625f);

    glEnd();

    // Water reflections
    glColor3f(
        0.80f * shade,
        0.92f * shade,
        1.00f * shade
    );

    glBegin(GL_LINES);

    glVertex2f(-0.52f, -0.65f);
    glVertex2f(-0.38f, -0.65f);

    glVertex2f(-0.28f, -0.55f);
    glVertex2f(-0.14f, -0.55f);

    glVertex2f(-0.44f, -0.35f);
    glVertex2f(-0.28f, -0.35f);

    glVertex2f(0.16f, 0.30f);
    glVertex2f(0.32f, 0.30f);

    glVertex2f(0.36f, 0.45f);
    glVertex2f(0.50f, 0.45f);

    glEnd();
}


// ================= PALM TREE =================

void drawPalmTree()
{
    glBegin(GL_POLYGON);

    glColor3f(
        0.50f * shade,
        0.35f * shade,
        0.20f * shade
    );

    glVertex2f(-0.64f, -0.125f);
    glVertex2f(-0.51f, -0.125f);
    glVertex2f(-0.53f, 0.075f);
    glVertex2f(-0.53f, 0.325f);
    glVertex2f(-0.53f, 0.6125f);
    glVertex2f(-0.60f, 0.6125f);
    glVertex2f(-0.61f, 0.325f);
    glVertex2f(-0.61f, 0.075f);

    glEnd();

    // Leaves
    glBegin(GL_TRIANGLES);

    glColor3f(
        0.12f * shade,
        0.50f * shade,
        0.15f * shade
    );

    glVertex2f(-0.564f, 0.625f);
    glVertex2f(-0.92f, 0.525f);
    glVertex2f(-0.70f, 0.6875f);

    glVertex2f(-0.564f, 0.625f);
    glVertex2f(-0.88f, 0.675f);
    glVertex2f(-0.66f, 0.70f);

    glVertex2f(-0.564f, 0.625f);
    glVertex2f(-0.80f, 0.775f);
    glVertex2f(-0.62f, 0.70f);

    glVertex2f(-0.564f, 0.625f);
    glVertex2f(-0.68f, 0.80f);
    glVertex2f(-0.59f, 0.70f);

    glVertex2f(-0.564f, 0.625f);
    glVertex2f(-0.44f, 0.775f);
    glVertex2f(-0.51f, 0.6375f);

    glVertex2f(-0.564f, 0.625f);
    glVertex2f(-0.36f, 0.675f);
    glVertex2f(-0.50f, 0.5875f);

    glVertex2f(-0.564f, 0.625f);
    glVertex2f(-0.36f, 0.50f);
    glVertex2f(-0.51f, 0.575f);

    glEnd();

    // Coconuts
    glColor3f(
        0.40f * shade,
        0.25f * shade,
        0.12f * shade
    );

    glBegin(GL_POLYGON);

    glVertex2f(-0.612f, 0.575f);
    glVertex2f(-0.604f, 0.595f);
    glVertex2f(-0.588f, 0.6025f);
    glVertex2f(-0.572f, 0.59f);
    glVertex2f(-0.57f, 0.5675f);
    glVertex2f(-0.588f, 0.55f);
    glVertex2f(-0.604f, 0.5575f);

    glEnd();

    glBegin(GL_POLYGON);

    glVertex2f(-0.564f, 0.57f);
    glVertex2f(-0.556f, 0.5925f);
    glVertex2f(-0.54f, 0.5975f);
    glVertex2f(-0.526f, 0.5825f);
    glVertex2f(-0.53f, 0.56f);
    glVertex2f(-0.546f, 0.5475f);

    glEnd();
}


// ================= KOLOSH =================

void drawKolosh()
{
    glColor3f(0.35f * shade, 0.22f * shade, 0.10f * shade);

    glBegin(GL_LINES);

    glVertex2f(-0.53f, 0.4125f);
    glVertex2f(-0.47f, 0.325f);

    glVertex2f(-0.53f, 0.4125f);
    glVertex2f(-0.42f, 0.325f);

    glEnd();

    glBegin(GL_POLYGON);

    glColor3f(
        0.65f * shade,
        0.32f * shade,
        0.15f * shade
    );

    glVertex2f(-0.47f, 0.325f);
    glVertex2f(-0.42f, 0.325f);
    glVertex2f(-0.406f, 0.2875f);
    glVertex2f(-0.40f, 0.2375f);
    glVertex2f(-0.416f, 0.1875f);
    glVertex2f(-0.47f, 0.1875f);
    glVertex2f(-0.49f, 0.2375f);
    glVertex2f(-0.486f, 0.2875f);

    glEnd();

    glBegin(GL_QUADS);

    glColor3f(0.25f, 0.12f, 0.05f);

    glVertex2f(-0.47f, 0.325f);
    glVertex2f(-0.42f, 0.325f);
    glVertex2f(-0.42f, 0.34f);
    glVertex2f(-0.47f, 0.34f);

    glEnd();
}


// ================= HOUSES =================

void drawHouses()
{
    // Distant house
    glBegin(GL_QUADS);

    glColor3f(
        0.90f * shade,
        0.82f * shade,
        0.66f * shade
    );

    glVertex2f(-0.094f, 0.65f);
    glVertex2f(0.114f, 0.65f);
    glVertex2f(0.114f, 0.74f);
    glVertex2f(-0.094f, 0.74f);

    glEnd();

    glBegin(GL_TRIANGLES);

    glColor3f(
        0.72f * shade,
        0.30f * shade,
        0.16f * shade
    );

    glVertex2f(-0.122f, 0.745f);
    glVertex2f(0.142f, 0.745f);
    glVertex2f(0.01f, 0.85f);

    glEnd();

    // Middle house
    glBegin(GL_QUADS);

    glColor3f(
        0.92f * shade,
        0.84f * shade,
        0.68f * shade
    );

    glVertex2f(0.08f, -0.50f);
    glVertex2f(0.48f, -0.50f);
    glVertex2f(0.48f, -0.125f);
    glVertex2f(0.08f, -0.125f);

    glEnd();

    glBegin(GL_TRIANGLES);

    glColor3f(
        0.75f * shade,
        0.26f * shade,
        0.16f * shade
    );

    glVertex2f(0.036f, -0.12f);
    glVertex2f(0.524f, -0.12f);
    glVertex2f(0.28f, 0.12f);

    glEnd();

    // Right house
    glBegin(GL_QUADS);

    glColor3f(
        0.88f * shade,
        0.82f * shade,
        0.70f * shade
    );

    glVertex2f(0.60f, -0.45f);
    glVertex2f(0.97f, -0.45f);
    glVertex2f(0.97f, -0.075f);
    glVertex2f(0.60f, -0.075f);

    glEnd();

    glBegin(GL_TRIANGLES);

    glColor3f(
        0.55f * shade,
        0.58f * shade,
        0.65f * shade
    );

    glVertex2f(0.568f, -0.07f);
    glVertex2f(0.996f, -0.07f);
    glVertex2f(0.784f, 0.17f);

    glEnd();

    // Doors
    glBegin(GL_QUADS);

    glColor3f(0.42f * shade, 0.22f * shade, 0.12f * shade);

    glVertex2f(0.29f, -0.50f);
    glVertex2f(0.384f, -0.50f);
    glVertex2f(0.384f, -0.28f);
    glVertex2f(0.29f, -0.28f);

    glVertex2f(0.66f, -0.45f);
    glVertex2f(0.752f, -0.45f);
    glVertex2f(0.752f, -0.23f);
    glVertex2f(0.66f, -0.23f);

    glEnd();

    // Windows
    glBegin(GL_QUADS);

    if (mode == 2 || mode == 4)
        glColor3f(1.0f, 0.82f, 0.20f);
    else
        glColor3f(0.25f, 0.55f, 0.85f);

    glVertex2f(0.15f, -0.3875f);
    glVertex2f(0.25f, -0.3875f);
    glVertex2f(0.25f, -0.2625f);
    glVertex2f(0.15f, -0.2625f);

    glVertex2f(0.81f, -0.3125f);
    glVertex2f(0.904f, -0.3125f);
    glVertex2f(0.904f, -0.1875f);
    glVertex2f(0.81f, -0.1875f);

    glEnd();
}


// ================= KHORGADA =================

void drawKhorgada()
{
    glBegin(GL_QUADS);

    glColor3f(0.48f * shade, 0.30f * shade, 0.12f * shade);

    glVertex2f(0.57f, -0.5375f);
    glVertex2f(0.67f, -0.5375f);
    glVertex2f(0.67f, -0.475f);
    glVertex2f(0.57f, -0.475f);

    glEnd();

    glBegin(GL_POLYGON);

    glColor3f(0.78f * shade, 0.62f * shade, 0.25f * shade);

    glVertex2f(0.55f, -0.475f);
    glVertex2f(0.56f, -0.3875f);
    glVertex2f(0.58f, -0.30f);
    glVertex2f(0.62f, -0.2375f);
    glVertex2f(0.66f, -0.30f);
    glVertex2f(0.68f, -0.3875f);
    glVertex2f(0.69f, -0.475f);

    glEnd();

    // Straw lines
    glColor3f(0.92f * shade, 0.78f * shade, 0.38f * shade);

    glBegin(GL_LINES);

    glVertex2f(0.62f, -0.25f);
    glVertex2f(0.57f, -0.4625f);

    glVertex2f(0.62f, -0.25f);
    glVertex2f(0.60f, -0.475f);

    glVertex2f(0.62f, -0.25f);
    glVertex2f(0.63f, -0.475f);

    glVertex2f(0.62f, -0.25f);
    glVertex2f(0.66f, -0.4625f);

    glVertex2f(0.62f, -0.25f);
    glVertex2f(0.68f, -0.45f);

    glEnd();
}


// ================= VILLAGERS =================

void drawVillagers()
{
    glBegin(GL_QUADS);

    // Person 1
    glColor3f(0.85f, 0.28f, 0.22f);

    glVertex2f(0.208f, -0.6625f);
    glVertex2f(0.252f, -0.6625f);
    glVertex2f(0.248f, -0.5575f);
    glVertex2f(0.212f, -0.5575f);

    // Person 2
    glColor3f(0.20f, 0.48f, 0.80f);

    glVertex2f(0.708f, -0.6375f);
    glVertex2f(0.752f, -0.6375f);
    glVertex2f(0.748f, -0.5325f);
    glVertex2f(0.712f, -0.5325f);

    // Person 3
    glColor3f(0.88f, 0.76f, 0.22f);

    glVertex2f(-0.732f, -0.6375f);
    glVertex2f(-0.688f, -0.6375f);
    glVertex2f(-0.692f, -0.5325f);
    glVertex2f(-0.728f, -0.5325f);

    glEnd();

    // Heads
    glBegin(GL_QUADS);

    glColor3f(0.76f, 0.56f, 0.40f);

    glVertex2f(0.21f, -0.53f);
    glVertex2f(0.25f, -0.53f);
    glVertex2f(0.25f, -0.48f);
    glVertex2f(0.21f, -0.48f);

    glVertex2f(0.71f, -0.505f);
    glVertex2f(0.75f, -0.505f);
    glVertex2f(0.75f, -0.455f);
    glVertex2f(0.71f, -0.455f);

    glVertex2f(-0.73f, -0.505f);
    glVertex2f(-0.69f, -0.505f);
    glVertex2f(-0.69f, -0.455f);
    glVertex2f(-0.73f, -0.455f);

    glEnd();

    // Legs
    glColor3f(0.20f, 0.15f, 0.10f);

    glBegin(GL_LINES);

    glVertex2f(0.216f, -0.6625f);
    glVertex2f(0.21f, -0.7375f);

    glVertex2f(0.244f, -0.6625f);
    glVertex2f(0.25f, -0.7375f);

    glVertex2f(0.716f, -0.6375f);
    glVertex2f(0.71f, -0.7125f);

    glVertex2f(0.744f, -0.6375f);
    glVertex2f(0.75f, -0.7125f);

    glVertex2f(-0.724f, -0.6375f);
    glVertex2f(-0.73f, -0.7125f);

    glVertex2f(-0.696f, -0.6375f);
    glVertex2f(-0.69f, -0.7125f);

    glEnd();
}


// ================= RAIN PERSON =================

void drawRainPerson()
{
    glBegin(GL_QUADS);

    glColor3f(0.20f, 0.48f, 0.80f);

    glVertex2f(0.538f, -0.6625f);
    glVertex2f(0.582f, -0.6625f);
    glVertex2f(0.578f, -0.5575f);
    glVertex2f(0.542f, -0.5575f);

    // Head
    glColor3f(0.76f, 0.56f, 0.40f);

    glVertex2f(0.54f, -0.53f);
    glVertex2f(0.58f, -0.53f);
    glVertex2f(0.58f, -0.48f);
    glVertex2f(0.54f, -0.48f);

    // Arms
    glVertex2f(0.542f, -0.57f);
    glVertex2f(0.554f, -0.57f);
    glVertex2f(0.50f, -0.4625f);
    glVertex2f(0.488f, -0.4625f);

    glVertex2f(0.578f, -0.57f);
    glVertex2f(0.566f, -0.57f);
    glVertex2f(0.62f, -0.4625f);
    glVertex2f(0.632f, -0.4625f);

    glEnd();

    // Legs
    glColor3f(0.20f, 0.15f, 0.10f);

    glBegin(GL_LINES);

    glVertex2f(0.55f, -0.6625f);
    glVertex2f(0.545f, -0.7375f);

    glVertex2f(0.57f, -0.6625f);
    glVertex2f(0.575f, -0.7375f);

    glEnd();

    // Smile
    glColor3f(0.10f, 0.05f, 0.05f);

    glBegin(GL_LINES);

    glVertex2f(0.55f, -0.5025f);
    glVertex2f(0.56f, -0.515f);

    glVertex2f(0.56f, -0.515f);
    glVertex2f(0.57f, -0.5025f);

    glEnd();
}


// ================= STATIONARY BOAT =================

void drawBoat()
{
    // Wooden stick
    glBegin(GL_QUADS);

    glColor3f(0.30f * shade, 0.18f * shade, 0.08f * shade);

    glVertex2f(-0.38f, -0.60f);
    glVertex2f(-0.364f, -0.60f);
    glVertex2f(-0.364f, -0.30f);
    glVertex2f(-0.38f, -0.30f);

    glEnd();

    // Rope
    glColor3f(0.45f * shade, 0.32f * shade, 0.15f * shade);

    glBegin(GL_LINES);

    glVertex2f(-0.372f, -0.3875f);
    glVertex2f(-0.31f, -0.425f);

    glEnd();

    glPushMatrix();

    glTranslatef(0.0f, boatPos * 0.25f, 0.0f);

    // Hull
    glBegin(GL_POLYGON);

    glColor3f(0.45f * shade, 0.25f * shade, 0.12f * shade);

    glVertex2f(-0.31f, -0.4125f);
    glVertex2f(-0.11f, -0.4125f);
    glVertex2f(-0.14f, -0.4875f);
    glVertex2f(-0.28f, -0.4875f);

    glEnd();

    // Border
    glBegin(GL_QUADS);

    glColor3f(0.70f * shade, 0.20f * shade, 0.10f * shade);

    glVertex2f(-0.31f, -0.4125f);
    glVertex2f(-0.11f, -0.4125f);
    glVertex2f(-0.12f, -0.425f);
    glVertex2f(-0.30f, -0.425f);

    glEnd();

    // Mast
    glBegin(GL_QUADS);

    glColor3f(0.25f * shade, 0.15f * shade, 0.07f * shade);

    glVertex2f(-0.224f, -0.4625f);
    glVertex2f(-0.21f, -0.4625f);
    glVertex2f(-0.21f, -0.2125f);
    glVertex2f(-0.224f, -0.2125f);

    glEnd();

    // Sail
    glBegin(GL_TRIANGLES);

    glColor3f(0.95f * shade, 0.93f * shade, 0.88f * shade);

    glVertex2f(-0.21f, -0.4125f);
    glVertex2f(-0.21f, -0.2375f);
    glVertex2f(-0.13f, -0.40f);

    glEnd();

    glPopMatrix();
}


// ================= MOVING BOAT =================

void drawMovingBoat()
{
    glPushMatrix();

    glTranslatef(
        -0.06f + movingBoatPos * 0.30f,
        0.075f + movingBoatPos * 0.28f,
        0.0f
    );

    // Hull
    glBegin(GL_POLYGON);

    glColor3f(0.48f, 0.26f, 0.12f);

    glVertex2f(-0.088f, 0.0069f);
    glVertex2f(0.088f, 0.0069f);
    glVertex2f(0.066f, -0.0413f);
    glVertex2f(-0.066f, -0.0413f);

    glEnd();

    // Red border
    glBegin(GL_QUADS);

    glColor3f(0.65f, 0.18f, 0.08f);

    glVertex2f(-0.088f, 0.0069f);
    glVertex2f(0.088f, 0.0069f);
    glVertex2f(0.077f, 0.00f);
    glVertex2f(-0.077f, 0.00f);

    glEnd();

    // Mast
    glBegin(GL_QUADS);

    glColor3f(0.25f, 0.14f, 0.07f);

    glVertex2f(-0.0055f, -0.0275f);
    glVertex2f(0.0033f, -0.0275f);
    glVertex2f(0.0033f, 0.1512f);
    glVertex2f(-0.0055f, 0.1512f);

    glEnd();

    // Sail
    glBegin(GL_TRIANGLES);

    glColor3f(0.95f, 0.90f, 0.75f);

    glVertex2f(0.0055f, 0.0138f);
    glVertex2f(0.0055f, 0.1375f);
    glVertex2f(0.066f, 0.0206f);

    glEnd();

    // Cabin
    glBegin(GL_QUADS);

    glColor3f(0.80f, 0.62f, 0.35f);

    glVertex2f(-0.066f, 0.0069f);
    glVertex2f(-0.022f, 0.0069f);
    glVertex2f(-0.022f, 0.0413f);
    glVertex2f(-0.066f, 0.0413f);

    glEnd();

    // Cabin roof
    glBegin(GL_TRIANGLES);

    glColor3f(0.50f, 0.25f, 0.10f);

    glVertex2f(-0.0715f, 0.0413f);
    glVertex2f(-0.0165f, 0.0413f);
    glVertex2f(-0.044f, 0.0688f);

    glEnd();

    glPopMatrix();
}


// ================= FIREFLIES =================

void drawFireflies()
{
    glPushMatrix();

    glTranslatef(fireflyPos, 0.0f, 0.0f);

    // Yellow glow
    glColor3f(0.65f, 0.60f, 0.08f);

    glBegin(GL_QUADS);

    glVertex2f(-0.876f, -0.645f);
    glVertex2f(-0.844f, -0.645f);
    glVertex2f(-0.844f, -0.605f);
    glVertex2f(-0.876f, -0.605f);

    glVertex2f(-0.756f, -0.795f);
    glVertex2f(-0.724f, -0.795f);
    glVertex2f(-0.724f, -0.755f);
    glVertex2f(-0.756f, -0.755f);

    glVertex2f(0.084f, -0.82f);
    glVertex2f(0.116f, -0.82f);
    glVertex2f(0.116f, -0.78f);
    glVertex2f(0.084f, -0.78f);

    glVertex2f(0.624f, -0.67f);
    glVertex2f(0.656f, -0.67f);
    glVertex2f(0.656f, -0.63f);
    glVertex2f(0.624f, -0.63f);

    glVertex2f(0.804f, -0.77f);
    glVertex2f(0.836f, -0.77f);
    glVertex2f(0.836f, -0.73f);
    glVertex2f(0.804f, -0.73f);

    glEnd();

    // Bright centers
    glColor3f(1.0f, 1.0f, 0.35f);

    glBegin(GL_QUADS);

    glVertex2f(-0.868f, -0.635f);
    glVertex2f(-0.852f, -0.635f);
    glVertex2f(-0.852f, -0.615f);
    glVertex2f(-0.868f, -0.615f);

    glVertex2f(-0.748f, -0.785f);
    glVertex2f(-0.732f, -0.785f);
    glVertex2f(-0.732f, -0.765f);
    glVertex2f(-0.748f, -0.765f);

    glVertex2f(0.092f, -0.81f);
    glVertex2f(0.108f, -0.81f);
    glVertex2f(0.108f, -0.79f);
    glVertex2f(0.092f, -0.79f);

    glVertex2f(0.632f, -0.66f);
    glVertex2f(0.648f, -0.66f);
    glVertex2f(0.648f, -0.64f);
    glVertex2f(0.632f, -0.64f);

    glVertex2f(0.812f, -0.76f);
    glVertex2f(0.828f, -0.76f);
    glVertex2f(0.828f, -0.74f);
    glVertex2f(0.812f, -0.74f);

    glEnd();

    glPopMatrix();
}


// ================= KASHFUL =================

void drawKashful()
{
    // First group
    glPushMatrix();

    glTranslatef(-0.76f, -0.70f, 0.0f);
    glRotatef(flowerAngle, 0.0f, 0.0f, 1.0f);

    glColor3f(0.10f, 0.28f, 0.10f);

    glBegin(GL_LINES);

    glVertex2f(0.00f, 0.00f);
    glVertex2f(0.00f, 0.25f);

    glVertex2f(0.04f, 0.00f);
    glVertex2f(0.05f, 0.2125f);

    glVertex2f(-0.04f, 0.00f);
    glVertex2f(-0.05f, 0.1875f);

    glEnd();

    glColor3f(0.75f, 0.75f, 0.70f);

    glBegin(GL_POLYGON);

    glVertex2f(-0.024f, 0.25f);
    glVertex2f(-0.02f, 0.30f);
    glVertex2f(0.00f, 0.3625f);
    glVertex2f(0.02f, 0.30f);
    glVertex2f(0.024f, 0.25f);

    glEnd();

    glBegin(GL_POLYGON);

    glVertex2f(0.03f, 0.2125f);
    glVertex2f(0.03f, 0.2625f);
    glVertex2f(0.05f, 0.325f);
    glVertex2f(0.07f, 0.2625f);
    glVertex2f(0.07f, 0.2125f);

    glEnd();

    glPopMatrix();

    // Second group
    glPushMatrix();

    glTranslatef(0.04f, -0.80f, 0.0f);
    glRotatef(-flowerAngle, 0.0f, 0.0f, 1.0f);

    glColor3f(0.10f, 0.28f, 0.10f);

    glBegin(GL_LINES);

    glVertex2f(0.00f, 0.00f);
    glVertex2f(0.00f, 0.225f);

    glVertex2f(0.04f, 0.00f);
    glVertex2f(0.05f, 0.1875f);

    glEnd();

    glColor3f(0.75f, 0.75f, 0.70f);

    glBegin(GL_POLYGON);

    glVertex2f(-0.02f, 0.225f);
    glVertex2f(-0.016f, 0.275f);
    glVertex2f(0.00f, 0.3375f);
    glVertex2f(0.016f, 0.275f);
    glVertex2f(0.02f, 0.225f);

    glEnd();

    glPopMatrix();
}


// ================= COW =================

void drawCow()
{
    glPushMatrix();

    glTranslatef(-0.86f, -0.225f, 0.0f);

    // Legs
    glBegin(GL_QUADS);

    glColor3f(0.88f * shade, 0.85f * shade, 0.78f * shade);

    glVertex2f(-0.11f, 0.00f);
    glVertex2f(-0.09f, 0.00f);
    glVertex2f(-0.09f, 0.10f);
    glVertex2f(-0.11f, 0.10f);

    glVertex2f(-0.068f, 0.00f);
    glVertex2f(-0.048f, 0.00f);
    glVertex2f(-0.048f, 0.10f);
    glVertex2f(-0.068f, 0.10f);

    glVertex2f(0.048f, 0.00f);
    glVertex2f(0.068f, 0.00f);
    glVertex2f(0.068f, 0.10f);
    glVertex2f(0.048f, 0.10f);

    glVertex2f(0.08f, 0.00f);
    glVertex2f(0.10f, 0.00f);
    glVertex2f(0.10f, 0.10f);
    glVertex2f(0.08f, 0.10f);

    // Body
    glColor3f(0.95f * shade, 0.93f * shade, 0.88f * shade);

    glVertex2f(-0.124f, 0.095f);
    glVertex2f(0.11f, 0.095f);
    glVertex2f(0.11f, 0.22f);
    glVertex2f(-0.124f, 0.22f);

    // Patches
    glColor3f(0.35f * shade, 0.20f * shade, 0.10f * shade);

    glVertex2f(-0.09f, 0.145f);
    glVertex2f(-0.024f, 0.145f);
    glVertex2f(-0.024f, 0.22f);
    glVertex2f(-0.09f, 0.22f);

    glVertex2f(0.024f, 0.095f);
    glVertex2f(0.076f, 0.095f);
    glVertex2f(0.076f, 0.1625f);
    glVertex2f(0.024f, 0.1625f);

    glEnd();

    // Head
    glBegin(GL_POLYGON);

    glColor3f(0.95f * shade, 0.93f * shade, 0.88f * shade);

    glVertex2f(0.10f, 0.13f);
    glVertex2f(0.11f, 0.23f);
    glVertex2f(0.16f, 0.25f);
    glVertex2f(0.20f, 0.21f);
    glVertex2f(0.21f, 0.15f);
    glVertex2f(0.17f, 0.125f);

    glEnd();

    // Muzzle and eye
    glBegin(GL_QUADS);

    glColor3f(0.90f * shade, 0.60f * shade, 0.60f * shade);

    glVertex2f(0.18f, 0.13f);
    glVertex2f(0.212f, 0.1375f);
    glVertex2f(0.21f, 0.185f);
    glVertex2f(0.18f, 0.18f);

    glColor3f(0.05f, 0.05f, 0.05f);

    glVertex2f(0.156f, 0.205f);
    glVertex2f(0.166f, 0.205f);
    glVertex2f(0.166f, 0.2175f);
    glVertex2f(0.156f, 0.2175f);

    glEnd();

    // Horn
    glBegin(GL_TRIANGLES);

    glColor3f(0.85f * shade, 0.80f * shade, 0.60f * shade);

    glVertex2f(0.124f, 0.2375f);
    glVertex2f(0.14f, 0.2425f);
    glVertex2f(0.124f, 0.2875f);

    glEnd();

    // Moving tail
    glPushMatrix();

    glTranslatef(-0.124f, 0.205f, 0.0f);
    glRotatef(flowerAngle, 0.0f, 0.0f, 1.0f);

    glColor3f(0.35f * shade, 0.20f * shade, 0.10f * shade);

    glBegin(GL_LINES);

    glVertex2f(0.00f, 0.00f);
    glVertex2f(-0.024f, -0.10f);

    glEnd();

    glPopMatrix();

    glPopMatrix();
}


// ================= DUCK =================

void drawOneDuck()
{
    glBegin(GL_TRIANGLES);

    glColor3f(0.92f * shade, 0.92f * shade, 0.90f * shade);

    glVertex2f(-0.06f, 0.025f);
    glVertex2f(-0.084f, 0.065f);
    glVertex2f(-0.04f, 0.06f);

    // Beak
    glColor3f(0.95f * shade, 0.55f * shade, 0.10f * shade);

    glVertex2f(0.066f, 0.115f);
    glVertex2f(0.066f, 0.095f);
    glVertex2f(0.092f, 0.10f);

    glEnd();

    // Body
    glBegin(GL_POLYGON);

    glColor3f(0.95f * shade, 0.95f * shade, 0.92f * shade);

    glVertex2f(-0.06f, 0.025f);
    glVertex2f(-0.04f, 0.00f);
    glVertex2f(0.03f, 0.00f);
    glVertex2f(0.056f, 0.025f);
    glVertex2f(0.044f, 0.055f);
    glVertex2f(0.00f, 0.065f);
    glVertex2f(-0.04f, 0.06f);

    glEnd();

    // Neck
    glBegin(GL_QUADS);

    glVertex2f(0.028f, 0.045f);
    glVertex2f(0.052f, 0.045f);
    glVertex2f(0.052f, 0.095f);
    glVertex2f(0.032f, 0.095f);

    glEnd();

    // Head
    glBegin(GL_POLYGON);

    glVertex2f(0.028f, 0.095f);
    glVertex2f(0.036f, 0.125f);
    glVertex2f(0.056f, 0.13f);
    glVertex2f(0.068f, 0.11f);
    glVertex2f(0.06f, 0.09f);

    glEnd();

    // Eye
    glBegin(GL_QUADS);

    glColor3f(0.05f, 0.05f, 0.05f);

    glVertex2f(0.052f, 0.115f);
    glVertex2f(0.058f, 0.115f);
    glVertex2f(0.058f, 0.1225f);
    glVertex2f(0.052f, 0.1225f);

    glEnd();
}


// ================= DUCKS =================

void drawDucks()
{
    glPushMatrix();

    glTranslatef(-0.48f, -0.75f + boatPos * 0.25f, 0.0f);

    drawOneDuck();

    glPopMatrix();

    glPushMatrix();

    glTranslatef(-0.24f, -0.775f - boatPos * 0.25f, 0.0f);

    drawOneDuck();

    glPopMatrix();
}


// ================= RAIN BAND =================

void drawRainBand()
{
    glBegin(GL_LINES);

    glVertex2f(-0.97f, 0.175f);
    glVertex2f(-0.994f, 0.10f);

    glVertex2f(-0.87f, 0.0875f);
    glVertex2f(-0.894f, 0.0125f);

    glVertex2f(-0.77f, 0.1875f);
    glVertex2f(-0.794f, 0.1125f);

    glVertex2f(-0.67f, 0.0625f);
    glVertex2f(-0.694f, -0.0125f);

    glVertex2f(-0.57f, 0.1625f);
    glVertex2f(-0.594f, 0.0875f);

    glVertex2f(-0.47f, 0.0375f);
    glVertex2f(-0.494f, -0.0375f);

    glVertex2f(-0.37f, 0.175f);
    glVertex2f(-0.394f, 0.10f);

    glVertex2f(-0.27f, 0.075f);
    glVertex2f(-0.294f, 0.00f);

    glVertex2f(-0.17f, 0.1875f);
    glVertex2f(-0.194f, 0.1125f);

    glVertex2f(-0.07f, 0.05f);
    glVertex2f(-0.094f, -0.025f);

    glVertex2f(0.03f, 0.1625f);
    glVertex2f(0.006f, 0.0875f);

    glVertex2f(0.13f, 0.0625f);
    glVertex2f(0.106f, -0.0125f);

    glVertex2f(0.23f, 0.175f);
    glVertex2f(0.206f, 0.10f);

    glVertex2f(0.33f, 0.0375f);
    glVertex2f(0.306f, -0.0375f);

    glVertex2f(0.43f, 0.1875f);
    glVertex2f(0.406f, 0.1125f);

    glVertex2f(0.53f, 0.075f);
    glVertex2f(0.506f, 0.00f);

    glVertex2f(0.63f, 0.1625f);
    glVertex2f(0.606f, 0.0875f);

    glVertex2f(0.73f, 0.05f);
    glVertex2f(0.706f, -0.025f);

    glVertex2f(0.83f, 0.175f);
    glVertex2f(0.806f, 0.10f);

    glVertex2f(0.93f, 0.0625f);
    glVertex2f(0.906f, -0.0125f);

    glEnd();
}


// ================= FULL RAIN =================

void drawRain()
{
    glColor3f(0.70f, 0.82f, 0.95f);

    glPushMatrix();

    glTranslatef(0.0f, rainPos, 0.0f);

    glPushMatrix();
    glTranslatef(0.0f, 1.0f, 0.0f);
    drawRainBand();
    glPopMatrix();

    glPushMatrix();
    glTranslatef(0.0f, 0.8f, 0.0f);
    drawRainBand();
    glPopMatrix();

    glPushMatrix();
    glTranslatef(0.0f, 0.6f, 0.0f);
    drawRainBand();
    glPopMatrix();

    glPushMatrix();
    glTranslatef(0.0f, 0.4f, 0.0f);
    drawRainBand();
    glPopMatrix();

    glPushMatrix();
    glTranslatef(0.0f, 0.2f, 0.0f);
    drawRainBand();
    glPopMatrix();

    drawRainBand();

    glPushMatrix();
    glTranslatef(0.0f, -0.2f, 0.0f);
    drawRainBand();
    glPopMatrix();

    glPushMatrix();
    glTranslatef(0.0f, -0.4f, 0.0f);
    drawRainBand();
    glPopMatrix();

    glPushMatrix();
    glTranslatef(0.0f, -0.6f, 0.0f);
    drawRainBand();
    glPopMatrix();

    glPushMatrix();
    glTranslatef(0.0f, -0.8f, 0.0f);
    drawRainBand();
    glPopMatrix();

    glPushMatrix();
    glTranslatef(0.0f, -1.0f, 0.0f);
    drawRainBand();
    glPopMatrix();

    glPopMatrix();
}


// ================= DISPLAY =================

void display()
{
    if (mode == 1)
    {
        glClearColor(0.30f, 0.40f, 0.50f, 1.0f);
        shade = 0.65f;
    }
    else if (mode == 2)
    {
        glClearColor(0.025f, 0.035f, 0.085f, 1.0f);
        shade = 0.30f;
    }
    else if (mode == 3)
    {
        glClearColor(0.42f, 0.78f, 0.99f, 1.0f);
        shade = 1.0f;
    }
    else
    {
        glClearColor(0.035f, 0.055f, 0.12f, 1.0f);
        shade = 0.38f;
    }

    glClear(GL_COLOR_BUFFER_BIT);
    glLoadIdentity();

    // Sky
    if (mode == 3)
    {
        drawSun();
    }
    else if (mode == 2 || mode == 4)
    {
        drawStars();
        drawMoon();
    }

    drawClouds();

    if (mode == 3)
        drawBirds();

    // Village
    drawForest();
    drawGround();
    drawRiver();

    if (mode == 1 || mode == 3)
        drawDucks();

    drawPalmTree();

    if (mode == 3)
        drawCow();

    if (mode == 4)
        drawKolosh();

    drawHouses();

    if (mode == 3 || mode == 4)
        drawKhorgada();

    if (mode == 1)
        drawRainPerson();

    if (mode == 3)
        drawVillagers();

    drawBoat();

    if (mode == 3)
        drawMovingBoat();

    if (mode == 2 || mode == 4)
    {
        drawKashful();
        drawFireflies();
    }

    if (mode == 1 || mode == 2)
        drawRain();

    glFlush();
}


// ================= ARROW KEYS =================

void SpecialInput(int key, int x, int y)
{
    switch (key)
    {
        case GLUT_KEY_LEFT:
            if (mode == 1 || mode == 2)
                mode = 1;
            else
                mode = 3;
            break;

        case GLUT_KEY_RIGHT:
            if (mode == 1 || mode == 2)
                mode = 2;
            else
                mode = 4;
            break;

        case GLUT_KEY_UP:
            if (mode == 1)
                mode = 3;
            else if (mode == 3)
                mode = 1;
            else if (mode == 2)
                mode = 4;
            else
                mode = 2;
            break;

        case GLUT_KEY_DOWN:
            paused = !paused;
            break;
    }

    sound();
    glutPostRedisplay();
}


// ================= KEYBOARD =================

void KeyboardInput(unsigned char key, int x, int y)
{
    switch (key)
    {
        case 'd':
        case 'D':
            mode = (mode == 1 || mode == 2) ? 1 : 3;
            break;

        case 'r':
        case 'R':
            if (mode == 1)
                mode = 3;
            else if (mode == 3)
                mode = 1;
            else if (mode == 2)
                mode = 4;
            else
                mode = 2;
            break;

        case 'n':
        case 'N':
            mode = (mode == 1 || mode == 2) ? 2 : 4;
            break;

        case 'p':
        case 'P':
            paused = !paused;
            break;
    }

    sound();
    glutPostRedisplay();
}


// ================= MOUSE =================

void MouseInput(int button, int state, int x, int y)
{
    if (state == GLUT_DOWN)
    {
        if (button == GLUT_LEFT_BUTTON)
            birdSpeed = 0.024f;

        if (button == GLUT_RIGHT_BUTTON)
            birdSpeed = 0.006f;
    }

    glutPostRedisplay();
}


// ================= MAIN =================

int main(int argc, char** argv)
{
    glutInit(&argc, argv);

    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);

    glutInitWindowSize(800, 640);
    glutInitWindowPosition(50, 50);

    glutCreateWindow("Bangladesh Village Scenario");

    glutDisplayFunc(display);
    glutKeyboardFunc(KeyboardInput);
    glutMouseFunc(MouseInput);
    glutSpecialFunc(SpecialInput);

    glutTimerFunc(100, update, 0);

    sound();

    glutMainLoop();

    return 0;
}
