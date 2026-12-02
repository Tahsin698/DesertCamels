

#include <GL/glut.h>
#include <algorithm>
#include <cmath>
#include <cstdlib>

namespace
{
constexpr float worldWidth = 1100.0f;
constexpr float worldHeight = 720.0f;
constexpr float pi = 3.14159265358979323846f;
float animationTime = 0.0f;

struct Color
{
    float r;
    float g;
    float b;
};

void setColor(const Color &color)
{
    glColor3f(color.r, color.g, color.b);
}

void drawEllipse(float cx, float cy, float rx, float ry, int segments = 48)
{
    glBegin(GL_TRIANGLE_FAN);
    glVertex2f(cx, cy);
    for (int i = 0; i <= segments; ++i)
    {
        const float angle = 2.0f * pi * static_cast<float>(i) / segments;
        glVertex2f(cx + std::cos(angle) * rx, cy + std::sin(angle) * ry);
    }
    glEnd();
}

void drawPolygon(const float *points, int count, const Color &color)
{
    setColor(color);
    glBegin(GL_POLYGON);
    for (int i = 0; i < count; ++i)
    {
        glVertex2f(points[i * 2], points[i * 2 + 1]);
    }
    glEnd();
}

float duneHeight(float x, float base, float amplitude, float phase)
{
    return base + amplitude * (0.5f + 0.5f * std::sin((x / worldWidth) * 2.0f * pi + phase));
}

void drawDune(float base, float amplitude, float phase, const Color &color)
{
    setColor(color);
    glBegin(GL_POLYGON);
    glVertex2f(0.0f, 0.0f);
    glVertex2f(0.0f, duneHeight(0.0f, base, amplitude, phase));
    for (float x = 10.0f; x <= worldWidth; x += 10.0f)
    {
        glVertex2f(x, duneHeight(x, base, amplitude, phase));
    }
    glVertex2f(worldWidth, 0.0f);
    glEnd();
}

void drawCloud(float x, float y, float scale)
{
    glColor4f(1.0f, 0.83f, 0.66f, 0.48f);
    drawEllipse(x, y, 34.0f * scale, 12.0f * scale);
    drawEllipse(x - 23.0f * scale, y + 4.0f * scale, 20.0f * scale, 12.0f * scale);
    drawEllipse(x + 15.0f * scale, y + 8.0f * scale, 24.0f * scale, 15.0f * scale);
}

void drawSky()
{
    glBegin(GL_QUADS);
    glColor3f(0.19f, 0.18f, 0.34f);
    glVertex2f(0.0f, worldHeight);
    glVertex2f(worldWidth, worldHeight);
    glColor3f(0.97f, 0.49f, 0.31f);
    glVertex2f(worldWidth, 235.0f);
    glVertex2f(0.0f, 235.0f);
    glEnd();

    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glColor4f(1.0f, 0.68f, 0.31f, 0.12f);
    drawEllipse(845.0f, 490.0f, 135.0f, 135.0f);
    glColor4f(1.0f, 0.74f, 0.38f, 0.2f);
    drawEllipse(845.0f, 490.0f, 105.0f, 105.0f);
    setColor({1.0f, 0.83f, 0.48f});
    drawEllipse(845.0f, 490.0f, 73.0f, 73.0f);

    drawCloud(330.0f, 550.0f, 1.0f);
    drawCloud(535.0f, 610.0f, 0.65f);

    glDisable(GL_BLEND);
}

void drawPyramid(float x, float base, float width, float height)
{
    const float leftSide[] = {
        x - width * 0.5f, base,
        x, base + height,
        x, base,
    };
    const float rightSide[] = {
        x, base,
        x, base + height,
        x + width * 0.5f, base,
    };
    drawPolygon(leftSide, 3, {0.72f, 0.36f, 0.22f});
    drawPolygon(rightSide, 3, {0.49f, 0.25f, 0.2f});
}

void drawCactus(float x, float base, float scale)
{
    const Color green = {0.19f, 0.32f, 0.22f};
    setColor(green);
    glBegin(GL_QUADS);
    glVertex2f(x - 7.0f * scale, base);
    glVertex2f(x + 7.0f * scale, base);
    glVertex2f(x + 7.0f * scale, base + 82.0f * scale);
    glVertex2f(x - 7.0f * scale, base + 82.0f * scale);
    glEnd();

    glBegin(GL_POLYGON);
    glVertex2f(x - 7.0f * scale, base + 45.0f * scale);
    glVertex2f(x - 29.0f * scale, base + 45.0f * scale);
    glVertex2f(x - 29.0f * scale, base + 62.0f * scale);
    glVertex2f(x - 19.0f * scale, base + 62.0f * scale);
    glVertex2f(x - 19.0f * scale, base + 54.0f * scale);
    glVertex2f(x - 7.0f * scale, base + 54.0f * scale);
    glEnd();

    glBegin(GL_POLYGON);
    glVertex2f(x + 7.0f * scale, base + 32.0f * scale);
    glVertex2f(x + 24.0f * scale, base + 32.0f * scale);
    glVertex2f(x + 24.0f * scale, base + 53.0f * scale);
    glVertex2f(x + 14.0f * scale, base + 53.0f * scale);
    glVertex2f(x + 14.0f * scale, base + 42.0f * scale);
    glVertex2f(x + 7.0f * scale, base + 42.0f * scale);
    glEnd();
}

void drawLimb(float x1, float y1, float x2, float y2, float x3, float y3, float thickness, const Color &color)
{
    setColor(color);
    glLineWidth(thickness);
    glBegin(GL_LINES);
    glVertex2f(x1, y1);
    glVertex2f(x2, y2);
    glVertex2f(x2, y2);
    glVertex2f(x3, y3);
    glEnd();
    drawEllipse(x2, y2, thickness * 0.58f, thickness * 0.58f, 20);
    glLineWidth(1.0f);
}

void drawCamel(float x, float ground, float scale, const Color &fur, float walkPhase)
{
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glColor4f(0.16f, 0.08f, 0.07f, 0.25f);
    drawEllipse(x + 59.0f * scale, ground + 3.0f * scale, 70.0f * scale, 8.0f * scale);
    glDisable(GL_BLEND);

    const float bodyBob = std::sin(walkPhase * 2.0f) * 2.5f * scale;
    glPushMatrix();
    glTranslatef(0.0f, bodyBob, 0.0f);

    const Color legs = {fur.r * 0.8f, fur.g * 0.8f, fur.b * 0.8f};
    const float legWidth = 9.0f * scale;
    const float stride = std::sin(walkPhase) * 14.0f;
    const float lift = std::max(0.0f, std::cos(walkPhase)) * 12.0f;
    drawLimb(x + 28.0f * scale, ground + 66.0f * scale,
             x + (23.0f + stride * 0.5f) * scale, ground + (30.0f + lift * 0.5f) * scale,
             x + (18.0f + stride) * scale, ground + (2.0f + lift) * scale, legWidth, legs);
    drawLimb(x + 49.0f * scale, ground + 64.0f * scale,
             x + (44.0f - stride * 0.5f) * scale, ground + (31.0f + lift * 0.5f) * scale,
             x + (48.0f - stride) * scale, ground + (2.0f + lift) * scale, legWidth, legs);
    drawLimb(x + 84.0f * scale, ground + 66.0f * scale,
             x + (89.0f - stride * 0.5f) * scale, ground + (30.0f + lift * 0.5f) * scale,
             x + (95.0f - stride) * scale, ground + (2.0f + lift) * scale, legWidth, legs);
    drawLimb(x + 101.0f * scale, ground + 64.0f * scale,
             x + (106.0f + stride * 0.5f) * scale, ground + (32.0f + lift * 0.5f) * scale,
             x + (102.0f + stride) * scale, ground + (2.0f + lift) * scale, legWidth, legs);

    setColor(fur);
    drawEllipse(x + 62.0f * scale, ground + 82.0f * scale, 61.0f * scale, 30.0f * scale);
    drawEllipse(x + 61.0f * scale, ground + 117.0f * scale, 26.0f * scale, 34.0f * scale);

    const float neck[] = {
        x + 96.0f * scale, ground + 105.0f * scale,
        x + 114.0f * scale, ground + 98.0f * scale,
        x + 143.0f * scale, ground + 157.0f * scale,
        x + 158.0f * scale, ground + 164.0f * scale,
        x + 156.0f * scale, ground + 174.0f * scale,
        x + 140.0f * scale, ground + 178.0f * scale,
        x + 129.0f * scale, ground + 165.0f * scale,
        x + 108.0f * scale, ground + 124.0f * scale,
    };
    glBegin(GL_POLYGON);
    for (int i = 0; i < 8; ++i)
    {
        glVertex2f(neck[i * 2] * 1.0f, neck[i * 2 + 1] * 1.0f);
    }
    glEnd();

    drawEllipse(x + 155.0f * scale, ground + 175.0f * scale, 18.0f * scale, 11.0f * scale);
    drawEllipse(x + 171.0f * scale, ground + 169.0f * scale, 10.0f * scale, 7.0f * scale);

    const float ears[] = {
        x + 144.0f * scale, ground + 179.0f * scale,
        x + 147.0f * scale, ground + 198.0f * scale,
        x + 155.0f * scale, ground + 183.0f * scale,
        x + 160.0f * scale, ground + 182.0f * scale,
        x + 168.0f * scale, ground + 197.0f * scale,
        x + 171.0f * scale, ground + 177.0f * scale,
    };
    glBegin(GL_TRIANGLES);
    for (int i = 0; i < 6; ++i)
    {
        glVertex2f(ears[i * 2] * 1.0f, ears[i * 2 + 1] * 1.0f);
    }
    glEnd();

    glColor3f(0.12f, 0.07f, 0.06f);
    drawEllipse(x + 160.0f * scale, ground + 178.0f * scale, 2.0f * scale, 2.0f * scale, 16);
    glLineWidth(3.0f * scale);
    glBegin(GL_LINES);
    glVertex2f(x + 8.0f * scale, ground + 94.0f * scale);
    glVertex2f(x - 5.0f * scale, ground + 82.0f * scale);
    glEnd();
    glLineWidth(1.0f);
    glPopMatrix();
}

void drawText(float x, float y, const char *text)
{
    glColor3f(1.0f, 0.88f, 0.68f);
    glRasterPos2f(x, y);
    while (*text)
    {
        glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, *text++);
    }
}

void display()
{
    animationTime = static_cast<float>(glutGet(GLUT_ELAPSED_TIME)) / 1000.0f;
    glClear(GL_COLOR_BUFFER_BIT);
    drawSky();

    drawPyramid(205.0f, 235.0f, 210.0f, 155.0f);
    drawPyramid(330.0f, 235.0f, 130.0f, 100.0f);
    drawDune(225.0f, 55.0f, -1.5f, {0.69f, 0.35f, 0.27f});
    drawDune(155.0f, 58.0f, 1.0f, {0.76f, 0.39f, 0.24f});
    drawDune(65.0f, 34.0f, -0.7f, {0.48f, 0.23f, 0.17f});

    drawCactus(105.0f, duneHeight(105.0f, 65.0f, 34.0f, -0.7f), 0.82f);
    drawCactus(1010.0f, duneHeight(1010.0f, 65.0f, 34.0f, -0.7f), 0.62f);

    const Color camelFur = {0.28f, 0.15f, 0.12f};
    const Color distantFur = {0.38f, 0.19f, 0.14f};
    const float caravanSpeed = 34.0f;
    const float camelPositions[] = {
        std::fmod(285.0f + 70.0f + animationTime * caravanSpeed, worldWidth + 220.0f) - 70.0f,
        std::fmod(620.0f + 70.0f + animationTime * caravanSpeed, worldWidth + 220.0f) - 70.0f,
        std::fmod(825.0f + 70.0f + animationTime * caravanSpeed, worldWidth + 220.0f) - 70.0f,
    };
    const float gaitSpeed = 7.0f;
    drawCamel(camelPositions[0], duneHeight(camelPositions[0], 65.0f, 34.0f, -0.7f),
              0.64f, distantFur, animationTime * gaitSpeed);
    drawCamel(camelPositions[1], duneHeight(camelPositions[1], 65.0f, 34.0f, -0.7f),
              1.12f, camelFur, animationTime * gaitSpeed + 1.2f);
    drawCamel(camelPositions[2], duneHeight(camelPositions[2], 65.0f, 34.0f, -0.7f),
              0.78f, distantFur, animationTime * gaitSpeed + 2.4f);

    drawText(36.0f, 675.0f, "DESERT CARAVAN");
    drawText(38.0f, 649.0f, "A quiet evening beneath the Sahara sun");

    glutSwapBuffers();
}

void update(int)
{
    glutPostRedisplay();
    glutTimerFunc(16, update, 0);
}

void reshape(int width, int height)
{
    glViewport(0, 0, width, height);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(0.0, worldWidth, 0.0, worldHeight);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
}

void keyboard(unsigned char key, int, int)
{
    if (key == 27)
    {
        std::exit(0);
    }
}
}

int main(int argc, char **argv)
{
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
    glutInitWindowSize(static_cast<int>(worldWidth), static_cast<int>(worldHeight));
    glutInitWindowPosition(100, 80);
    glutCreateWindow("Desert Camels - FreeGLUT");

    glClearColor(0.19f, 0.18f, 0.34f, 1.0f);
    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutKeyboardFunc(keyboard);
    glutTimerFunc(0, update, 0);
    glutMainLoop();
    return 0;
}
