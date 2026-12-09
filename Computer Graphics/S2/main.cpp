#include <iostream>
#include <cmath>
#include <cstdio>
#include <GL/gl.h>
#include <windows.h>
#include <GL/glut.h>
#include <cstring>

#define PI 3.14159265358979323846

// ==================== COMMON VARIABLES ====================
GLfloat position = 0.0f;
GLfloat speed = 1.0f;
bool isDay = false;
bool isNight = false;
bool isRain = false;
int currentScene = 0; // 0=cover, 1=instruction, 4=university, 3=college, 2=highschool, 5=primaryschool, 6=company
bool isSoundPlaying = false;
bool rainSoundStarted = false;
// ==================== COLLEGE SCENE VARIABLES ====================
float gSpeed = 3.0f;
int moveDir = 0;
float cloud1X = 150.0f, cloud2X = 650.0f, cloud3X = 980.0f;
float carRL1X = 1600.0f;
float carRL2X = 1600.0f + 250.0f;
float carLRX = -350.0f;
float stuX = 980.0f;
float stuY = 220.0f;
float walkPhase = 0.0f;
float swayT = 0.0f;

// ==================== HIGHSCHOOL SCENE VARIABLES ====================
float cloudOffset = 0.0;
float flagWave = 0.0;

// ==================== PRIMARY SCHOOL SCENE VARIABLES ====================
GLfloat cloud1 = -1.3f, cloud2 = -0.6f, cloud3 = 0.2f;
GLfloat cloudSpd1 = 0.0025f, cloudSpd2 = 0.0018f, cloudSpd3 = 0.0022f;
GLfloat studentWave = 0.0f;
GLfloat carLeft = -1.5f;
GLfloat carRight = 1.5f;
GLfloat carSpeed = 0.03f;

// ==================== COMPANY/OFFICE SCENE VARIABLES ====================
int timeOfDay = 0;   // 0 = day, 1 = night
int weather   = 0;   // 0 = clear, 1 = rain, 2 = snow
float rainY[120];
float snowY[120];
float lampGlowPhase = 0.0f;

// ==================== COMMON FUNCTIONS ====================
void init() {
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(0.0, 1600.0, 0.0, 1100.0);
    glMatrixMode(GL_MODELVIEW);

    // Initialize company scene particles
    for(int i=0;i<120;i++){
        rainY[i] = rand() % 300;
        snowY[i] = rand() % 300;
    }
}

void update(int value) {
    // University cloud movement
    if(position > 1300.0f)
        position = -800.0f;
    position = position + speed;

    // College scene updates
    if (moveDir == 0) {
        cloud1X -= 0.6f * gSpeed;
        cloud2X -= 0.45f * gSpeed;
        cloud3X -= 0.75f * gSpeed;
        if (cloud1X < -150) cloud1X = 1600 + 150;
        if (cloud2X < -150) cloud2X = 1600 + 220;
        if (cloud3X < -150) cloud3X = 1600 + 300;

        carRL1X -= 2.2f * gSpeed;
        carRL2X -= 1.6f * gSpeed;
        if (carRL1X < -260) carRL1X = 1600 + 50;
        if (carRL2X < -320) carRL2X = 1600 + 250;

        carLRX += 2.0f * gSpeed;
        if (carLRX > 1600 + 250) carLRX = -350;

        walkPhase += 0.22f;
        if (stuX > 660) {
            stuX -= 0.9f * gSpeed;
        } else {
            walkPhase *= 0.985f;
        }
        swayT += 0.05f;
    } else {
        cloud1X += 0.6f * gSpeed;
        cloud2X += 0.45f * gSpeed;
        cloud3X += 0.75f * gSpeed;
        if (cloud1X > 1600 + 150) cloud1X = -150;
        if (cloud2X > 1600 + 220) cloud2X = -150;
        if (cloud3X > 1600 + 300) cloud3X = -150;

        carRL1X += 2.2f * gSpeed;
        carRL2X += 1.6f * gSpeed;
        if (carRL1X > 1600 + 260) carRL1X = -260;
        if (carRL2X > 1600 + 320) carRL2X = -320;

        carLRX -= 2.0f * gSpeed;
        if (carLRX < -350) carLRX = 1600 + 250;

        walkPhase += 0.22f;
        if (stuX < 980) {
            stuX += 0.9f * gSpeed;
        } else {
            walkPhase *= 0.985f;
        }
        swayT += 0.05f;
    }

    // Highschool scene updates
    cloudOffset += 1.0;
    if (cloudOffset > 1600) cloudOffset = 0;
    flagWave += 0.12;

    // Primary School scene updates
    cloud1 += cloudSpd1;
    cloud2 += cloudSpd2;
    cloud3 += cloudSpd3;
    if(cloud1 > 1.4f) cloud1 = -1.6f;
    if(cloud2 > 1.4f) cloud2 = -1.6f;
    if(cloud3 > 1.4f) cloud3 = -1.6f;

    carLeft += carSpeed;
    carRight -= carSpeed;
    if(carLeft > 1.6f) carLeft = -1.6f;
    if(carRight < -1.6f) carRight = 1.6f;

    studentWave += 0.12f;

    // Company scene updates
    lampGlowPhase += 0.05f;

    glutPostRedisplay();
    glutTimerFunc(16, update, 0);
}

// ==================== COMPANY/OFFICE SCENE FUNCTIONS ====================
void drawFloorCompany() {
    float floorH = 160;
    float ROOM_W = 1100;
    float FRAME_T = 18;
    glColor3f(0.92f, 0.82f, 0.60f); // wood floor
    glBegin(GL_QUADS);
        glVertex2f(0, 0);
        glVertex2f(ROOM_W - FRAME_T*2, 0);
        glVertex2f(ROOM_W - FRAME_T*2, floorH);
        glVertex2f(0, floorH);
    glEnd();
}

void drawRoomFrame() {
    float x = 0;
    float y = 0;
    float w = 1100;
    float h = 800;
    float t = 18; // frame thickness

    /* ===== OUTER FRAME ===== */
    glColor3f(0.30f, 0.22f, 0.15f); // dark wood
    glBegin(GL_QUADS);

        // Bottom
        glVertex2f(x, y);
        glVertex2f(x + w, y);
        glVertex2f(x + w - t, y + t);
        glVertex2f(x + t, y + t);

        // Top
        glVertex2f(x, y + h);
        glVertex2f(x + w, y + h);
        glVertex2f(x + w - t, y + h - t);
        glVertex2f(x + t, y + h - t);

        // Left
        glVertex2f(x, y);
        glVertex2f(x + t, y + t);
        glVertex2f(x + t, y + h - t);
        glVertex2f(x, y + h);

        // Right
        glVertex2f(x + w, y);
        glVertex2f(x + w, y + h);
        glVertex2f(x + w - t, y + h - t);
        glVertex2f(x + w - t, y + t);

    glEnd();

    /* ===== ROOM BACKGROUND (WALL) ===== */
    glColor3f(0.70f, 0.75f, 0.80f); // wall color
    glBegin(GL_QUADS);
        glVertex2f(x + t, y + t);
        glVertex2f(x + w - t, y + t);
        glVertex2f(x + w - t, y + h - t);
        glVertex2f(x + t, y + h - t);
    glEnd();
}

void drawWindowCompany(float x, bool hasSun){
    float y = 250;
    float w = 250, h = 300;
    float t = 12.0f;   // frame thickness

    /* ================= GLASS ================= */
   if(timeOfDay == 0)
    glColor3f(0.75f,0.88f,0.95f);  // Day
else
    glColor3f(0.05f,0.08f,0.15f);  // Night

    glBegin(GL_QUADS);
        glVertex2f(x + t, y + t);
        glVertex2f(x + w - t, y + t);
        glVertex2f(x + w - t, y + h - t);
        glVertex2f(x + t, y + h - t);
    glEnd();

    /* ================= OUTDOOR VIEW ================= */
    if(!hasSun){
        // LEFT WINDOW: Buildings (shadows)
        glColor4f(0.25f,0.25f,0.25f,0.5f); // semi-transparent dark gray
        // Left building
        glBegin(GL_QUADS);
            glVertex2f(x + t + 20, y + t);
            glVertex2f(x + t + 60, y + t);
            glVertex2f(x + t + 60, y + 150);
            glVertex2f(x + t + 20, y + 150);
        glEnd();
        // Center building
        glBegin(GL_QUADS);
            glVertex2f(x + t + 90, y + t);
            glVertex2f(x + t + 130, y + t);
            glVertex2f(x + t + 130, y + 180);
            glVertex2f(x + t + 90, y + 180);
        glEnd();
        // Right building
        glColor4f(0.35f,0.35f,0.35f,0.5f);
        glBegin(GL_QUADS);
            glVertex2f(x + t + 160, y + t);
            glVertex2f(x + t + 220, y + t);
            glVertex2f(x + t + 220, y + 120);
            glVertex2f(x + t + 160, y + 120);
        glEnd();
    } else {
        // RIGHT WINDOW: Fat Trees
        // Draw tree function
        auto drawTree = [](float baseX, float baseY){
            // Trunk
            glColor3f(0.36f,0.25f,0.20f); // brown trunk
            glBegin(GL_QUADS);
                glVertex2f(baseX - 10, baseY);
                glVertex2f(baseX + 10, baseY);
                glVertex2f(baseX + 10, baseY + 80);
                glVertex2f(baseX - 10, baseY + 80);
            glEnd();
            // Foliage (3 overlapping circles for a fat tree)
            glColor3f(0.2f,0.7f,0.2f); // green leaves
            float leavesRadii[] = {35, 30, 28};
            float leavesOffsets[][2] = {{0,80},{-15,65},{15,65}};
            for(int i=0;i<3;i++){
                glBegin(GL_TRIANGLE_FAN);
                    glVertex2f(baseX + leavesOffsets[i][0], baseY + leavesOffsets[i][1]);
                    for(int a=0;a<=360;a++){
                        float angle = a * 3.1416f / 180;
                        glVertex2f(baseX + leavesOffsets[i][0] + cos(angle)*leavesRadii[i],
                                   baseY + leavesOffsets[i][1] + sin(angle)*leavesRadii[i]);
                    }
                glEnd();
            }
        };

        drawTree(x + 80, y + t);   // Left tree
        drawTree(x + 160, y + t);  // Right tree
    }

/* ================= SUN (only if hasSun=true) ================= */
if(hasSun){
    float sunX = x + w - t - 30;
    float sunY = y + h - t - 30;
    float sunR = 25;

    if(timeOfDay == 0){
        glColor3f(1.0f, 0.85f, 0.3f); // Day: bright yellow
    } else {
        glColor3f(0.5f, 0.4f, 0.2f); // Night: dim orange
    }

    glBegin(GL_TRIANGLE_FAN);
        glVertex2f(sunX, sunY);
        for(int i=0;i<=360;i++){
            float angle = i * 3.1416f / 180;
            glVertex2f(sunX + cos(angle)*sunR, sunY + sin(angle)*sunR);
        }
    glEnd();
}

    /* ================= NATURAL CLOUDS ================= */
    glColor3f(1.0f,1.0f,1.0f); // white clouds
    auto drawCloud = [](float cx, float cy){
        float radii[] = {12, 18, 14, 10, 16};
        float offsets[][2] = {{0,0},{15,5},{-15,5},{10,10},{-10,8}};
        for(int i=0;i<5;i++){
            glBegin(GL_TRIANGLE_FAN);
                glVertex2f(cx + offsets[i][0], cy + offsets[i][1]);
                for(int a=0;a<=360;a++){
                    float angle = a * 3.1416f / 180;
                    glVertex2f(cx + offsets[i][0] + cos(angle)*radii[i],
                               cy + offsets[i][1] + sin(angle)*radii[i]);
                }
            glEnd();
        }
    };
    /* ========= WEATHER EFFECT ========= */

    if(weather == 1){  // RAIN
    glColor3f(0.5f,0.5f,0.5f);
    glLineWidth(1);

    for(int i=0;i<60;i++){
        float rx = x + t + (rand() % (int)(w - 2*t - 3));
        float ry = rainY[i];

        glBegin(GL_LINES);
            glVertex2f(rx, ry);
            glVertex2f(rx, ry-12);  // raindrop length
        glEnd();

        // very slow rain, gentle drizzle
        rainY[i] -= 1 + rand() % 6;  // speed between 1 and 2 units per frame
        if(rainY[i] < y + t) rainY[i] = y + h - t;
    }
}

if(weather == 2){  // SNOW
    glColor3f(1,1,1);

    for(int i=0;i<60;i++){
        float sx = x + t + (rand() % (int)(w - 2*t)); // horizontal inside window
        float sy = snowY[i];

        glBegin(GL_TRIANGLE_FAN);
            glVertex2f(sx, sy);
            for(int a=0;a<=560;a++){
                float ang = a * 3.1416f / 100;
                glVertex2f(sx + cos(ang)*2, sy + sin(ang)*2);
            }
        glEnd();

        snowY[i] -= 1 + rand() % 111;
        if(snowY[i] < y + t) snowY[i] = y + h - t;  // reset to top inside window
    }
}

if(timeOfDay == 0){ // Draw clouds only during DAY
    drawCloud(x + 60, y + h - 50);   // Cloud 1
    drawCloud(x + 160, y + h - 80);  // Cloud 2
    if(!hasSun) drawCloud(x + 130, y + h - 40); // Extra cloud for left window
}

    /* ================= FRAME & GRID ================= */
    glColor3f(0.98f,0.95f,0.85f); // cream frame
    glBegin(GL_QUADS);
        glVertex2f(x, y); glVertex2f(x + w, y); glVertex2f(x + w - t, y + t); glVertex2f(x + t, y + t);
        glVertex2f(x, y + h); glVertex2f(x + w, y + h); glVertex2f(x + w - t, y + h - t); glVertex2f(x + t, y + h - t);
        glVertex2f(x, y); glVertex2f(x + t, y + t); glVertex2f(x + t, y + h - t); glVertex2f(x, y + h);
        glVertex2f(x + w, y); glVertex2f(x + w, y + h); glVertex2f(x + w - t, y + h - t); glVertex2f(x + w - t, y + t);
    glEnd();

    glColor3f(0.95f,0.92f,0.82f);
    glLineWidth(2);
    for(int i = 1; i < 4; i++){
        glBegin(GL_LINES);
            glVertex2f(x + i*(w/4), y + t); glVertex2f(x + i*(w/4), y + h - t);
        glEnd();
        glBegin(GL_LINES);
            glVertex2f(x + t, y + i*(h/4)); glVertex2f(x + w - t, y + i*(h/4));
        glEnd();
    }
}

// Draw a desk at position (posX, posY)
void drawDesk(float posX, float posY)
{
    float w = 300;        // desk width
    float h = 18;         // tabletop thickness
    float legW = 10;      // leg width
    float legH = 110;     // leg height
    float frameH = 10;    // thickness of horizontal frame

    // Offset to adjust desk vertically from the base position
    float offsetDown = 80;
    float x = posX;
    float y = posY - offsetDown;

    /* ================= TABLE TOP ================= */
    glColor3f(0.72f, 0.56f, 0.38f); // wood color
    glBegin(GL_QUADS);
        glVertex2f(x, y + legH);
        glVertex2f(x + w, y + legH);
        glVertex2f(x + w, y + legH + h);
        glVertex2f(x, y + legH + h);
    glEnd();

    /* ================= LEGS ================= */
    glColor3f(0.30f, 0.30f, 0.30f); // gray color for legs and frame

    // Left leg
    glBegin(GL_QUADS);
        glVertex2f(x + 10, y);
        glVertex2f(x + 10 + legW, y);
        glVertex2f(x + 10 + legW, y + legH);
        glVertex2f(x + 10, y + legH);
    glEnd();

    // Right leg
    glBegin(GL_QUADS);
        glVertex2f(x + w - legW - 10, y);
        glVertex2f(x + w - 10, y);
        glVertex2f(x + w - 10, y + legH);
        glVertex2f(x + w - legW - 10, y + legH);
    glEnd();

    /* ================= HORIZONTAL FRAME ================= */
    glBegin(GL_QUADS);
        glVertex2f(x + 10 + legW, y + legH - frameH);       // left-top
        glVertex2f(x + w - legW - 10, y + legH - frameH);   // right-top
        glVertex2f(x + w - legW - 10, y + legH);           // right-bottom
        glVertex2f(x + 10 + legW, y + legH);               // left-bottom
    glEnd();
}

void drawBooks(float baseX, float baseY){
    float bw = 45;
    float bh = 8;

    // Book 1
    glColor3f(0.75f, 0.25f, 0.25f); // red
    glBegin(GL_QUADS);
        glVertex2f(baseX, baseY);
        glVertex2f(baseX + bw, baseY);
        glVertex2f(baseX + bw, baseY + bh);
        glVertex2f(baseX, baseY + bh);
    glEnd();

    // Book 2
    glColor3f(0.25f, 0.35f, 0.70f); // blue
    glBegin(GL_QUADS);
        glVertex2f(baseX + 3, baseY + bh);
        glVertex2f(baseX + bw + 3, baseY + bh);
        glVertex2f(baseX + bw + 3, baseY + bh*2);
        glVertex2f(baseX + 3, baseY + bh*2);
    glEnd();

    // Book 3
    glColor3f(0.30f, 0.60f, 0.30f); // green
    glBegin(GL_QUADS);
        glVertex2f(baseX + 6, baseY + bh*2);
        glVertex2f(baseX + bw + 6, baseY + bh*2);
        glVertex2f(baseX + bw + 6, baseY + bh*3);
        glVertex2f(baseX + 6, baseY + bh*3);
    glEnd();
}

/* ================= MONITORS ON DESK ================= */
void drawMonitorsOnDesk(float deskX, float deskY){
    float deskTopH = 18;  // thickness of the desk top
    float monitorW = 80;
    float monitorH = 50;
    float standH = 10;

    // Calculate Y position for the monitor (on top of desk)
    float monitorBaseY = deskY + 110 + deskTopH; // deskY + legH + top thickness

    // First monitor (left)
    float mx1 = deskX + 20;
    float my1 = monitorBaseY;

    // Screen
    glColor3f(0.05f,0.05f,0.05f); // dark screen
    glBegin(GL_QUADS);
        glVertex2f(mx1, my1);
        glVertex2f(mx1 + monitorW, my1);
        glVertex2f(mx1 + monitorW, my1 + monitorH);
        glVertex2f(mx1, my1 + monitorH);
    glEnd();

    // Frame
    glColor3f(0.95f,0.95f,0.95f);
    glLineWidth(5);
    glBegin(GL_LINE_LOOP);
        glVertex2f(mx1, my1);
        glVertex2f(mx1 + monitorW, my1);
        glVertex2f(mx1 + monitorW, my1 + monitorH);
        glVertex2f(mx1, my1 + monitorH);
    glEnd();

    // Stand
    glColor3f(0.2f,0.2f,0.2f);
    glBegin(GL_QUADS);
        glVertex2f(mx1 + monitorW/2 - 5, my1);
        glVertex2f(mx1 + monitorW/2 + 5, my1);
        glVertex2f(mx1 + monitorW/2 + 5, my1 - standH);
        glVertex2f(mx1 + monitorW/2 - 5, my1 - standH);
    glEnd();

    // Second monitor (right)
    float mx2 = deskX + 530;  // position right on desk
    float my2 = monitorBaseY;

    // Screen
    glColor3f(0.01f,0.01f,0.01f);
    glBegin(GL_QUADS);
        glVertex2f(mx2, my2);
        glVertex2f(mx2 + monitorW, my2);
        glVertex2f(mx2 + monitorW, my2 + monitorH);
        glVertex2f(mx2, my2 + monitorH);
    glEnd();

    // Frame
    glColor3f(0.100f,0.00f,0.100f);
    glLineWidth(3);
    glBegin(GL_LINE_LOOP);
        glVertex2f(mx2, my2);
        glVertex2f(mx2 + monitorW, my2);
        glVertex2f(mx2 + monitorW, my2 + monitorH);
        glVertex2f(mx2, my2 + monitorH);
    glEnd();

    // Stand
    glColor3f(0.2f,0.2f,0.2f);
    glBegin(GL_QUADS);
        glVertex2f(mx2 + monitorW/2 - 5, my2);
        glVertex2f(mx2 + monitorW/2 + 5, my2);
        glVertex2f(mx2 + monitorW/2 + 5, my2 - standH);
        glVertex2f(mx2 + monitorW/2 - 5, my2 - standH);
    glEnd();
}

/* ================= CENTER CABINET (Realistic Top) ================= */
void drawCabinet(){
    float x = 440;
    float y = 100;  // cabinet base
    float w = 120, h = 140; // cabinet height

    /* ========= CABINET BODY ========= */
    glColor3f(0.45f,0.45f,0.45f);  // front face
    glBegin(GL_QUADS);
        glVertex2f(x, y);
        glVertex2f(x+w, y);
        glVertex2f(x+w, y+h);
        glVertex2f(x, y+h);
    glEnd();

    /* ========= SIDE SHADOW (3D effect) ========= */
    glColor3f(0.35f,0.35f,0.35f);
    glBegin(GL_QUADS);
        glVertex2f(x+w-6, y);
        glVertex2f(x+w, y);
        glVertex2f(x+w, y+h);
        glVertex2f(x+w-6, y+h);
    glEnd();

    /* ========= TOP SURFACE ========= */
    float topHeight = 6.0f;
    glColor3f(0.55f,0.55f,0.55f); // slightly lighter
    glBegin(GL_QUADS);
        glVertex2f(x, y+h);
        glVertex2f(x+w, y+h);
        glVertex2f(x+w-6, y+h+topHeight);
        glVertex2f(x+6, y+h+topHeight);
    glEnd();

    /* ========= DRAWERS ========= */
    float drawerH = 28;
    int numDrawers = 4;
    for(int i=0;i<numDrawers;i++){
        float dy = y + i*(drawerH+5) + 10;

        // Drawer front
        glColor3f(0.52f,0.52f,0.52f);
        glBegin(GL_QUADS);
            glVertex2f(x+6, dy);
            glVertex2f(x+w-6, dy);
            glVertex2f(x+w-6, dy+drawerH);
            glVertex2f(x+6, dy+drawerH);
        glEnd();

        // Drawer separation line
        glColor3f(0.35f,0.35f,0.35f);
        glLineWidth(2);
        glBegin(GL_LINES);
            glVertex2f(x+6, dy+drawerH);
            glVertex2f(x+w-6, dy+drawerH);
        glEnd();

        // Drawer handle
        glColor3f(0.20f,0.20f,0.20f);
        glBegin(GL_QUADS);
            glVertex2f(x+w/2-10, dy+drawerH/2-2);
            glVertex2f(x+w/2+10, dy+drawerH/2-2);
            glVertex2f(x+w/2+10, dy+drawerH/2+2);
            glVertex2f(x+w/2-10, dy+drawerH/2+2);
        glEnd();
    }

    /* ========= PRINTER MACHINE (Top, 3D) ========= */
    float px = x + 10;
    float py = y + h + topHeight;  // printer sits on top surface
    float pw = w - 20;
    float ph = 25;

    // Printer base shadow
    glColor4f(0.0f,0.0f,0.0f,0.1f);
    glBegin(GL_QUADS);
        glVertex2f(px+2, py-4);
        glVertex2f(px+pw-2, py-4);
        glVertex2f(px+pw-2, py);
        glVertex2f(px+2, py);
    glEnd();

    // Printer main body
    glColor3f(0.28f,0.28f,0.28f);
    glBegin(GL_QUADS);
        glVertex2f(px, py);
        glVertex2f(px+pw, py);
        glVertex2f(px+pw, py+ph);
        glVertex2f(px, py+ph);
    glEnd();

    // Printer top surface highlight (angled slightly)
    glColor3f(0.38f,0.38f,0.38f);
    glBegin(GL_QUADS);
        glVertex2f(px, py+ph);
        glVertex2f(px+pw, py+ph);
        glVertex2f(px+pw-3, py+ph+4);
        glVertex2f(px+3, py+ph+4);
    glEnd();

    // Paper tray
    glColor3f(0.90f,0.90f,0.90f);
    glBegin(GL_QUADS);
        glVertex2f(px+10, py+ph+4);
        glVertex2f(px+pw-10, py+ph+4);
        glVertex2f(px+pw-15, py+ph+14);
        glVertex2f(px+15, py+ph+14);
    glEnd();

    // Control panel
    glColor3f(0.30f,0.30f,0.30f);
    glBegin(GL_QUADS);
        glVertex2f(px+pw-32, py+6);
        glVertex2f(px+pw-10, py+6);
        glVertex2f(px+pw-10, py+14);
        glVertex2f(px+pw-32, py+14);
    glEnd();
}

/* ================= WALL CLOCK ================= */
void drawWallClock(float posX, float posY, float radius){
    int numSegments = 100; // smooth circle

    /* ============ CLOCK FACE ============ */
    glColor3f(0.95f,0.95f,0.95f); // white face
    glBegin(GL_TRIANGLE_FAN);
        glVertex2f(posX, posY); // center
        for(int i=0;i<=numSegments;i++){
            float angle = 2.0f * 3.1416f * i / numSegments;
            glVertex2f(posX + cos(angle)*radius, posY + sin(angle)*radius);
        }
    glEnd();

    /* ============ CLOCK BORDER ============ */
    glColor3f(0.35f,0.25f,0.15f); // brown border
    glLineWidth(4);
    glBegin(GL_LINE_LOOP);
        for(int i=0;i<=numSegments;i++){
            float angle = 2.0f * 3.1416f * i / numSegments;
            glVertex2f(posX + cos(angle)*radius, posY + sin(angle)*radius);
        }
    glEnd();

    /* ============ CLOCK HANDS ============ */
    // Hour hand (10)
    glColor3f(0.2f,0.2f,0.2f);
    glLineWidth(3);
    glBegin(GL_LINES);
        glVertex2f(posX, posY);
        float hourAngle = 3.1416f * 5 / 3; // 10 o'clock
        glVertex2f(posX + cos(hourAngle)*radius*0.5, posY + sin(hourAngle)*radius*0.5);
    glEnd();

    // Minute hand (10)
    glLineWidth(2);
    glBegin(GL_LINES);
        glVertex2f(posX, posY);
        float minAngle = 3.1416f * 1 / 3; // 10 minutes
        glVertex2f(posX + cos(minAngle)*radius*0.8, posY + sin(minAngle)*radius*0.8);
    glEnd();

    // Clock center knob
    glColor3f(0.2f,0.2f,0.2f);
    glBegin(GL_TRIANGLE_FAN);
        glVertex2f(posX, posY);
        for(int i=0;i<=20;i++){
            float angle = 2.0f * 3.1416f * i / 20;
            glVertex2f(posX + cos(angle)*3, posY + sin(angle)*3);
        }
    glEnd();
}

/* ================= WALL ART ================= */
void drawWallArt(){
    float x = 440, y = 300;   // bottom-left
    float w = 120, h = 180;
    float t = 6.0f;          // frame thickness

    /* ============ FRAME (SOLID & JOINED) ============ */
    glColor3f(0.35f,0.25f,0.15f); // wooden frame
    glBegin(GL_QUADS);

        // Bottom
        glVertex2f(x, y);
        glVertex2f(x + w, y);
        glVertex2f(x + w - t, y + t);
        glVertex2f(x + t, y + t);

        // Top
        glVertex2f(x, y + h);
        glVertex2f(x + w, y + h);
        glVertex2f(x + w - t, y + h - t);
        glVertex2f(x + t, y + h - t);

        // Left
        glVertex2f(x, y);
        glVertex2f(x + t, y + t);
        glVertex2f(x + t, y + h - t);
        glVertex2f(x, y + h);

        // Right
        glVertex2f(x + w, y);
        glVertex2f(x + w, y + h);
        glVertex2f(x + w - t, y + h - t);
        glVertex2f(x + w - t, y + t);

    glEnd();

    /* ============ CANVAS BACKGROUND ============ */
    glColor3f(0.98f,0.95f,0.85f);
    glBegin(GL_QUADS);
        glVertex2f(x + t, y + t);
        glVertex2f(x + w - t, y + t);
        glVertex2f(x + w - t, y + h - t);
        glVertex2f(x + t, y + h - t);
    glEnd();

    /* ============ RHOMBUS PATTERN ============ */
    glColor3f(0.6f,0.6f,0.6f);
    int cols = 4, rows = 6;
    float boxW = (w - 2*t) / cols;
    float boxH = (h - 2*t) / rows;

    for(int i=0;i<cols;i++){
        for(int j=0;j<rows;j++){
            float cx = x + t + i*boxW + boxW/2;
            float cy = y + t + j*boxH + boxH/2;
            float rw = boxW * 0.35f;
            float rh = boxH * 0.35f;

            glBegin(GL_QUADS);
                glVertex2f(cx, cy + rh);
                glVertex2f(cx + rw, cy);
                glVertex2f(cx, cy - rh);
                glVertex2f(cx - rw, cy);
            glEnd();
        }
    }
}

void drawLamp(float x, float topY, float rodEndY, float radius){
    /* ========= CEILING CAP (ROUND) ========= */
    glColor3f(0.20f,0.20f,0.20f);
    glBegin(GL_TRIANGLE_FAN);
        glVertex2f(x, topY);
        for(int i=0;i<=360;i++){
            float a = i * 3.1416f / 180;
            glVertex2f(x + cos(a)*6, topY + sin(a)*6);
        }
    glEnd();

    /* ========= HANGING WIRE ========= */
    glLineWidth(3);
    glColor3f(0.35f,0.35f,0.35f);
    glBegin(GL_LINES);
        glVertex2f(x, topY-6);
        glVertex2f(x, rodEndY);
    glEnd();

    /* ========= CYLINDRICAL SHADE ========= */
    glColor3f(0.45f,0.45f,0.45f);
    glBegin(GL_QUADS);
        glVertex2f(x-radius, rodEndY);
        glVertex2f(x+radius, rodEndY);
        glVertex2f(x+radius, rodEndY-26);
        glVertex2f(x-radius, rodEndY-26);
    glEnd();

    /* ========= SHADE BOTTOM RIM ========= */
    glColor3f(0.30f,0.30f,0.30f);
    glBegin(GL_LINE_LOOP);
        for(int i=0;i<=360;i++){
            float a = i * 3.1416f / 180;
            glVertex2f(x + cos(a)*radius, rodEndY-26);
        }
    glEnd();

    /* ========= BULB ========= */
    glColor3f(1.0f,0.95f,0.85f);
    glBegin(GL_TRIANGLE_FAN);
        glVertex2f(x, rodEndY-22);
        for(int i=0;i<=360;i++){
            float a = i * 3.1416f / 180;
            glVertex2f(x + cos(a)*5, rodEndY-22 + sin(a)*5);
        }
    glEnd();

    /* ========= LIGHT CONE (REALISTIC) ========= */
    glColor4f(1.0f,0.95f,0.80f,0.15f);
    glBegin(GL_TRIANGLE_FAN);
        glVertex2f(x, rodEndY-26);
        for(int i=0;i<=180;i++){
            float a = i * 3.1416f / 180;
            glVertex2f(
                x + cos(a)*(radius+10),
                rodEndY-26 - sin(a)*30
            );
        }

        /* ========= Lights On (NIGHT ONLY) ========= */
    if(timeOfDay == 1){ // Night
        float glowRadius = 20 + 3 * sin(lampGlowPhase + x); // radius flicker
        float glowAlpha  = 0.15f + 0.05f * sin(lampGlowPhase + x); // alpha flicker

        glColor4f(1.0f, 0.95f, 0.60f, glowAlpha); // yellowish semi-transparent glow
        glBegin(GL_TRIANGLE_FAN);
            glVertex2f(x, rodEndY-22); // bulb center
            for(int i=0;i<=360;i++){
                float a = i * 3.1416f / 180;
                glVertex2f(x + cos(a)*glowRadius, rodEndY-22 + sin(a)*glowRadius);
            }
        glEnd();
    }

    glEnd();
}

void displayCompany() {
    glClearColor(0.70f,0.75f,0.80f,1);
    glClear(GL_COLOR_BUFFER_BIT);

    glPushMatrix();

    /* === CENTER THE WHOLE ROOM === */
    glTranslatef(250, 150, 0);

    /* === ROOM FRAME FIRST === */
    drawRoomFrame();

    /* === DRAW EVERYTHING INSIDE FRAME === */
    glTranslatef(18, 18, 0); // move inside frame thickness

    drawFloorCompany();
    drawWindowCompany(120, false);
    drawWindowCompany(630, true);

    drawDesk(90, 180);
    drawDesk(610, 180);
    drawBooks(620, 228);

    drawMonitorsOnDesk(180, 110);

    drawWallArt();
    drawWallClock(500, 540, 30);
    drawCabinet();

    drawLamp(200, 700, 660, 16);
    drawLamp(350, 700, 640, 18);
    drawLamp(650, 700, 620, 20);
    drawLamp(820, 700, 650, 14);

    glPopMatrix();
    glFlush();
}


                                           ///////////////// ==================== UNIVERSITY SCENE FUNCTIONS ==================== ////////////////////////
void drawFilledCircle(float x, float y, float radius, float r, float g, float b) {
    int i;
    int triangleAmount = 100;
    float twicePi = 2.0f * PI;

    glColor3f(r, g, b);
    glBegin(GL_TRIANGLE_FAN);
        glVertex2i(x, y);
        for (i = 0; i <= triangleAmount; i++) {
            glVertex2f(
                x + (radius * cos(i * twicePi / triangleAmount)),
                y + (radius * sin(i * twicePi / triangleAmount))
            );
        }
    glEnd();
}

void renderBitmapString(float x, float y, float z, void *font, char *string) {
    char *c;
    glRasterPos3f(x, y, z);
    for (c = string; *c != '\0'; c++) {
        glutBitmapCharacter(font, *c);
    }
}

void day() {
    glClearColor(0.4156f, 0.7059f, 0.976f, 0.0f);
    glClear(GL_COLOR_BUFFER_BIT);
    glColor3f(0.556f, 0.74f, 0.04f);
    glBegin(GL_POLYGON);
        glVertex2i(0, 0);
        glVertex2i(0, 650);
        glVertex2i(1600,650);
        glVertex2i(1600,0);
    glEnd();

    glPushMatrix();
    drawFilledCircle(1200,1000,40,1.00f,1.00f,0.0f);
    glTranslatef(position, 0.0f, 0.0f);
    drawFilledCircle(200,980,40,0.65f,0.81f,0.98f);
    drawFilledCircle(240,980,40,0.65f,0.81f,0.98f);
    drawFilledCircle(280,980,40,0.65f,0.81f,0.98f);
    drawFilledCircle(240,1000,55,0.65f,0.81f,0.98f);
    drawFilledCircle(800,980,40,0.65f,0.81f,0.98f);
    drawFilledCircle(840,980,40,0.65f,0.81f,0.98f);
    drawFilledCircle(880,980,40,0.65f,0.81f,0.98f);
    drawFilledCircle(840,1000,55,0.65f,0.81f,0.98f);
    drawFilledCircle(500,980,40,0.65f,0.81f,0.98f);
    drawFilledCircle(540,980,40,0.65f,0.81f,0.98f);
    drawFilledCircle(580,980,40,0.65f,0.81f,0.98f);
    drawFilledCircle(540,1000,55,0.65f,0.81f,0.98f);
    glPopMatrix();
}

void night() {
    glClearColor(0.196f,0.196f,0.196f, 0.0f);
    glClear(GL_COLOR_BUFFER_BIT);
    glColor3f(0.051f, 0.31f, 0.105f);
    glBegin(GL_POLYGON);
        glVertex2i(0, 0);
        glVertex2i(0, 650);
        glVertex2i(1600,650);
        glVertex2i(1600,0);
    glEnd();

    glPushMatrix();
    drawFilledCircle(1100,1000,35,0.90f,0.90f,0.9f);
    glTranslatef(position, 0.0f, 0.0f);
    drawFilledCircle(200,980,40,0.396f,0.396f,0.396f);
    drawFilledCircle(240,980,40,0.396f,0.396f,0.396f);
    drawFilledCircle(280,980,40,0.396f,0.396f,0.396f);
    drawFilledCircle(240,1000,55,0.396f,0.396f,0.396f);
    drawFilledCircle(800,980,40,0.396f,0.396f,0.396f);
    drawFilledCircle(840,980,40,0.396f,0.396f,0.396f);
    drawFilledCircle(880,980,40,0.396f,0.396f,0.396f);
    drawFilledCircle(840,1000,55,0.396f,0.396f,0.396f);
    drawFilledCircle(500,980,40,0.396f,0.396f,0.396f);
    drawFilledCircle(540,980,40,0.396f,0.396f,0.396f);
    drawFilledCircle(580,980,40,0.396f,0.396f,0.396f);
    drawFilledCircle(540,1000,55,0.396f,0.396f,0.396f);
    glPopMatrix();
}

void playRainSound() {
    PlaySound("b.wav", NULL, SND_ASYNC | SND_FILENAME | SND_LOOP);
    isSoundPlaying = true;
    rainSoundStarted = true;
}

void stopRainSound() {
    PlaySound("a1.wav", NULL,SND_ASYNC|SND_FILENAME|SND_LOOP);
    isSoundPlaying = false;
}
void rainFall() {
    static float x[300], y[300], speed[300];
    static bool first = true;

    if (first) {
        for (int i = 0; i < 300; i++) {
            x[i] = rand() % 1600;
            y[i] = rand() % 1100;
            speed[i] = 20;
        }
        first = false;
    }
    glPushAttrib(GL_LINE_BIT);
    glColor3f(0.7f, 0.7f, 1.0f);
    glLineWidth(2);

    for (int i = 0; i < 300; i++) {
        glBegin(GL_LINES);
            glVertex2f(x[i], y[i]);
            glVertex2f(x[i], y[i] - 10);
        glEnd();

        y[i] -= speed[i];

        if (y[i] < 0) {
            y[i] = 1100;
            x[i] = rand() % 1600;
        }
    }
    glPopAttrib();
}

void textindispaly() {
    glPushMatrix();
    glTranslatef(1350.0f, 827.0f, 0.0f);
    glRotatef(17.0f, 0.0f, 0.0f, 1.0f);
    glScalef(0.5f, 0.5f, 1.0f);
    glPushAttrib(GL_LINE_BIT);
    glColor3f(0.0f, 0.0f, 1.0f);
    glLineWidth(3.0f);
    std::string text = "AIUB";
    for (int i = 0; i < text.length(); i++) {
        glutStrokeCharacter(GLUT_STROKE_ROMAN, text[i]);
    }
    glPopAttrib();
    glPopMatrix();
}

void cover() {
    glClearColor(0.4156f, 0.7059f, 0.976f, 0.0f);
    glClear(GL_COLOR_BUFFER_BIT);
    glColor3f(0.0f, 1.0f, 1.0f);
    glBegin(GL_POLYGON);
        glVertex2i(0, 0);
        glVertex2i(0, 1100);
        glVertex2i(1600,1100);
        glVertex2i(1600,0);
    glEnd();
    glColor3f(0.0f,0.0f,0.0f);
    renderBitmapString(500.f, 1050.0f, 0.0f, GLUT_BITMAP_TIMES_ROMAN_24, "American International University-Bangladesh");
    renderBitmapString(650.f, 1010.0f, 0.0f, GLUT_BITMAP_TIMES_ROMAN_24, "Fall 2025-2026");
    renderBitmapString(660.f, 980.0f, 0.0f, GLUT_BITMAP_TIMES_ROMAN_24, "Section - G");
    renderBitmapString(580.f, 950.0f, 0.0f, GLUT_BITMAP_TIMES_ROMAN_24, "Submitted to : Mahfujur Rahman");
    renderBitmapString(640.f, 920.0f, 0.0f, GLUT_BITMAP_TIMES_ROMAN_24, "Date : 20/01/2026");
    renderBitmapString(380.f, 885.0f, 0.0f, GLUT_BITMAP_TIMES_ROMAN_24, "Project Title : A Visual Representation from Classroom to Career");
    renderBitmapString(600.f, 845.0f, 0.0f, GLUT_BITMAP_TIMES_ROMAN_24, "Submitted by : Group-4");
    glColor3f(0.0f,0.0f,0.0f);
    glBegin(GL_LINES);
    glVertex2i(300, 800);
    glVertex2i(1300, 800);
    glEnd();
    glColor3f(0.0f,0.0f,0.0f);
    glBegin(GL_LINES);
    glVertex2i(300, 800);
    glVertex2i(300, 200);
    glEnd();
    glColor3f(0.0f,0.0f,0.0f);
    glBegin(GL_LINES);
    glVertex2i(1300, 800);
    glVertex2i(1300, 200);
    glEnd();
    glColor3f(0.0f,0.0f,0.0f);
    glBegin(GL_LINES);
    glVertex2i(300, 200);
    glVertex2i(1300, 200);
    glEnd();
    glColor3f(0.0f,0.0f,0.0f);
    glBegin(GL_LINES);
    glVertex2i(400, 200);
    glVertex2i(400, 800);
    glEnd();
    glColor3f(0.0f,0.0f,0.0f);
    glBegin(GL_LINES);
    glVertex2i(800, 200);
    glVertex2i(800, 800);
    glEnd();
    glColor3f(0.0f,0.0f,0.0f);
    glBegin(GL_LINES);
    glVertex2i(1100, 200);
    glVertex2i(1100, 800);
    glEnd();
    glColor3f(0.0f,0.0f,0.0f);
    glBegin(GL_LINES);
    glVertex2i(300, 700);
    glVertex2i(1300, 700);
    glEnd();
    glColor3f(0.0f,0.0f,0.0f);
    glBegin(GL_LINES);
    glVertex2i(300, 600);
    glVertex2i(1300, 600);
    glEnd();
    glColor3f(0.0f,0.0f,0.0f);
    glBegin(GL_LINES);
    glVertex2i(300, 500);
    glVertex2i(1300, 500);
    glEnd();
    glColor3f(0.0f,0.0f,0.0f);
    glBegin(GL_LINES);
    glVertex2i(300, 400);
    glVertex2i(1300, 400);
    glEnd();
    glColor3f(0.0f,0.0f,0.0f);
    glBegin(GL_LINES);
    glVertex2i(300, 300);
    glVertex2i(1300, 300);
    glEnd();
    glColor3f(0.0f,0.0f,0.0f);
    renderBitmapString(305.f, 750.0f, 0.0f, GLUT_BITMAP_HELVETICA_18, "Serial-no");
    renderBitmapString(305.f, 650.0f, 0.0f, GLUT_BITMAP_HELVETICA_18, "22");
    renderBitmapString(305.f, 550.0f, 0.0f, GLUT_BITMAP_HELVETICA_18, "12");
    renderBitmapString(305.f, 450.0f, 0.0f, GLUT_BITMAP_HELVETICA_18, "21");
    renderBitmapString(305.f, 350.0f, 0.0f, GLUT_BITMAP_HELVETICA_18, "39");
    renderBitmapString(305.f, 250.0f, 0.0f, GLUT_BITMAP_HELVETICA_18, "3");

    renderBitmapString(570.f, 750.0f, 0.0f, GLUT_BITMAP_HELVETICA_18, "Name");
    renderBitmapString(920.f, 750.0f, 0.0f, GLUT_BITMAP_HELVETICA_18, "ID");
    renderBitmapString(1150.f, 750.0f, 0.0f, GLUT_BITMAP_HELVETICA_18, "Contribution");
    renderBitmapString(405.f, 650.0f, 0.0f, GLUT_BITMAP_HELVETICA_18, "Itekhar Ahmed");
    renderBitmapString(405.f, 550.0f, 0.0f, GLUT_BITMAP_HELVETICA_18, "Tansif Tushan");
    renderBitmapString(405.f, 450.0f, 0.0f, GLUT_BITMAP_HELVETICA_18, "MD Billal Hossain");
    renderBitmapString(405.f, 350.0f, 0.0f, GLUT_BITMAP_HELVETICA_18, "Abdullah Al Shaihid Mahem");
    renderBitmapString(405.f, 250.0f, 0.0f, GLUT_BITMAP_HELVETICA_18, "Shanawaz Chowdhury");

    renderBitmapString(805.f, 650.0f, 0.0f, GLUT_BITMAP_HELVETICA_18, "23-50177-1");
    renderBitmapString(805.f, 550.0f, 0.0f, GLUT_BITMAP_HELVETICA_18, "22-48514-3");
    renderBitmapString(805.f, 450.0f, 0.0f, GLUT_BITMAP_HELVETICA_18, "23-50149-1");
    renderBitmapString(805.f, 350.0f, 0.0f, GLUT_BITMAP_HELVETICA_18, "23-53908-3");
    renderBitmapString(805.f, 250.0f, 0.0f, GLUT_BITMAP_HELVETICA_18, "20-44350-3");

    renderBitmapString(1200.f, 650.0f, 0.0f, GLUT_BITMAP_HELVETICA_18, "20%");
    renderBitmapString(1200.f, 550.0f, 0.0f, GLUT_BITMAP_HELVETICA_18, "20%");
    renderBitmapString(1200.f, 450.0f, 0.0f, GLUT_BITMAP_HELVETICA_18, "20%");
    renderBitmapString(1200.f, 350.0f, 0.0f, GLUT_BITMAP_HELVETICA_18, "20%");
    renderBitmapString(1200.f, 250.0f, 0.0f, GLUT_BITMAP_HELVETICA_18, "20%");

    renderBitmapString(600.f, 100.0f, 0.0f, GLUT_BITMAP_TIMES_ROMAN_24, "For instruction press I");
    renderBitmapString(600.f, 50.0f, 0.0f, GLUT_BITMAP_TIMES_ROMAN_24, "To exit from project output press ESC");
    glFlush();
}

void instruction() {
    glClearColor(0.4156f, 0.7059f, 0.976f, 0.0f);
    glClear(GL_COLOR_BUFFER_BIT);
    glColor3f(0.0f, 1.0f, 1.0f);
    glBegin(GL_POLYGON);
        glVertex2i(0, 0);
        glVertex2i(0, 1100);
        glVertex2i(1600,1100);
        glVertex2i(1600,0);
    glEnd();
    glColor3f(0.0f,0.0f,0.0f);
    glBegin(GL_LINES);
    glVertex2i(0, 220);
    glVertex2i(1600, 220);
    glEnd();
    glColor3f(0.0f,0.0f,0.0f);
    glBegin(GL_LINES);
    glVertex2i(0, 440);
    glVertex2i(1600, 440);
    glEnd();
    glColor3f(0.0f,0.0f,0.0f);
    glBegin(GL_LINES);
    glVertex2i(0, 660);
    glVertex2i(1600, 660);
    glEnd();
    glColor3f(0.0f,0.0f,0.0f);
    glBegin(GL_LINES);
    glVertex2i(0, 880);
    glVertex2i(1600, 880);
    glEnd();
    glColor3f(0.0f,0.0f,0.0f);
    renderBitmapString(700.0f, 1080.0f, 0.0f, GLUT_BITMAP_HELVETICA_18, "Instruction");
    renderBitmapString(5.0f, 1080.0f, 0.0f, GLUT_BITMAP_HELVETICA_18, "For Primary-School");
    renderBitmapString(300.0f, 1050.0f, 0.0f, GLUT_BITMAP_HELVETICA_18, "Press - 1 to show Primary School");
    renderBitmapString(300.0f, 1020.0f, 0.0f, GLUT_BITMAP_HELVETICA_18, "Press - + to increase car speed");
    renderBitmapString(300.0f, 990.0f, 0.0f, GLUT_BITMAP_HELVETICA_18, "Press - - to decrease car speed");

    renderBitmapString(5.0f, 860.0f, 0.0f, GLUT_BITMAP_HELVETICA_18, "For High-School");
    renderBitmapString(300.0f, 860.0f, 0.0f, GLUT_BITMAP_HELVETICA_18, "Press - 2 to show High School");



    renderBitmapString(5.0f, 640.0f, 0.0f, GLUT_BITMAP_HELVETICA_18, "For Collage");
    renderBitmapString(300.0f, 640.0f, 0.0f, GLUT_BITMAP_HELVETICA_18, "Press - 3 to show College");
    renderBitmapString(300.0f, 610.0f, 0.0f, GLUT_BITMAP_HELVETICA_18, "Press - Up arrow/+/=/W/w to increase speed");
    renderBitmapString(300.0f, 580.0f, 0.0f, GLUT_BITMAP_HELVETICA_18, "Press - Down arrow/-/_/S/s to decrease speed");
    renderBitmapString(300.0f, 530.0f, 0.0f, GLUT_BITMAP_HELVETICA_18, "Press - Left arrow to move forward");
    renderBitmapString(300.0f, 480.0f, 0.0f, GLUT_BITMAP_HELVETICA_18, "Press - Right arrow to move reverse");


    renderBitmapString(5.0f, 420.0f, 0.0f, GLUT_BITMAP_HELVETICA_18, "For University");
    renderBitmapString(300.0f, 420.0f, 0.0f, GLUT_BITMAP_HELVETICA_18, "Press - 4 to show University");
    renderBitmapString(300.0f, 390.0f, 0.0f, GLUT_BITMAP_HELVETICA_18, "Press - D/d for Day ");
    renderBitmapString(300.0f, 360.0f, 0.0f, GLUT_BITMAP_HELVETICA_18, "Press - N/n for Night ");
    renderBitmapString(300.0f, 330.0f, 0.0f, GLUT_BITMAP_HELVETICA_18, "Press - R/r to Rain on off and Sound on off");
    renderBitmapString(300.0f, 300.0f, 0.0f, GLUT_BITMAP_HELVETICA_18, "Press - M/m to move cloud ");
    renderBitmapString(300.0f, 270.0f, 0.0f, GLUT_BITMAP_HELVETICA_18, "Press - S/s to stop cloud ");

    renderBitmapString(5.0f, 200.0f, 0.0f, GLUT_BITMAP_HELVETICA_18, "For Company");
    renderBitmapString(300.0f, 200.0f, 0.0f, GLUT_BITMAP_HELVETICA_18, "Press - 5 for Company");
    renderBitmapString(300.0f, 170.0f, 0.0f, GLUT_BITMAP_HELVETICA_18, "Press - d/D for Day ");
    renderBitmapString(300.0f, 140.0f, 0.0f, GLUT_BITMAP_HELVETICA_18, "Press - n/N for Night ");
    renderBitmapString(300.0f, 110.0f, 0.0f, GLUT_BITMAP_HELVETICA_18, "Press - r/R for Rain ");
    renderBitmapString(300.0f, 80.0f, 0.0f, GLUT_BITMAP_HELVETICA_18, "Press - s/S for Snow ");

    glFlush();
}

void versity() {

    glClearColor(0.4156f, 0.7059f, 0.976f, 0.0f);
    glClear(GL_COLOR_BUFFER_BIT);
    glColor3f(0.556f, 0.74f, 0.04f);
    glBegin(GL_POLYGON);
        glVertex2i(0, 0);
        glVertex2i(0, 650);
        glVertex2i(1600,650);
        glVertex2i(1600,0);
    glEnd();

    if (isRain) {
        glClearColor(0.2f, 0.27f, 0.51f, 0.0f);
        glClear(GL_COLOR_BUFFER_BIT);
        glColor3f(0.18f, 0.54f, 0.34f);
        glBegin(GL_POLYGON);
            glVertex2i(0, 0);
            glVertex2i(0, 650);
            glVertex2i(1600,650);
            glVertex2i(1600,0);
        glEnd();
    }

    if(isDay)
        day();
    else if (isNight)
        night();

                                                    //////////////                      ANNEX                  ///////////////////////////////////
    glColor3f(0.529f, 0.580f, 0.655f); // rgba(135, 148, 167
    glBegin(GL_POLYGON);
        glVertex2i(537.6319931227231,925.0172254348124);
        glVertex2i(267.1294368367092,871.8895851634056);
        glVertex2i(267.7789648777846,860.8476084651237);
        glVertex2i(537.5509567071596,913.2537376725317);
    glEnd();
    glColor3f(0.529f, 0.580f, 0.655f); // rgba(135, 148, 167
    glBegin(GL_POLYGON);
        glVertex2i(537.6319931227231,925.0172254348124);
        glVertex2i(537.5509567071596,913.2537376725317);
        glVertex2i(809.0712496918435,847.9486322691131);
        glVertex2i(809.9788425211808,858.7001165551087);
    glEnd();
    glColor3f(0.109f, 0.196f, 0.278f); // rgba(28, 50, 71)
    glBegin(GL_POLYGON);
        glVertex2i(537.5509567071596,913.2537376725317);
        glVertex2i(267.7789648777846,860.8476084651237);
        glVertex2i(276.2697164608907,849.111925625926);
        glVertex2i(537.394567350303,899.0519974896224);
    glEnd();
    glColor3f(0.109f, 0.196f, 0.278f); // rgba(28, 50, 71)
    glBegin(GL_POLYGON);
        glVertex2i(537.5509567071596,913.2537376725317);
        glVertex2i(809.0712496918435,847.9486322691131);
        glVertex2i(800.8751439961561,836.9404947279352);
        glVertex2i(537.394567350303,899.0519974896224);
    glEnd();
    glColor3f(0.207f, 0.419f, 0.517f);//rgba(53, 107, 132)
    glBegin(GL_POLYGON);
    glVertex2i(323, 500);
    glVertex2i(323, 598);
    glVertex2i(760, 598);
    glVertex2i(760, 500);

    glEnd();

    glColor3f(0.584f, 0.627f, 0.678f);
    glBegin(GL_POLYGON);
    glVertex2i(306, 855);
    glVertex2i(323, 858);
    glVertex2i(323, 501);
    glVertex2i(303, 501);

    glEnd();
    glColor3f(0.584f, 0.627f, 0.678f);
    glBegin(GL_POLYGON);
    glVertex2i(775, 844);
    glVertex2i(760, 847);
    glVertex2i(760, 503);
    glVertex2i(778, 504);

    glEnd();
    glColor3f(0.354f, 0.557f, 0.643f); //rgba(90, 142, 164)//GLASS
    glBegin(GL_POLYGON);
    glVertex2i(321, 825);
    glVertex2i(763, 817);
    glVertex2i(761, 739);
    glVertex2i(322, 749);

    glEnd();

    glColor3f(0.584f, 0.627f, 0.678f); //rgba(149, 160, 173)
    glBegin(GL_POLYGON);
        glVertex2i(537.394567350303,899.0519974896224);
        glVertex2i(320.9355954620036,857.4685329817205);
        glVertex2i(321.0230255903225,825.3711232474005);
        glVertex2i(763.1290981311033,817.0926274156968);
        glVertex2i(762.2427045128001,846.3436168197035);
    glEnd();
    glColor3f(0.584f, 0.627f, 0.678f);
    glBegin(GL_POLYGON);
    glVertex2i(761, 739);
    glVertex2i(761, 729);
    glVertex2i(321, 737);
    glVertex2i(322, 749);

    glEnd();
    glColor3f(0.354f, 0.557f, 0.643f); //rgba(90, 142, 164)//GLASS
    glBegin(GL_POLYGON);
    glVertex2i(321, 737);
    glVertex2i(761, 729);
    glVertex2i(760, 600);
    glVertex2i(322, 605);

    glEnd();
    glColor3f(0.584f, 0.627f, 0.678f);
    glBegin(GL_POLYGON);
    glVertex2i(322, 676);
    glVertex2i(322, 672);
    glVertex2i(761, 665);
    glVertex2i(761, 671);

    glEnd();
    glColor3f(0.584f, 0.627f, 0.678f);
    glBegin(GL_POLYGON);
    glVertex2i(760, 600);
    glVertex2i(322, 605);
    glVertex2i(322, 595);
    glVertex2i(760, 588);

    glEnd();
    glColor3f(0.584f, 0.627f, 0.678f);
    glBegin(GL_LINES);
    glVertex2i(353, 824);
    glVertex2i(352, 747);
    glEnd();
    glColor3f(0.584f, 0.627f, 0.678f);
    glBegin(GL_LINES);
    glVertex2i(383, 823);
    glVertex2i(383, 746);
    glEnd();
    glColor3f(0.584f, 0.627f, 0.678f);
    glBegin(GL_LINES);
    glVertex2i(416, 822);
    glVertex2i(417, 747);
    glEnd();
    glColor3f(0.584f, 0.627f, 0.678f);
    glBegin(GL_LINES);
    glVertex2i(465, 821);
    glVertex2i(463, 744);
    glEnd();
    glColor3f(0.584f, 0.627f, 0.678f);
    glBegin(GL_LINES);
    glVertex2i(497, 820);
    glVertex2i(498, 744);
    glEnd();
    glColor3f(0.584f, 0.627f, 0.678f);
    glBegin(GL_LINES);
    glVertex2i(569, 817);
    glVertex2i(570, 741);
    glEnd();
    glColor3f(0.584f, 0.627f, 0.678f);
    glBegin(GL_LINES);
    glVertex2i(603, 817);
    glVertex2i(605, 740);
    glEnd();
    glColor3f(0.584f, 0.627f, 0.678f);
    glBegin(GL_LINES);
    glVertex2i(637, 818);
    glVertex2i(637, 740);
    glEnd();
    glColor3f(0.584f, 0.627f, 0.678f);
    glBegin(GL_LINES);
    glVertex2i(668, 817);
    glVertex2i(669, 740);
    glEnd();
    glColor3f(0.584f, 0.627f, 0.678f);
    glBegin(GL_LINES);
    glVertex2i(699, 816);
    glVertex2i(700, 740);
    glEnd();
    glColor3f(0.584f, 0.627f, 0.678f);
    glBegin(GL_LINES);
    glVertex2i(729, 815);
    glVertex2i(729, 739);
    glEnd();
    glColor3f(0.584f, 0.627f, 0.678f);
    glBegin(GL_LINES);
    glVertex2i(323, 625);
    glVertex2i(762, 625);
    glEnd();
    glColor3f(0.584f, 0.627f, 0.678f);
    glBegin(GL_LINES);
    glVertex2i(353, 736);
    glVertex2i(353, 626);
    glEnd();
    glColor3f(0.584f, 0.627f, 0.678f);
    glBegin(GL_LINES);
    glVertex2i(383, 736);
    glVertex2i(383, 628);
    glEnd();
    glColor3f(0.584f, 0.627f, 0.678f);
    glBegin(GL_LINES);
    glVertex2i(416, 735);
    glVertex2i(416, 625);
    glEnd();
    glColor3f(0.584f, 0.627f, 0.678f);
    glBegin(GL_LINES);
    glVertex2i(463, 735);
    glVertex2i(463, 626);
    glEnd();
    glColor3f(0.584f, 0.627f, 0.678f);
    glBegin(GL_LINES);
    glVertex2i(498, 734);
    glVertex2i(498, 623);
    glEnd();
    glColor3f(0.584f, 0.627f, 0.678f);
    glBegin(GL_LINES);
    glVertex2i(569, 732);
    glVertex2i(569, 622);
    glEnd();
    glColor3f(0.584f, 0.627f, 0.678f);
    glBegin(GL_LINES);
    glVertex2i(606, 731);
    glVertex2i(606, 623);
    glEnd();
    glColor3f(0.584f, 0.627f, 0.678f);
    glBegin(GL_LINES);
    glVertex2i(637, 733);
    glVertex2i(637, 620);
    glEnd();
    glColor3f(0.584f, 0.627f, 0.678f);
    glBegin(GL_LINES);
    glVertex2i(670, 733);
    glVertex2i(670, 621);
    glEnd();
    glColor3f(0.584f, 0.627f, 0.678f);
    glBegin(GL_LINES);
    glVertex2i(698, 731);
    glVertex2i(699, 623);
    glEnd();
    glColor3f(0.584f, 0.627f, 0.678f);
    glBegin(GL_LINES);
    glVertex2i(730, 730);
    glVertex2i(730, 622);
    glEnd();
    glColor3f(0.584f, 0.627f, 0.678f);
    glBegin(GL_POLYGON);
    glVertex2i(530, 820);
    glVertex2i(538, 820);
    glVertex2i(538, 624);
    glVertex2i(530, 624);

    glEnd();
    glColor3f(0.584f, 0.627f, 0.678f);
    glBegin(GL_POLYGON);
    glVertex2i(322, 624);
    glVertex2i(322, 628);
    glVertex2i(763, 626);
    glVertex2i(763, 630);

    glEnd();
    glColor3f(0.584f, 0.627f, 0.678f);
    glBegin(GL_POLYGON);
    glVertex2i(340, 500);
    glVertex2i(352, 500);
    glVertex2i(352, 594);
    glVertex2i(340, 594);

    glEnd();
    glColor3f(0.584f, 0.627f, 0.678f);
    glBegin(GL_POLYGON);
    glVertex2i(408, 500);
    glVertex2i(402, 500);
    glVertex2i(402, 594);
    glVertex2i(408, 594);

    glEnd();
    glColor3f(0.0f, 0.0f, 0.01f);
    glBegin(GL_POLYGON);
    glVertex2i(355, 500);
    glVertex2i(355, 568);
    glVertex2i(391, 568);
    glVertex2i(391, 500);

    glEnd();
    glColor3f(0.0f, 0.0f, 0.01f);
    glBegin(GL_POLYGON);
    glVertex2i(408, 500);
    glVertex2i(408, 568);
    glVertex2i(480, 568);
    glVertex2i(480, 500);

    glEnd();
    glColor3f(0.0f, 0.0f, 0.01f);
    glBegin(GL_POLYGON);
    glVertex2i(488, 500);
    glVertex2i(488, 588);
    glVertex2i(731, 588);
    glVertex2i(731, 500);

    glEnd();
    glColor3f(0.584f, 0.627f, 0.678f);
    glBegin(GL_POLYGON);
    glVertex2i(524, 500);
    glVertex2i(524, 588);
    glVertex2i(543, 588);
    glVertex2i(543, 500);

    glEnd();
    glColor3f(0.584f, 0.627f, 0.678f);
    glBegin(GL_POLYGON);
    glVertex2i(408, 500);
    glVertex2i(402, 500);
    glVertex2i(402, 594);
    glVertex2i(408, 594);

    glEnd();
    glColor3f(0.584f, 0.627f, 0.678f);
    glBegin(GL_POLYGON);
    glVertex2i(563, 500);
    glVertex2i(575, 500);
    glVertex2i(575, 594);
    glVertex2i(563, 594);

    glEnd();
    glColor3f(0.584f, 0.627f, 0.678f);
    glBegin(GL_POLYGON);
    glVertex2i(650, 500);
    glVertex2i(650, 588);
    glVertex2i(660, 588);
    glVertex2i(660, 500);

    glEnd();
    glColor3f(0.0f, 0.219f, 0.34f);//rgba(2, 56, 87)
    glBegin(GL_POLYGON);
    glVertex2i(591, 500);
    glVertex2i(591, 566);
    glVertex2i(645, 566);
    glVertex2i(645, 500);

    glEnd();
    glColor3f(0.0f, 0.219f, 0.34f);//rgba(2, 56, 87)
    glBegin(GL_POLYGON);
    glVertex2i(663, 570);
    glVertex2i(663, 588);
    glVertex2i(760, 588);
    glVertex2i(760, 570);


    glEnd();
    glColor3f(0.827f, 0.517f, 0.145f);//rgba(211, 132, 37)
    glBegin(GL_POLYGON);
    glVertex2i(777, 503);
    glVertex2i(777, 801);
    glVertex2i(900, 809);
    glVertex2i(900, 500);
    glEnd();
    glColor3f(0.372f, 0.509f, 0.611f);//rgba(95, 130, 156)
    glBegin(GL_POLYGON);
    glVertex2i(900, 815);
    glVertex2i(916, 815);
    glVertex2i(916, 500);
    glVertex2i(900, 500);
    glEnd();
    glColor3f(0.372f, 0.509f, 0.611f);//rgba(95, 130, 156)
    glBegin(GL_POLYGON);
    glVertex2i(776, 809);
    glVertex2i(776, 800);
    glVertex2i(816, 815);
    glVertex2i(816, 826);
    glEnd();
    glColor3f(0.372f, 0.509f, 0.611f);//rgba(95, 130, 156)
    glBegin(GL_POLYGON);
    glVertex2i(816, 815);
    glVertex2i(816, 826);
    glVertex2i(888, 825);
    glVertex2i(888, 813);
    glEnd();
    glColor3f(0.372f, 0.509f, 0.611f);//rgba(95, 130, 156)
    glBegin(GL_POLYGON);
    glVertex2i(888, 825);
    glVertex2i(888, 813);
    glVertex2i(899, 815);
    glVertex2i(900, 826);
    glEnd();
    glColor3f(0.372f, 0.509f, 0.611f);//rgba(95, 130, 156)
    glBegin(GL_POLYGON);
    glVertex2i(899, 815);
    glVertex2i(900, 826);
    glVertex2i(916, 815);
    glEnd();
    glColor3f(0.372f, 0.509f, 0.611f);//rgba(95, 130, 156)
    glBegin(GL_POLYGON);
    glVertex2i(805, 815);
    glVertex2i(805, 574);
    glVertex2i(820, 575);
    glVertex2i(824, 815);
    glEnd();
    glColor3f(0.0f, 0.274f, 0.443f);//rgba(0, 70, 113)
    glBegin(GL_POLYGON);
    glVertex2i(822, 737);
    glVertex2i(883, 735);
    glVertex2i(883, 575);
    glVertex2i(820, 575);
    glEnd();
    glColor3f(0.0f, 0.0f, 0.0f);
    glBegin(GL_POLYGON);
    glVertex2i(822, 737);
    glVertex2i(883, 735);
    glVertex2i(883, 727);
    glVertex2i(820, 729);
    glEnd();
    glColor3f(1.0f, 1.0f, 1.0f);
    glBegin(GL_LINES);
    glVertex2i(883, 727);
    glVertex2i(820, 729);
    glEnd();
    glColor3f(1.0f, 1.0f, 1.0f);
    glBegin(GL_LINES);
    glVertex2i(883, 727);
    glVertex2i(883, 573);
    glEnd();
    glColor3f(1.0f, 1.0f, 1.0f);
    glBegin(GL_LINES);
    glVertex2i(853, 727);
    glVertex2i(853, 573);
    glEnd();
    glColor3f(0.0f, 0.0f, 0.0f);
    glBegin(GL_POLYGON);
    glVertex2i(777, 718);
    glVertex2i(806, 725);
    glVertex2i(806, 736);
    glVertex2i(777, 726);
    glEnd();
    glColor3f(1.0f, 1.0f, 1.0f);
    glBegin(GL_LINES);
    glVertex2i(806, 725);
    glVertex2i(777, 717);
    glEnd();
    glColor3f(1.0f, 1.0f, 1.0f);
    glBegin(GL_LINES);
    glVertex2i(823, 728);
    glVertex2i(823, 573);
    glEnd();
    glColor3f(0.0f, 0.274f, 0.443f);//rgba(0, 70, 113)
    glBegin(GL_POLYGON);
    glVertex2i(778, 716);
    glVertex2i(806, 725);
    glVertex2i(806, 575);
    glVertex2i(778, 570);
    glEnd();
    glColor3f(0.372f, 0.509f, 0.611f);//rgba(0, 70, 113)
    glBegin(GL_POLYGON);
    glVertex2i(777, 570);
    glVertex2i(777, 560);
    glVertex2i(808, 565);
    glVertex2i(808, 575);
    glEnd();
    glColor3f(0.372f, 0.509f, 0.611f);//rgba(0, 70, 113)
    glBegin(GL_POLYGON);
    glVertex2i(808, 565);
    glVertex2i(808, 575);
    glVertex2i(1048, 575);
    glVertex2i(1048, 565);
    glEnd();
    glColor3f(0.0f, 0.0f, 0.0f);
    glBegin(GL_POLYGON);
    glVertex2i(809, 503);
    glVertex2i(809, 565);
    glVertex2i(777, 560);
    glVertex2i(777, 503);
    glEnd();
    glColor3f(0.372f, 0.509f, 0.611f);
    glBegin(GL_POLYGON);
    glVertex2i(809, 502);
    glVertex2i(823, 502);
    glVertex2i(823, 565);
    glVertex2i(809, 565);
    glEnd();
    glColor3f(0.0f, 0.0f, 0.0f);
    glBegin(GL_POLYGON);
    glVertex2i(823, 502);
    glVertex2i(823, 565);
    glVertex2i(880, 565);
    glVertex2i(880, 502);
    glEnd();
    glColor3f(1.0f, 1.0f, 1.0f);
    glBegin(GL_LINES);
    glVertex2i(881, 565);
    glVertex2i(881, 502);
    glEnd();
    glColor3f(1.0f, 1.0f, 1.0f);
    glBegin(GL_LINES);
    glVertex2i(877, 565);
    glVertex2i(823, 565);
    glEnd();
    glColor3f(1.0f, 1.0f, 1.0f);
    glBegin(GL_LINES);
    glVertex2i(850, 565);
    glVertex2i(850, 502);
    glEnd();
    glColor3f(0.372f, 0.509f, 0.611f);
    glBegin(GL_POLYGON);
    glVertex2i(777, 800);
    glVertex2i(917, 810);
    glVertex2i(900, 825);
    glVertex2i(826, 821);
    glEnd();
    glColor3f(0.827f, 0.517f, 0.145f);
    glBegin(GL_POLYGON);
    glVertex2i(916, 575);
    glVertex2i(916, 768);
    glVertex2i(1028, 775);
    glVertex2i(1028, 570);
    glEnd();
    glColor3f(0.372f, 0.509f, 0.611f);
    glBegin(GL_POLYGON);
    glVertex2i(916, 768);
    glVertex2i(1028, 775);
    glVertex2i(1028, 792);
    glVertex2i(916, 784);
    glEnd();
    glColor3f(0.372f, 0.509f, 0.611f);
    glBegin(GL_POLYGON);
    glVertex2i(1028, 775);
    glVertex2i(1028, 792);
    glVertex2i(1050, 792);
    glVertex2i(1050, 775);
    glEnd();
    glColor3f(0.372f, 0.509f, 0.611f);
    glBegin(GL_POLYGON);
    glVertex2i(1028, 775);
    glVertex2i(1050, 775);
    glVertex2i(1050, 570);
    glVertex2i(1028, 570);
    glEnd();
    glColor3f(0.354f, 0.557f, 0.643f);
    glBegin(GL_POLYGON);
    glVertex2i(951, 682);
    glVertex2i(951, 624);
    glVertex2i(1000, 629);
    glVertex2i(1000, 688);
    glEnd();
    glColor3f(1.0f, 1.0f, 1.0f);
    glBegin(GL_LINES);
    glVertex2i(951, 682);
    glVertex2i(951, 624);
    glEnd();
    glColor3f(1.0f, 1.0f, 1.0f);
    glBegin(GL_LINES);
    glVertex2i(951, 624);
    glVertex2i(1000, 629);
    glEnd();
    glColor3f(1.0f, 1.0f, 1.0f);
    glBegin(GL_LINES);
    glVertex2i(1000, 688);
    glVertex2i(1000, 629);
    glEnd();
    glColor3f(1.0f, 1.0f, 1.0f);
    glBegin(GL_LINES);
    glVertex2i(951, 682);
    glVertex2i(1000, 688);
    glEnd();
    glColor3f(1.0f, 1.0f, 1.0f);
    glBegin(GL_LINES);
    glVertex2i(978, 682);
    glVertex2i(978, 629);
    glEnd();
    glColor3f(0.0f, 0.0f, 0.0f);
    glBegin(GL_POLYGON);
    glVertex2i(917, 500);
    glVertex2i(917, 565);
    glVertex2i(1048, 565);
    glVertex2i(1048, 500);
    glEnd();
    glColor3f(0.564f, 0.604f, 0.65f); //rgba(144, 154, 166)
    glBegin(GL_POLYGON);
    glVertex2i(1048, 747);
    glVertex2i(1048, 687);
    glVertex2i(1251, 725);
    glVertex2i(1251, 781);
    glEnd();
    glColor3f(0.564f, 0.604f, 0.65f); //rgba(144, 154, 166)
    glBegin(GL_POLYGON);
    glVertex2i(1048, 642);
    glVertex2i(1048, 615);
    glVertex2i(1600, 655);
    glVertex2i(1600, 700);
    glEnd();
    glColor3f(0.882f, 0.827f, 0.698f); //rgba(225, 211, 178)
    glBegin(GL_POLYGON);
    glVertex2i(1048, 642);
    glVertex2i(1048, 635);
    glVertex2i(1600, 681);
    glVertex2i(1600, 700);
    glEnd();
    glColor3f(0.564f, 0.604f, 0.65f); //rgba(144, 154, 166)
    glBegin(GL_POLYGON);
    glVertex2i(1251, 870);
    glVertex2i(1251, 725);
    glVertex2i(1600, 800);
    glVertex2i(1600, 1000);
    glEnd();

    glColor3f(0.564f, 0.604f, 0.65f); //rgba(144, 154, 166)
    glBegin(GL_POLYGON);
    glVertex2i(1232, 874);
    glVertex2i(1228, 883);
    glVertex2i(1600, 1034);
    glVertex2i(1600, 1020);
    glEnd();
    glColor3f(0.44f, 0.494f, 0.553f);//rgba(112, 126, 141)
    glBegin(GL_LINES);
    glVertex2i(1262, 773);
    glVertex2i(1262, 872);
    glEnd();
    glColor3f(0.44f, 0.494f, 0.553f);//rgba(112, 126, 141)
    glBegin(GL_LINES);
    glVertex2i(1262, 773);
    glVertex2i(1600, 845);
    glEnd();
    glColor3f(0.44f, 0.494f, 0.553f);//rgba(112, 126, 141)
    glBegin(GL_LINES);
    glVertex2i(1262, 805);
    glVertex2i(1600, 895);
    glEnd();
    glColor3f(0.44f, 0.494f, 0.553f);//rgba(112, 126, 141)
    glBegin(GL_LINES);
    glVertex2i(1262, 849);
    glVertex2i(1600, 953);
    glEnd();
    glColor3f(0.44f, 0.494f, 0.553f);//rgba(112, 126, 141)
    glBegin(GL_LINES);
    glVertex2i(1293, 735);
    glVertex2i(1293, 885);
    glEnd();
    glColor3f(0.44f, 0.494f, 0.553f);//rgba(112, 126, 141)
    glBegin(GL_LINES);
    glVertex2i(1333, 745);
    glVertex2i(1333, 903);
    glEnd();
    glColor3f(0.44f, 0.494f, 0.553f);//rgba(112, 126, 141)
    glBegin(GL_LINES);
    glVertex2i(1375, 752);
    glVertex2i(1375, 918);
    glEnd();
    glColor3f(0.44f, 0.494f, 0.553f);//rgba(112, 126, 141)
    glBegin(GL_LINES);
    glVertex2i(1413, 761);
    glVertex2i(1413, 934);
    glEnd();
    glColor3f(0.44f, 0.494f, 0.553f);//rgba(112, 126, 141)
    glBegin(GL_LINES);
    glVertex2i(1454, 770);
    glVertex2i(1454, 950);
    glEnd();
    glColor3f(0.44f, 0.494f, 0.553f);//rgba(112, 126, 141)
    glBegin(GL_LINES);
    glVertex2i(1500, 777);
    glVertex2i(1500, 967);
    glEnd();
    glColor3f(0.44f, 0.494f, 0.553f);//rgba(112, 126, 141)
    glBegin(GL_LINES);
    glVertex2i(1550, 787);
    glVertex2i(1550, 991);
    glEnd();
    glColor3f(0.0f, 0.0f, 0.01f);
    glBegin(GL_POLYGON);
    glVertex2i(1232, 874);
    glVertex2i(1254, 870);
    glVertex2i(1600, 1000);
    glVertex2i(1600, 1020);
    glEnd();
    glColor3f(0.2f, 0.2f, 0.2f);
    glBegin(GL_POLYGON);
    glVertex2i(1127, 701);
    glVertex2i(1127, 671);
    glVertex2i(1600, 743);
    glVertex2i(1600, 800);
    glEnd();
    glColor3f(0.796f, 0.78f, 0.737f);//rgba(203, 199, 188)
    glBegin(GL_POLYGON);
    glVertex2i(1234, 724);
    glVertex2i(1234, 663);
    glVertex2i(1250, 663);
    glVertex2i(1250, 725);
    glEnd();
    glColor3f(0.796f, 0.78f, 0.737f);//rgba(203, 199, 188)
    glBegin(GL_POLYGON);
    glVertex2i(1264, 729);
    glVertex2i(1264, 665);
    glVertex2i(1283, 665);
    glVertex2i(1283, 730);
    glEnd();
    glColor3f(0.796f, 0.78f, 0.737f);//rgba(203, 199, 188)
    glBegin(GL_POLYGON);
    glVertex2i(1406, 754);
    glVertex2i(1406, 680);
    glVertex2i(1427, 680);
    glVertex2i(1427, 760);
    glEnd();
    glColor3f(0.06f, 0.18f, 0.235f);//rgba(15, 47, 60)
    glBegin(GL_POLYGON);
    glVertex2i(917, 565);
    glVertex2i(900, 565);
    glVertex2i(900, 500);
    glVertex2i(917, 500);
    glEnd();
    glColor3f(0.06f, 0.18f, 0.235f);//rgba(15, 47, 60)
    glBegin(GL_POLYGON);
    glVertex2i(1028, 565);
    glVertex2i(1028, 500);
    glVertex2i(1050, 500);
    glVertex2i(1050, 565);
    glEnd();
    glColor3f(0.796f, 0.78f, 0.737f);//rgba(203, 199, 188)
    glBegin(GL_POLYGON);
    glVertex2i(1048, 558);
    glVertex2i(1048, 565);
    glVertex2i(1268, 586);
    glVertex2i(1268, 571);
    glEnd();
    glColor3f(0.796f, 0.78f, 0.737f);//rgba(203, 199, 188)
    glBegin(GL_POLYGON);
    glVertex2i(1264, 630);
    glVertex2i(1264, 515);
    glVertex2i(1285, 515);
    glVertex2i(1285, 635);
    glEnd();
    glColor3f(0.354f, 0.557f, 0.643f);//rgba(203, 199, 188)
    glBegin(GL_POLYGON);
    glVertex2i(1048, 568);
    glVertex2i(1048, 630);
    glVertex2i(1264, 658);
    glVertex2i(1264, 585);
    glEnd();
    glColor3f(0.06f, 0.18f, 0.235f);//rgba(203, 199, 188)
    glBegin(GL_POLYGON);
    glVertex2i(1048, 558);
    glVertex2i(1048, 500);
    glVertex2i(1264, 515);
    glVertex2i(1264, 568);
    glEnd();
    glColor3f(0.32f, 0.33f, 0.33f);//rgba(83, 86, 86)
    glBegin(GL_POLYGON);
    glVertex2i(1124, 798);
    glVertex2i(1124, 754);
    glVertex2i(1223, 774);
    glVertex2i(1223, 828);
    glEnd();
    glColor3f(0.32f, 0.33f, 0.33f);//rgba(83, 86, 86)
    glBegin(GL_POLYGON);
    glVertex2i(1223, 774);
    glVertex2i(1223, 828);
    glVertex2i(1252, 827);
    glVertex2i(1252, 780);
    glEnd();
    glColor3f(0.70f, 0.69f, 0.678f);//rgb(180, 177, 173)
    glBegin(GL_LINES);
    glVertex2i(1223, 774);
    glVertex2i(1223, 828);
    glEnd();
    glColor3f(0.70f, 0.69f, 0.678f);//rgb(180, 177, 173)
    glBegin(GL_LINES);
    glVertex2i(1223, 828);
    glVertex2i(1252, 827);
    glEnd();
    glColor3f(0.70f, 0.69f, 0.678f);//rgb(180, 177, 173)
    glBegin(GL_LINES);
    glVertex2i(1223, 828);
    glVertex2i(1126, 797);
    glEnd();
    glColor3f(0.70f, 0.69f, 0.678f);//rgb(180, 177, 173)
    glBegin(GL_LINES);
    glVertex2i(1123, 797);
    glVertex2i(1123, 753);
    glEnd();
    glColor3f(0.70f, 0.69f, 0.678f);//rgb(180, 177, 173)
    glBegin(GL_LINES);
    glVertex2i(1153, 807);
    glVertex2i(1153, 758);
    glEnd();
    glColor3f(0.70f, 0.69f, 0.678f);//rgb(180, 177, 173)
    glBegin(GL_LINES);
    glVertex2i(1188, 816);
    glVertex2i(1188, 763);
    glEnd();
    glColor3f(1.0f, 1.0f, 1.0f);//rgb(180, 177, 173)
    glBegin(GL_LINES);
    glVertex2i(1260, 690);
    glVertex2i(1260, 665);
    glEnd();
    glColor3f(1.0f, 1.0f, 1.0f);//rgb(180, 177, 173)
    glBegin(GL_LINES);
    glVertex2i(1294, 698);
    glVertex2i(1294, 668);
    glEnd();
    glColor3f(1.0f, 1.0f, 1.0f);//rgb(180, 177, 173)
    glBegin(GL_LINES);
    glVertex2i(1321, 700);
    glVertex2i(1321, 670);
    glEnd();
    glColor3f(1.0f, 1.0f, 1.0f);//rgb(180, 177, 173)
    glBegin(GL_LINES);
    glVertex2i(1380, 712);
    glVertex2i(1380, 675);
    glEnd();
    glColor3f(0.354f, 0.557f, 0.643f);//rgba(203, 199, 188)
    glBegin(GL_POLYGON);
    glVertex2i(1048, 687);
    glVertex2i(1048, 642);
    glVertex2i(1264, 662);
    glVertex2i(1264, 729);
    glEnd();
    glColor3f(0.354f, 0.557f, 0.643f);//rgba(203, 199, 188)
    glBegin(GL_POLYGON);
    glVertex2i(1440, 645);
    glVertex2i(1440, 483);
    glVertex2i(1484, 483);
    glVertex2i(1484, 655);
    glEnd();
    glColor3f(0.443f, 0.196f, 0.067f);//rgba(113, 50, 17)
    glBegin(GL_POLYGON);
    glVertex2i(1440, 645);
    glVertex2i(1440, 483);
    glVertex2i(1278, 515);
    glVertex2i(1278, 633);
    glEnd();
    glColor3f(0.0f, 0.11f, 0.227f);//rgba(0, 28, 58)
    glBegin(GL_POLYGON);
    glVertex2i(1483, 650);
    glVertex2i(1483, 500);
    glVertex2i(1600, 500);
    glVertex2i(1600, 655);
    glEnd();
    glColor3f(0.75f, 0.737f, 0.68f);//rgba(191, 188, 174)
    glBegin(GL_POLYGON);
    glVertex2i(1480, 500);
    glVertex2i(1475, 470);
    glVertex2i(1600, 470);
    glVertex2i(1600, 500);
    glVertex2i(1500, 500);
    glEnd();
    glColor3f(1.0f, 1.0f, 1.0f);
    glBegin(GL_LINES);
    glVertex2i(1558, 500);
    glVertex2i(1558, 650);
    glEnd();
    glColor3f(0.57f, 0.615f, 0.655f);//rgba(146, 157, 167)
    glBegin(GL_POLYGON);
    glVertex2i(170, 768);
    glVertex2i(170, 753);
    glVertex2i(306, 753);
    glVertex2i(306, 768);
    glEnd();
    glColor3f(0.0f, 0.0f, 0.0f);
    glBegin(GL_POLYGON);
    glVertex2i(170, 753);
    glVertex2i(176, 749);
    glVertex2i(306, 749);
    glVertex2i(306, 753);
    glEnd();
    glColor3f(0.57f, 0.615f, 0.655f);
    glBegin(GL_POLYGON);
    glVertex2i(176, 750);
    glVertex2i(176, 715);
    glVertex2i(306, 715);
    glVertex2i(306, 750);
    glEnd();
    glColor3f(0.407f, 0.486f, 0.545f);
    glBegin(GL_LINES);
    glVertex2i(190, 750);
    glVertex2i(190, 715);
    glEnd();
    glColor3f(0.407f, 0.486f, 0.545f);
    glBegin(GL_LINES);
    glVertex2i(208, 750);
    glVertex2i(208, 715);
    glEnd();
    glColor3f(0.407f, 0.486f, 0.545f);
    glBegin(GL_LINES);
    glVertex2i(228, 750);
    glVertex2i(228, 715);
    glEnd();
    glColor3f(0.407f, 0.486f, 0.545f);
    glBegin(GL_LINES);
    glVertex2i(255, 750);
    glVertex2i(255, 715);
    glEnd();
    glColor3f(0.407f, 0.486f, 0.545f);//rgba(104, 124, 139)
    glBegin(GL_LINES);
    glVertex2i(278, 750);
    glVertex2i(278, 715);
    glEnd();
    glColor3f(0.58f, 0.71f, 0.0f);//rgba(148, 182, 0)
    glBegin(GL_POLYGON);
    glVertex2i(134, 716);
    glVertex2i(118, 707);
    glVertex2i(305, 707);
    glVertex2i(305, 716);
    glEnd();
    glColor3f(0.6f, 0.635f, 0.682f);//rgba(153, 162, 174)
    glBegin(GL_POLYGON);
    glVertex2i(123, 706);
    glVertex2i(123, 684);
    glVertex2i(305, 684);
    glVertex2i(305, 706);
    glEnd();
    glColor3f(0.0f, 0.23f, 0.384f);//rgba(0, 59, 98)
    glBegin(GL_POLYGON);
    glVertex2i(130, 684);
    glVertex2i(130, 575);
    glVertex2i(280, 575);
    glVertex2i(280, 684);
    glEnd();
    glColor3f(0.835f, 0.52f, 0.15f);//rgba(213, 133, 39)
    glBegin(GL_POLYGON);
    glVertex2i(280, 575);
    glVertex2i(280, 684);
    glVertex2i(305, 684);
    glVertex2i(305, 575);
    glEnd();
    glColor3f(1.0f, 1.0f, 1.0f);//rgba(99, 135, 163)
    glBegin(GL_LINES);
    glVertex2i(280, 575);
    glVertex2i(280, 684);
    glEnd();
    glColor3f(1.0f, 1.0f, 1.0f);//rgba(99, 135, 163)
    glBegin(GL_LINES);
    glVertex2i(130, 575);
    glVertex2i(280, 575);
    glEnd();
    glColor3f(1.0f, 1.0f, 1.0f);//rgba(99, 135, 163)
    glBegin(GL_LINES);
    glVertex2i(130, 684);
    glVertex2i(130, 575);
    glEnd();
    glColor3f(1.0f, 1.0f, 1.0f);//rgba(99, 135, 163)
    glBegin(GL_LINES);
    glVertex2i(130, 684);
    glVertex2i(280, 684);
    glEnd();
    glColor3f(1.0f, 1.0f, 1.0f);//rgba(99, 135, 163)
    glBegin(GL_LINES);
    glVertex2i(163, 684);
    glVertex2i(163, 575);
    glEnd();
    glColor3f(1.0f, 1.0f, 1.0f);//rgba(99, 135, 163)
    glBegin(GL_LINES);
    glVertex2i(193, 684);
    glVertex2i(193, 575);
    glEnd();
    glColor3f(1.0f, 1.0f, 1.0f);//rgba(99, 135, 163)
    glBegin(GL_LINES);
    glVertex2i(225, 684);
    glVertex2i(225, 575);
    glEnd();
    glColor3f(1.0f, 1.0f, 1.0f);//rgba(99, 135, 163)
    glBegin(GL_LINES);
    glVertex2i(255, 684);
    glVertex2i(255, 575);
    glEnd();
    glColor3f(1.0f, 1.0f, 1.0f);//rgba(99, 135, 163)
    glBegin(GL_LINES);
    glVertex2i(255, 684);
    glVertex2i(255, 575);
    glEnd();
    glColor3f(1.0f, 1.0f, 1.0f);//rgba(99, 135, 163)
    glBegin(GL_LINES);
    glVertex2i(130, 630);
    glVertex2i(280, 630);
    glEnd();
    glColor3f(0.57f, 0.61f, 0.66f);//rgba(146, 156, 169)
    glBegin(GL_POLYGON);
    glVertex2i(123, 575);
    glVertex2i(123, 560);
    glVertex2i(305, 560);
    glVertex2i(305, 575);
    glEnd();
    glColor3f(0.0f, 0.0f, 0.01f);//rgba(146, 156, 169)
    glBegin(GL_POLYGON);
    glVertex2i(123, 500);
    glVertex2i(123, 560);
    glVertex2i(305, 560);
    glVertex2i(305, 500);
    glEnd();
    glColor3f(0.44f, 0.58f, 0.64f);//rgba(112, 148, 164)
    glBegin(GL_POLYGON);
    glVertex2i(200, 500);
    glVertex2i(200, 560);
    glVertex2i(220, 560);
    glVertex2i(220, 500);
    glEnd();
    glColor3f(0.1f, 0.4f, 0.1f);//rgba(29, 102, 27)
    glBegin(GL_POLYGON);
    glVertex2i(0, 488);
    glVertex2i(0, 520);
    glVertex2i(1040, 520);
    glVertex2i(1040, 488);
    glEnd();
    glColor3f(0.3f, 0.556f, 0.055f);//rgba(76, 142, 14)
    glBegin(GL_POLYGON);
    glVertex2i(0, 520);
    glVertex2i(50, 540);
    glVertex2i(1000, 540);
    glVertex2i(1040, 520);
    glEnd();
    glColor3f(0.1f, 0.4f, 0.1f);//rgba(29, 102, 27)
    glBegin(GL_POLYGON);
    glVertex2i(1070, 488);
    glVertex2i(1070, 520);
    glVertex2i(1600, 480);
    glVertex2i(1600, 440);
    glEnd();
    glColor3f(0.3f, 0.556f, 0.055f);//rgba(76, 142, 14)
    glBegin(GL_POLYGON);
    glVertex2i(1070, 520);
    glVertex2i(1100, 530);
    glVertex2i(1600, 490);
    glVertex2i(1600, 480);
    glEnd();


    ////////////////  Tree

    glColor3f(0.62f, 0.52f, 0.32f);//rgba(158, 133, 82)
    glBegin(GL_POLYGON);
    glVertex2i(65, 460);
    glVertex2i(65, 610);
    glVertex2i(80, 610);
    glVertex2i(80, 460);
    glEnd();

    glColor3f(0.62f, 0.52f, 0.32f);//rgba(158, 133, 82)
    glBegin(GL_POLYGON);
    glVertex2i(65, 460);
    glVertex2i(60, 440);
    glVertex2i(85, 440);
    glVertex2i(80, 460);
    glEnd();
	drawFilledCircle(40,650,50,0.24f, 0.5f, 0.04f);
	drawFilledCircle(100,650,50,0.24f, 0.5f, 0.04f);
	drawFilledCircle(75,710,50,0.24f, 0.5f, 0.04f);

     glTranslatef(200.0f,0.0f,0.0f);
	glPushMatrix();
	glColor3f(0.62f, 0.52f, 0.32f);//rgba(158, 133, 82)
    glBegin(GL_POLYGON);
    glVertex2i(65, 460);
    glVertex2i(65, 610);
    glVertex2i(80, 610);
    glVertex2i(80, 460);
    glEnd();
	glColor3f(0.62f, 0.52f, 0.32f);//rgba(158, 133, 82)
    glBegin(GL_POLYGON);
    glVertex2i(65, 460);
    glVertex2i(60, 440);
    glVertex2i(85, 440);
    glVertex2i(80, 460);
    glEnd();
	drawFilledCircle(40,650,50,0.24f, 0.5f, 0.04f);
	drawFilledCircle(100,650,50,0.24f, 0.5f, 0.04f);
	drawFilledCircle(75,710,50,0.24f, 0.5f, 0.04f);
    glPopMatrix();

    glTranslatef(200.0f,0.0f,0.0f);
	glPushMatrix();
	glColor3f(0.62f, 0.52f, 0.32f);//rgba(158, 133, 82)
    glBegin(GL_POLYGON);
    glVertex2i(65, 460);
    glVertex2i(65, 610);
    glVertex2i(80, 610);
    glVertex2i(80, 460);
    glEnd();
	glColor3f(0.62f, 0.52f, 0.32f);//rgba(158, 133, 82)
    glBegin(GL_POLYGON);
    glVertex2i(65, 460);
    glVertex2i(60, 440);
    glVertex2i(85, 440);
    glVertex2i(80, 460);
    glEnd();
	drawFilledCircle(40,650,50,0.24f, 0.5f, 0.04f);
	drawFilledCircle(100,650,50,0.24f, 0.5f, 0.04f);
	drawFilledCircle(75,710,50,0.24f, 0.5f, 0.04f);
    glPopMatrix();

	glTranslatef(200.0f,0.0f,0.0f);
	glPushMatrix();
	glColor3f(0.62f, 0.52f, 0.32f);//rgba(158, 133, 82)
    glBegin(GL_POLYGON);
    glVertex2i(65, 460);
    glVertex2i(65, 610);
    glVertex2i(80, 610);
    glVertex2i(80, 460);
    glEnd();
	glColor3f(0.62f, 0.52f, 0.32f);//rgba(158, 133, 82)
    glBegin(GL_POLYGON);
    glVertex2i(65, 460);
    glVertex2i(60, 440);
    glVertex2i(85, 440);
    glVertex2i(80, 460);
    glEnd();
	drawFilledCircle(40,650,50,0.24f, 0.5f, 0.04f);
	drawFilledCircle(100,650,50,0.24f, 0.5f, 0.04f);
	drawFilledCircle(75,710,50,0.24f, 0.5f, 0.04f);
    glPopMatrix();

    glTranslatef(200.0f,0.0f,0.0f);
	glPushMatrix();
	glColor3f(0.62f, 0.52f, 0.32f);//rgba(158, 133, 82)
    glBegin(GL_POLYGON);
    glVertex2i(65, 460);
    glVertex2i(65, 610);
    glVertex2i(80, 610);
    glVertex2i(80, 460);
    glEnd();
	glColor3f(0.62f, 0.52f, 0.32f);//rgba(158, 133, 82)
    glBegin(GL_POLYGON);
    glVertex2i(65, 460);
    glVertex2i(60, 440);
    glVertex2i(85, 440);
    glVertex2i(80, 460);
    glEnd();
	drawFilledCircle(40,650,50,0.24f, 0.5f, 0.04f);
	drawFilledCircle(100,650,50,0.24f, 0.5f, 0.04f);
	drawFilledCircle(75,710,50,0.24f, 0.5f, 0.04f);
    glPopMatrix();

    glTranslatef(200.0f,0.0f,0.0f);
	glPushMatrix();
	glColor3f(0.62f, 0.52f, 0.32f);//rgba(158, 133, 82)
    glBegin(GL_POLYGON);
    glVertex2i(65, 460);
    glVertex2i(65, 610);
    glVertex2i(80, 610);
    glVertex2i(80, 460);
    glEnd();
	glColor3f(0.62f, 0.52f, 0.32f);//rgba(158, 133, 82)
    glBegin(GL_POLYGON);
    glVertex2i(65, 460);
    glVertex2i(60, 440);
    glVertex2i(85, 440);
    glVertex2i(80, 460);
    glEnd();
	drawFilledCircle(40,650,50,0.24f, 0.5f, 0.04f);
	drawFilledCircle(100,650,50,0.24f, 0.5f, 0.04f);
	drawFilledCircle(75,710,50,0.24f, 0.5f, 0.04f);
    glPopMatrix();

    glScalef(1.25,1.25,0);
    glTranslatef(200.0f,-120.0f,0.0f);
	glPushMatrix();
	glColor3f(0.62f, 0.52f, 0.32f);//rgba(158, 133, 82)
    glBegin(GL_POLYGON);
    glVertex2i(65, 460);
    glVertex2i(65, 610);
    glVertex2i(80, 610);
    glVertex2i(80, 460);
    glEnd();
	glColor3f(0.62f, 0.52f, 0.32f);//rgba(158, 133, 82)
    glBegin(GL_POLYGON);
    glVertex2i(65, 460);
    glVertex2i(60, 440);
    glVertex2i(85, 440);
    glVertex2i(80, 460);
    glEnd();
	drawFilledCircle(40,650,50,0.24f, 0.5f, 0.04f);
	drawFilledCircle(100,650,50,0.24f, 0.5f, 0.04f);
	drawFilledCircle(75,710,50,0.24f, 0.5f, 0.04f);
    glPopMatrix();

    glScalef(1.25,1.25,0);
    glTranslatef(100.0f,-110.0f,0.0f);
	glPushMatrix();
	glColor3f(0.62f, 0.52f, 0.32f);//rgba(158, 133, 82)
    glBegin(GL_POLYGON);
    glVertex2i(65, 460);
    glVertex2i(65, 610);
    glVertex2i(80, 610);
    glVertex2i(80, 460);
    glEnd();
	glColor3f(0.62f, 0.52f, 0.32f);//rgba(158, 133, 82)
    glBegin(GL_POLYGON);
    glVertex2i(65, 460);
    glVertex2i(60, 440);
    glVertex2i(85, 440);
    glVertex2i(80, 460);
    glEnd();
	drawFilledCircle(40,650,50,0.24f, 0.5f, 0.04f);
	drawFilledCircle(100,650,50,0.24f, 0.5f, 0.04f);
	drawFilledCircle(75,710,50,0.24f, 0.5f, 0.04f);
    glPopMatrix();

    glScalef(1.75,1.75,0);
    glTranslatef(-10.0f,-350.0f,0.0f);
	glPushMatrix();
	glColor3f(0.62f, 0.52f, 0.32f);//rgba(158, 133, 82)
    glBegin(GL_POLYGON);
    glVertex2i(65, 460);
    glVertex2i(65, 610);
    glVertex2i(80, 610);
    glVertex2i(80, 460);
    glEnd();
	glColor3f(0.62f, 0.52f, 0.32f);//rgba(158, 133, 82)
    glBegin(GL_POLYGON);
    glVertex2i(65, 460);
    glVertex2i(60, 440);
    glVertex2i(85, 440);
    glVertex2i(80, 460);
    glEnd();
	drawFilledCircle(40,650,50,0.24f, 0.5f, 0.04f);
	drawFilledCircle(100,650,50,0.24f, 0.5f, 0.04f);
	drawFilledCircle(75,710,50,0.24f, 0.5f, 0.04f);
    glPopMatrix();
    glTranslatef(10.0f,350.0f,0.0f);
    glScalef(1/1.75,1/1.75,0);
    glTranslatef(-100.0f,110.0f,0.0f);
    glScalef(1/1.25,1/1.25,0);
    glTranslatef(-200.0f,120.0f,0.0f);
    glScalef(1/1.25,1/1.25,0);
    glTranslatef(-1000.0f,0.0f,0.0f);
    textindispaly();                                  ///////// TEXT imp   ////////////////////////
    glColor3f(0.0,0.0,0.0);
    renderBitmapString(335.f, 830.0f, 0.0f, GLUT_BITMAP_HELVETICA_18, "American International University-Bangladesh");


                                                       /////////////////////          pool               ///////////////////////////

    glPushMatrix();
    glScalef(13,1.75,0);
    glTranslatef(-525.0f,-185.0f,0.0f);

    drawFilledCircle(573,375,50,0.0f,0.0f,0.02f);
    drawFilledCircle(573,395,50,0.34f,0.44f,0.5f);
    drawFilledCircle(573,405,45,0.31f,0.64f,0.97f);//rgba(78, 163, 248)
    glPopMatrix();
    drawFilledCircle(1000,435,110,0.31f,0.345f,0.4f);//rgba(80, 88, 101)

    glColor3f(0.31f,0.345f,0.4f);//rgba(158, 133, 82)
    glBegin(GL_POLYGON);
    glVertex2i(950, 680);
    glVertex2i(1030, 600);
    glVertex2i(1100, 480);
    glVertex2i(900, 440);

    glEnd();
    drawFilledCircle(1000,430,30,0.31f,0.64f,0.97f);
    drawFilledCircle(1310,840,22,0.0f,0.0f,1.0f);



    if (isRain)
        rainFall();

    glFlush(); // Render now



}






                          //////////////////////////////// ==================== COLLEGE SCENE FUNCTIONS ====================//////////////



void rect49(float x1, float y1, float x2, float y2) {
    glBegin(GL_QUADS);
    glVertex2f(x1, y1);
    glVertex2f(x2, y1);
    glVertex2f(x2, y2);
    glVertex2f(x1, y2);
    glEnd();
}

void filledCircle49(float cx, float cy, float r, int seg=100) {
    glBegin(GL_TRIANGLE_FAN);
    glVertex2f(cx, cy);
    for (int i=0;i<=seg;i++) {
        float a = (2.0f * PI * i) / seg;
        glVertex2f(cx + r*cos(a), cy + r*sin(a));
    }
    glEnd();
}

float strokeTextWidth49(void* font, const char* s) {
    float w = 0.0f;
    for (int i = 0; s[i] != '\0'; i++) {
        w += glutStrokeWidth(font, s[i]);
    }
    return w;
}

void drawStrokeTextFit49(float x1, float y1, float x2, float y2, const char* s) {
    void* font = GLUT_STROKE_ROMAN;
    float boxW = (x2 - x1);
    float boxH = (y2 - y1);
    float padX = boxW * 0.06f;
    float padY = boxH * 0.22f;
    float availW = boxW - 2.0f * padX;
    float availH = boxH - 2.0f * padY;
    float textW = strokeTextWidth49(font, s);
    float strokeH = 119.05f;
    float sx = availW / (textW > 1.0f ? textW : 1.0f);
    float sy = availH / strokeH;
    float sc = (sx < sy) ? sx : sy;

    glPushMatrix();
        glTranslatef(x1 + padX, y1 + padY, 0.0f);
        glScalef(sc, sc, 1.0f);
        for (int i = 0; s[i] != '\0'; i++) {
            glutStrokeCharacter(font, s[i]);
        }
    glPopMatrix();
}

void drawCloud49(float x, float y, float s) {
    glPushMatrix();
    glTranslatef(x, y, 0);
    glScalef(s, s, 1);
    glColor3f(1, 1, 1);
    filledCircle49(0, 0, 22);
    filledCircle49(20, 8, 28);
    filledCircle49(48, 0, 22);
    filledCircle49(25, -10, 20);
    glPopMatrix();
}

void drawFlower49(float x, float y) {
    glColor3f(0.12f, 0.55f, 0.18f);
    rect49(x-2, y-12, x+2, y+10);
    glColor3f(1.0f, 0.35f, 0.55f);
    filledCircle49(x, y+15, 6);
    glColor3f(1.0f, 0.85f, 0.15f);
    filledCircle49(x, y+15, 3);
}

void drawSkySunClouds49() {
    glColor3f(0.60f, 0.86f, 1.0f);
    rect49(0, 300, 1600, 1100);
    glColor3f(1.0f, 0.85f, 0.1f);
    filledCircle49(1400, 980, 70);
    drawCloud49(cloud1X, 980, 1.4f);
    drawCloud49(cloud2X, 910, 1.2f);
    drawCloud49(cloud3X, 1020, 1.1f);
}

void drawRoad49() {
    glColor3f(0.22f, 0.25f, 0.30f);
    rect49(0, 0, 1600, 180);
    glColor3f(1,1,1);
    for(int x=40; x<1600; x+=90){
        rect49(x, 85, x+45, 95);
    }
    glColor3f(0.85f, 0.85f, 0.85f);
    rect49(0, 180, 1600, 190);
}

void drawCollegeBoundaryAndYard49() {
    glColor3f(0.25f, 0.70f, 0.28f);
    rect49(0, 180, 1600, 300);
    glColor3f(0.70f, 0.25f, 0.18f);
    rect49(0, 270, 1600, 285);
    glColor3f(0.85f, 0.80f, 0.70f);
    rect49(380, 180, 820, 220);
    float gateX1 = 520, gateX2 = 680;
    float roadTop = 190;
    float yardBottom = 180;
    float wallBottom = 270;
    glColor3f(0.80f, 0.75f, 0.68f);
    rect49(gateX1, roadTop, gateX2, wallBottom);
    rect49(gateX1, wallBottom, gateX2, 285);
    rect49(gateX1, yardBottom, gateX2, 220);
    glColor3f(0.55f, 0.50f, 0.45f);
    rect49(gateX1-3, roadTop, gateX1, wallBottom);
    rect49(gateX2,   roadTop, gateX2+3, wallBottom);
    glColor3f(0.55f, 0.12f, 0.10f);
    rect49(gateX1-12, wallBottom-5, gateX1, 300);
    rect49(gateX2,    wallBottom-5, gateX2+12, 300);
    glColor3f(0.60f, 0.16f, 0.12f);
    rect49(gateX1-12, 300, gateX2+12, 312);

    for (int i=0; i<18; i++){
        float x = 120 + i*55;
        float y = 235 + (i%3)*8;
        if (x > gateX1-20 && x < gateX2+20) continue;
        drawFlower49(x, y);
    }
    for (int i=0; i<14; i++){
        float x = 520 + i*45;
        float y = 245 + (i%2)*7;
        if (x > gateX1-20 && x < gateX2+20) continue;
        drawFlower49(x, y);
    }

    glColor3f(0.12f, 0.50f, 0.20f);
    for(int i=0;i<10;i++){
        float sx = 80 + i*110;
        float sy = 255;
        if (sx > gateX1-50 && sx < gateX2+50) {
            if (i % 2 == 0) sx = gateX1 - 70;
            else            sx = gateX2 + 70;
        }
        filledCircle49(sx, sy, 18, 40);
        filledCircle49(sx+10, sy+5, 14, 40);
        filledCircle49(sx-10, sy+5, 14, 40);
    }
}

void drawTree49(float baseX, float baseY, float scale, float sway) {
    glPushMatrix();
    glTranslatef(baseX, baseY, 0);
    glRotatef(sway, 0,0,1);
    glScalef(scale, scale, 1);
    glColor3f(0.45f, 0.25f, 0.10f);
    rect49(-10, 0, 10, 85);
    glColor3f(0.10f, 0.55f, 0.18f);
    filledCircle49(0, 110, 40, 80);
    filledCircle49(-30, 95, 35, 80);
    filledCircle49(30, 95, 35, 80);
    filledCircle49(0, 80, 35, 80);
    glPopMatrix();
}

void drawCollegeBuilding49() {
    float oy = 35.0f;
    glColor3f(0.62f, 0.58f, 0.52f);
    rect49(230, 245 + oy, 970, 270 + oy);
    glColor3f(0.80f, 0.25f, 0.15f);
    rect49(240, 270 + oy, 520, 505 + oy);
    rect49(680, 270 + oy, 960, 505 + oy);
    glColor3f(0.78f, 0.22f, 0.14f);
    rect49(520, 270 + oy, 680, 540 + oy);
    glColor3f(0.55f, 0.18f, 0.12f);
    rect49(235, 505 + oy, 525, 520 + oy);
    rect49(675, 505 + oy, 965, 520 + oy);
    glColor3f(0.50f, 0.16f, 0.11f);
    rect49(505, 540 + oy, 695, 560 + oy);
    glColor3f(0.92f, 0.92f, 0.92f);
    rect49(560, 560 + oy, 640, 575 + oy);
    glColor3f(0.92f, 0.92f, 0.92f);
    rect49(240, 430 + oy, 960, 438 + oy);
    rect49(240, 350 + oy, 960, 358 + oy);
    glColor3f(0.70f, 0.65f, 0.60f);
    rect49(500, 270 + oy, 700, 320 + oy);
    glColor3f(0.93f, 0.93f, 0.93f);
    rect49(520, 270 + oy, 535, 330 + oy);
    rect49(560, 270 + oy, 575, 330 + oy);
    rect49(625, 270 + oy, 640, 330 + oy);
    rect49(665, 270 + oy, 680, 330 + oy);
    glColor3f(0.75f, 0.18f, 0.12f);
    glBegin(GL_POLYGON);
        glVertex2f(535, 330 + oy);
        glVertex2f(565, 360 + oy);
        glVertex2f(635, 360 + oy);
        glVertex2f(665, 330 + oy);
    glEnd();
    glColor3f(0.15f, 0.35f, 0.55f);
    rect49(575, 270 + oy, 625, 325 + oy);
    glColor3f(0.60f, 0.55f, 0.50f);
    rect49(495, 250 + oy, 705, 270 + oy);
    rect49(510, 235 + oy, 690, 250 + oy);
    rect49(525, 220 + oy, 675, 235 + oy);
    glColor3f(0.15f, 0.35f, 0.55f);
    for(int row=0; row<2; row++){
        float y = (455 - row*85) + oy;
        for(int i=0; i<4; i++){
            float x = 270 + i*60;
            rect49(x, y, x+38, y+25);
        }
    }
    for(int row=0; row<2; row++){
        float y = (455 - row*85) + oy;
        for(int i=0; i<4; i++){
            float x = 720 + i*60;
            rect49(x, y, x+38, y+25);
        }
    }
    for(int row=0; row<2; row++){
        float y = (485 - row*95) + oy;
        rect49(545, y, 585, y+28);
        rect49(615, y, 655, y+28);
    }

    float bx1 = 420, by1 = 420 + oy;
    float bx2 = 780, by2 = 460 + oy;
    glColor3f(0.05f, 0.20f, 0.10f);
    rect49(bx1+4, by1-4, bx2+4, by2-4);
    glColor3f(1.0f, 1.0f, 1.0f);
    rect49(bx1-2, by1-2, bx2+2, by2+2);
    glColor3f(0.10f, 0.55f, 0.25f);
    rect49(bx1, by1, bx2, by2);
    glColor3f(1,1,1);
    drawStrokeTextFit49(bx1, by1, bx2, by2, "Govt Azizul Haque College, Bogura");
}

void drawCarModelA49(float x, float y) {
    glPushMatrix();
    glTranslatef(x, y, 0);
    glColor3f(0.10f, 0.40f, 0.85f);
    rect49(0, 20, 220, 65);
    glColor3f(0.08f, 0.30f, 0.70f);
    glBegin(GL_POLYGON);
        glVertex2f(45, 65);
        glVertex2f(90, 95);
        glVertex2f(165, 95);
        glVertex2f(195, 65);
    glEnd();
    glColor3f(0.70f, 0.90f, 1.0f);
    rect49(95, 70, 160, 92);
    glColor3f(0,0,0);
    filledCircle49(55, 18, 18);
    filledCircle49(175, 18, 18);
    glColor3f(0.8f,0.8f,0.8f);
    filledCircle49(55, 18, 7);
    filledCircle49(175, 18, 7);
    glPopMatrix();
}

void drawCarModelB49(float x, float y) {
    glPushMatrix();
    glTranslatef(x, y, 0);
    glColor3f(0.20f, 0.65f, 0.25f);
    rect49(0, 25, 260, 90);
    glColor3f(0.75f, 0.92f, 1.0f);
    for(int i=0;i<4;i++){
        rect49(25 + i*55, 55, 65 + i*55, 82);
    }
    glColor3f(0,0,0);
    filledCircle49(60, 22, 18);
    filledCircle49(200, 22, 18);
    glColor3f(0.8f,0.8f,0.8f);
    filledCircle49(60, 22, 7);
    filledCircle49(200, 22, 7);
    glPopMatrix();
}

void drawCarModelC49(float x, float y) {
    glPushMatrix();
    glTranslatef(x, y, 0);
    glColor3f(0.90f, 0.18f, 0.18f);
    rect49(0, 20, 200, 62);
    glColor3f(0.75f, 0.10f, 0.10f);
    glBegin(GL_POLYGON);
        glVertex2f(40, 62);
        glVertex2f(70, 88);
        glVertex2f(140, 88);
        glVertex2f(170, 62);
    glEnd();
    glColor3f(1.0f, 0.9f, 0.1f);
    rect49(90, 90, 120, 100);
    glColor3f(0.85f, 0.95f, 1.0f);
    rect49(80, 68, 140, 84);
    glColor3f(0,0,0);
    filledCircle49(50, 18, 16);
    filledCircle49(155, 18, 16);
    glColor3f(0.8f,0.8f,0.8f);
    filledCircle49(50, 18, 6);
    filledCircle49(155, 18, 6);
    glPopMatrix();
}

void drawStudent49(float x, float y, float phase, bool isFemale=false) {
    float leg = sinf(phase) * 10.0f;
    glPushMatrix();
    glTranslatef(x, y, 0);
    glColor3f(1.0f, 0.85f, 0.70f);
    filledCircle49(0, 42, 10);
    glColor3f(0.10f, 0.25f, 0.55f);
    rect49(-8, 15, 8, 35);
    glColor3f(1,1,1);
    rect49(-8, 25, 8, 35);
    glColor3f(0.15f, 0.15f, 0.15f);
    rect49(9, 24, 18, 38);
    glColor3f(1.0f, 0.85f, 0.70f);
    rect49(-14, 25, -8, 32);
    rect49(8, 25, 14, 32);
    glColor3f(0.05f, 0.05f, 0.05f);
    glPushMatrix();
        glTranslatef(-4, 15, 0);
        glRotatef(leg, 0,0,1);
        rect49(-2, -18, 2, 0);
    glPopMatrix();
    glPushMatrix();
        glTranslatef(4, 15, 0);
        glRotatef(-leg, 0,0,1);
        rect49(-2, -18, 2, 0);
    glPopMatrix();
    if(isFemale){
        glColor3f(0.15f, 0.45f, 0.85f);
        glBegin(GL_TRIANGLES);
            glVertex2f(-10, 15);
            glVertex2f(10, 15);
            glVertex2f(0, 2);
        glEnd();
    }
    glPopMatrix();
}

void displayCollege49() {
    glClearColor(1,1,1,1);
    glClear(GL_COLOR_BUFFER_BIT);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
    drawSkySunClouds49();
    drawCollegeBoundaryAndYard49();
    drawCollegeBuilding49();
    float swayA = sinf(swayT) * 2.0f;
    float swayB = sinf(swayT + 1.2f) * 2.5f;
    float swayC = sinf(swayT + 2.1f) * 1.8f;
    drawTree49(120, 190, 1.25f, swayA);
    drawTree49(1030, 190, 1.35f, swayB);
    drawTree49(930, 200, 1.10f, swayC);
    drawRoad49();
    drawCarModelA49(carRL1X, 60);
    drawCarModelB49(carRL2X, 95);
    drawCarModelC49(carLRX, 25);
    drawStudent49(stuX, stuY, walkPhase, false);
    drawStudent49(stuX + 45, stuY, walkPhase + 1.2f, true);
    glFlush();
}



                                        ///////////////////////////////////// ==================== HIGHSCHOOL SCENE FUNCTIONS ====================   ////////////////////////


void renderBitmapStringHS(float x, float y, void *font, char *string) {
    char *c;
    glRasterPos2f(x, y);
    for (c = string; *c != '\0'; c++) {
        glutBitmapCharacter(font, *c);
    }
}

void drawCircleHS(float cx, float cy, float r, int num_segments) {
    glBegin(GL_TRIANGLE_FAN);
    glVertex2f(cx, cy);
    for(int i = 0; i <= num_segments; i++) {
        float theta = 2.0f * PI * float(i) / float(num_segments);
        float x = r * cosf(theta);
        float y = r * sinf(theta);
        glVertex2f(x + cx, y + cy);
    }
    glEnd();
}

void drawTreeHS(int x, int y){
    // Trunk
    glColor3f(0.4, 0.2, 0.0);
    glBegin(GL_POLYGON);
    glVertex2i(x-20, y);
    glVertex2i(x+20, y);
    glVertex2i(x+20, y+120);
    glVertex2i(x-20, y+120);
    glEnd();
    // Leaf
    glColor3f(0.1, 0.6, 0.1);
    drawCircleHS(x, y+180, 60, 30);
    drawCircleHS(x-40, y+150, 50, 30);
    drawCircleHS(x+40, y+150, 50, 30);
}

void drawWavingFlag() {
    glColor3f(0.0, 0.5, 0.0);
    glBegin(GL_QUADS);
    for(int i = 0; i < 10; i++){
        float x1 = 380 + i * 7;
        float x2 = 380 + (i+1) * 7;
        float waveY = sin((i * 0.6) + flagWave) * 10;
        glVertex2f(x1, 790 + waveY);
        glVertex2f(x2, 790 + waveY);
        glVertex2f(x2, 740 + waveY);
        glVertex2f(x1, 740 + waveY);
    }
    glEnd();
    // Red circle
    glColor3f(1.0, 0.0, 0.0);
    drawCircleHS(410 + sin(flagWave)*5, 765, 18, 30);
}

void displayHighSchool() {
    glClear(GL_COLOR_BUFFER_BIT);
    // Sky
    glColor3f(0.5, 0.7, 1.0);
    glBegin(GL_POLYGON);
    glVertex2i(0, 1100);
    glVertex2i(1600, 1100);
    glVertex2i(1600, 400);
    glVertex2i(0, 400);
    glEnd();
    // Clouds
    glColor3f(1.0, 1.0, 1.0);
    drawCircleHS(300 + cloudOffset, 1000, 40, 20);
    drawCircleHS(350 + cloudOffset, 1020, 50, 20);
    drawCircleHS(400 + cloudOffset, 1000, 40, 20);
    drawCircleHS(800 + cloudOffset, 950, 35, 20);
    drawCircleHS(850 + cloudOffset, 970, 45, 20);
    drawCircleHS(900 + cloudOffset, 950, 35, 20);
    drawCircleHS(1200 + cloudOffset, 980, 30, 20);
    drawCircleHS(1250 + cloudOffset, 1000, 40, 20);
    drawCircleHS(1300 + cloudOffset, 980, 30, 20);
    // Ground
    glColor3f(0.3, 0.7, 0.3);
    glBegin(GL_POLYGON);
    glVertex2i(0, 600);
    glVertex2i(1600, 600);
    glVertex2i(1600, 0);
    glVertex2i(0, 0);
    glEnd();
    // Main School Building
    glColor3f(0.70, 0.13, 0.13);
    glBegin(GL_POLYGON);
    glVertex2i(0, 500);
    glVertex2i(823, 565);
    glVertex2i(823, 849);
    glVertex2i(775, 900);
    glVertex2i(664, 890);
    glVertex2i(0,1200);
    glVertex2i(0,500);
    glEnd();
    //upper roof
    glColor3f(0.70, 0.13, 0.13);
    glBegin(GL_POLYGON);
    glVertex2i(823, 912);
    glVertex2i(775, 954);
    glVertex2i(660, 948);
    glVertex2i(660, 885);
    glVertex2i(775, 883);
    glVertex2i(823, 849);
    glEnd();
    glColor3f(0.78, 0.78, 0.78);
    glLineWidth(3);
    glBegin(GL_LINES);
    glVertex2i(660, 948);
    glVertex2i(775, 954);
    glEnd();
    glColor3f(0.78, 0.78, 0.78);
    glLineWidth(3);
    glBegin(GL_LINES);
    glVertex2i(770, 958);
    glVertex2i(770, 561);
    glEnd();
    glColor3f(0.78, 0.78, 0.78);
    glLineWidth(3);
    glBegin(GL_LINES);
    glVertex2i(665, 892);
    glVertex2i(770, 890);
    glEnd();
    glColor3f(0.78, 0.78, 0.78);
    glLineWidth(3);
    glBegin(GL_LINES);
    glVertex2i(650, 790);
    glVertex2i(770, 790);
    glEnd();
    glColor3f(0.78, 0.78, 0.78);
    glLineWidth(3);
    glBegin(GL_LINES);
    glVertex2i(650, 677);
    glVertex2i(770, 677);
    glEnd();
    glColor3f(1.0, 1.0, 1.0);
    renderBitmapStringHS(690, 917, GLUT_BITMAP_HELVETICA_12, (char*)"AIHS");
    // School Roof
    glColor3f(0.78, 0.78, 0.78);
    glBegin(GL_POLYGON);
    glVertex2i(665, 895);
    glVertex2i(665, 885);
    glVertex2i(0, 1180);
    glVertex2i(0, 1200);
    glEnd();
    // 3rd floor
    glColor3f(0.78, 0.78, 0.78);
    glBegin(GL_POLYGON);
    glVertex2i(650, 780);
    glVertex2i(650, 790);
    glVertex2i(0, 980);
    glVertex2i(0, 1000);
    glEnd();
    // 2nd floor
    glColor3f(0.78, 0.78, 0.78);
    glBegin(GL_POLYGON);
    glVertex2i(650, 677);
    glVertex2i(650, 667);
    glVertex2i(0, 745);
    glVertex2i(0, 760);
    glEnd();
    // ground floor
    glColor3f(0.78, 0.78, 0.78);
    glBegin(GL_POLYGON);
    glVertex2i(650, 568);
    glVertex2i(650, 557);
    glVertex2i(0,500 );
    glVertex2i(0, 521);
    glEnd();
    // p1
    glColor3f(1.0, 0.0, 0.0);
    glBegin(GL_POLYGON);
    glVertex2i(80, 524);
    glVertex2i(120, 527);
    glVertex2i(120,1200 );
    glVertex2i(80, 1200);
    glEnd();
    // p2
    glColor3f(1.0, 0.0, 0.0);
    glBegin(GL_POLYGON);
    glVertex2i(300, 540);
    glVertex2i(320, 542);
    glVertex2i(320,1040 );
    glVertex2i(300, 1050);
    glEnd();
    // p3
    glColor3f(1.0, 0.0, 0.0);
    glBegin(GL_POLYGON);
    glVertex2i(491, 554);
    glVertex2i(505, 554);
    glVertex2i(505,957 );
    glVertex2i(491, 965);
    glEnd();
    // p4
    glColor3f(1.0, 0.0, 0.0);
    glBegin(GL_POLYGON);
    glVertex2i(645, 557);
    glVertex2i(649, 557);
    glVertex2i(649,886 );
    glVertex2i(645, 885);
    glEnd();
    // balcony Row 1.1
    glColor3f(0.85, 0.9, 1.0);
    glBegin(GL_POLYGON);
    glVertex2i(250, 970);
    glVertex2i(250, 1025);
    glVertex2i(210, 1070);
    glVertex2i(150, 1060);
    glVertex2i(150, 1005);
    glEnd();
    // balcony Row 1.2
    glBegin(GL_POLYGON);
    glVertex2i(464, 880);
    glVertex2i(464,930);
    glVertex2i(430,970);
    glVertex2i(392,960);
    glVertex2i(392,905);
    glEnd();
    // balcony Row 1.3
    glBegin(GL_POLYGON);
    glVertex2i(595, 827);
    glVertex2i(595, 873);
    glVertex2i(580, 900);
    glVertex2i(556, 892);
    glVertex2i(556, 835);
    glEnd();
    // balcony Row 2.1
    glBegin(GL_POLYGON);
    glVertex2i(250, 770);
    glVertex2i(250, 840);
    glVertex2i(210, 870);
    glVertex2i(150, 860);
    glVertex2i(150, 790);
    glEnd();
    // balcony Row 2.2
    glBegin(GL_POLYGON);
    glVertex2i(463, 735);
    glVertex2i(463, 786);
    glVertex2i(430, 823);
    glVertex2i(392, 810);
    glVertex2i(392, 739);
    glEnd();
    // Windows Row 2.3
    glBegin(GL_POLYGON);
    glVertex2i(593, 705);
    glVertex2i(593, 750);
    glVertex2i(580, 772);
    glVertex2i(556, 764);
    glVertex2i(557, 705);
    glEnd();
    // balcony Row 3.1
    glBegin(GL_POLYGON);
    glVertex2i(250, 568);
    glVertex2i(250, 635);
    glVertex2i(210, 670);
    glVertex2i(150, 640);
    glVertex2i(150, 568);
    glEnd();
    // balcony Row 3.2
    glBegin(GL_POLYGON);
    glVertex2i(461, 571);
    glVertex2i(461, 633);
    glVertex2i(431, 665);
    glVertex2i(390, 646);
    glVertex2i(390, 571);
    glEnd();
    // balcony Row 3.3
    glBegin(GL_POLYGON);
    glVertex2i(593, 579);
    glVertex2i(594, 630);
    glVertex2i(579, 649);
    glVertex2i(557, 636);
    glVertex2i(557, 579);
    glEnd();
    // Windows Row 3
    glBegin(GL_POLYGON);
    glVertex2i(720, 820);
    glVertex2i(720, 860);
    glVertex2i(680, 860);
    glVertex2i(680, 820);
    glEnd();
    // Windows Row 2
    glBegin(GL_POLYGON);
    glVertex2i(720, 700);
    glVertex2i(720, 740);
    glVertex2i(680, 740);
    glVertex2i(680, 700);
    glEnd();
    // School Door
    glColor3f(0.3, 0.15, 0.0);
    glBegin(GL_POLYGON);
    glVertex2i(743, 567);
    glVertex2i(743, 627);
    glVertex2i(700, 640);
    glVertex2i(654, 627);
    glVertex2i(654, 567);
    glEnd();
    // Pathway
    glColor3f(0.55, 0.27, 0.07);
    glBegin(GL_POLYGON);
    glVertex2i(0, 140);
    glVertex2i(659, 559);
    glVertex2i(743, 559);
    glVertex2i(771, 321);
    glVertex2i(500, 0);
    glVertex2i(0, 0);
    glEnd();
    // wall
    glColor3f(0.59, 0.59, 0.59);
    glBegin(GL_POLYGON);
    glVertex2i(823, 668);
    glVertex2i(1149, 673);
    glVertex2i(1600, 870);
    glVertex2i(1600, 151);
    glVertex2i(1149, 525);
    glVertex2i(823, 565);
    glVertex2i(823, 668);
    glEnd();
    // School Signboard
    glColor3f(0.0, 0.2, 0.6);
    glBegin(GL_POLYGON);
    glVertex2i(800, 650);
    glVertex2i(800, 750);
    glVertex2i(1050, 750);
    glVertex2i(1050, 650);
    glEnd();
    glColor3f(0.75, 0.75, 0.75);
    glLineWidth(5);
    glBegin(GL_LINES);
    glVertex2i(880, 650);
    glVertex2i(880, 550);
    glVertex2i(950, 650);
    glVertex2i(950, 550);
    glEnd();
    glColor3f(1.0, 1.0, 1.0);
    renderBitmapStringHS(812, 713, GLUT_BITMAP_HELVETICA_18, (char*)"ASIAN INTERNATIONAL");
    renderBitmapStringHS(837, 686, GLUT_BITMAP_HELVETICA_18, (char*)"HIGH SCHOOL");
    //Tree
    drawTreeHS(1077, 453);
    drawTreeHS(1177, 382);
    drawTreeHS(1301, 283);
    drawTreeHS(1421, 173);
    drawTreeHS(1523, 68);
    //Flagpole
    glColor3f(0.75, 0.75, 0.75);
    glBegin(GL_POLYGON);
    glVertex2i(360, 470);
    glVertex2i(370, 460);
    glVertex2i(390, 480);
    glVertex2i(400, 470);
    glEnd();
    glColor3f(0.75, 0.75, 0.75);
    glLineWidth(3);
    glBegin(GL_LINES);
    glVertex2i(380, 470);
    glVertex2i(380, 800);
    glEnd();
    //FLAG
    drawWavingFlag();
    glFlush();
}




                                         /////////////////// ==================== PRIMARY SCHOOL SCENE FUNCTIONS ==================== //////////


void circle77(float x, float y, float r) {
    glBegin(GL_TRIANGLE_FAN);
    glVertex2f(x, y);
    for(int i=0; i<=60; i++){
        float a = i * 2.0f * PI / 60.0f;
        glVertex2f(x + r*cos(a), y + r*sin(a));
    }
    glEnd();
}

float textWidthStroke77(void* font, const char* s) {
    float w = 0.0f;
    for(int i=0; s[i] != '\0'; i++)
        w += (float)glutStrokeWidth(font, s[i]);
    return w;
}

void drawCenteredFittedStrokeText77(float cx, float cy, float maxW, float maxH, const char* s) {
    void* font = GLUT_STROKE_ROMAN;
    float w = textWidthStroke77(font, s);
    float h = 119.05f;
    float sx = maxW / w;
    float sy = maxH / h;
    float sc = (sx < sy) ? sx : sy;
    sc *= 0.90f;

    glPushMatrix();
    glTranslatef(cx, cy, 0.0f);
    glScalef(sc, sc, 1.0f);
    glTranslatef(-w*0.5f, -h*0.35f, 0.0f);

    for(int i=0; s[i] != '\0'; i++)
        glutStrokeCharacter(font, s[i]);

    glPopMatrix();
}

void sky77() {
    glColor3f(0.6f, 0.85f, 1.0f);
    glBegin(GL_QUADS);
        glVertex2f(-1, 0.25f); glVertex2f( 1, 0.25f);
        glVertex2f( 1, 1);     glVertex2f(-1, 1);
    glEnd();
}

void sun77() {
    glColor3f(1, 0.85f, 0.0f);
    circle77(0.78f, 0.82f, 0.12f);
}

void cloud77(float x, float y) {
    glColor3f(1, 1, 1);
    circle77(x, y, 0.08f);
    circle77(x+0.08f, y+0.03f, 0.07f);
    circle77(x+0.16f, y, 0.08f);
}

void ground77() {
    glColor3f(0.2f, 0.75f, 0.2f);
    glBegin(GL_QUADS);
        glVertex2f(-1, 0.25f);
        glVertex2f( 1, 0.25f);
        glVertex2f( 1,-0.05f);
        glVertex2f(-1,-0.05f);
    glEnd();
}

void road77() {
    glColor3f(0.35f,0.35f,0.35f);
    glBegin(GL_QUADS);
        glVertex2f(-1,-0.05f);
        glVertex2f( 1,-0.05f);
        glVertex2f( 1,-0.55f);
        glVertex2f(-1,-0.55f);
    glEnd();

    glColor3f(1,1,1);
    for(float x=-0.9f; x<=0.9f; x+=0.35f){
        glBegin(GL_QUADS);
            glVertex2f(x,      -0.30f);
            glVertex2f(x+0.18f,-0.30f);
            glVertex2f(x+0.18f,-0.27f);
            glVertex2f(x,      -0.27f);
        glEnd();
    }

    for(int i=0;i<6;i++){
        float y = -0.10f - i*0.06f;
        glBegin(GL_QUADS);
            glVertex2f(-0.06f, y);
            glVertex2f( 0.06f, y);
            glVertex2f( 0.06f, y+0.035f);
            glVertex2f(-0.06f, y+0.035f);
        glEnd();
    }
}

void grassBottom77() {
    glColor3f(0.2f, 0.75f, 0.2f);
    glBegin(GL_QUADS);
        glVertex2f(-1.0f, -0.55f);
        glVertex2f( 1.0f, -0.55f);
        glVertex2f( 1.0f, -1.0f);
        glVertex2f(-1.0f, -1.0f);
    glEnd();
}

void flower77(float x,float y) {
    glColor3f(0,0.7f,0);
    glBegin(GL_LINES);
        glVertex2f(x,y);
        glVertex2f(x,y+0.07f);
    glEnd();

    glColor3f(1,0,0);
    circle77(x-0.02f,y+0.085f,0.018f);
    circle77(x+0.02f,y+0.085f,0.018f);
    circle77(x,y+0.06f,0.018f);

    glColor3f(1,1,0);
    circle77(x,y+0.085f,0.012f);
}

void tree77(float x) {
    glColor3f(0.45f,0.25f,0.1f);
    glBegin(GL_QUADS);
        glVertex2f(x,0.25f);
        glVertex2f(x+0.05f,0.25f);
        glVertex2f(x+0.05f,0.48f);
        glVertex2f(x,0.48f);
    glEnd();

    glColor3f(0.0f,0.55f,0.0f);
    circle77(x+0.025f,0.60f,0.13f);
    circle77(x-0.05f, 0.55f,0.10f);
    circle77(x+0.10f, 0.55f,0.10f);
}

void building77() {
    glColor3f(0.96f,0.88f,0.65f);
    glBegin(GL_QUADS);
        glVertex2f(-0.70f,0.25f);
        glVertex2f( 0.70f,0.25f);
        glVertex2f( 0.70f,0.68f);
        glVertex2f(-0.70f,0.68f);
    glEnd();

    glColor3f(0.55f,0.35f,0.15f);
    glBegin(GL_QUADS);
        glVertex2f(-0.75f,0.68f);
        glVertex2f( 0.75f,0.68f);
        glVertex2f( 0.45f,0.87f);
        glVertex2f(-0.45f,0.87f);
    glEnd();
}

void windows277() {
    float xs[4] = {-0.55f,-0.25f, 0.25f, 0.55f};
    for(int i=0;i<4;i++){
        float x = xs[i];

        glColor3f(0.92f,0.92f,0.92f);
        glBegin(GL_QUADS);
            glVertex2f(x-0.10f,0.42f);
            glVertex2f(x+0.10f,0.42f);
            glVertex2f(x+0.10f,0.56f);
            glVertex2f(x-0.10f,0.56f);
        glEnd();

        glColor3f(0.65f,0.85f,1.0f);
        glBegin(GL_QUADS);
            glVertex2f(x-0.085f,0.435f);
            glVertex2f(x+0.085f,0.435f);
            glVertex2f(x+0.085f,0.545f);
            glVertex2f(x-0.085f,0.545f);
        glEnd();

        glColor3f(0.45f,0.6f,0.8f);
        glBegin(GL_LINES);
            glVertex2f(x,0.435f); glVertex2f(x,0.545f);
            glVertex2f(x-0.085f,0.49f); glVertex2f(x+0.085f,0.49f);
        glEnd();
    }
}

void door77() {
    glColor3f(0.05f,0.5f,0.45f);
    glBegin(GL_QUADS);
        glVertex2f(-0.10f,0.25f);
        glVertex2f( 0.10f,0.25f);
        glVertex2f( 0.10f,0.45f);
        glVertex2f(-0.10f,0.45f);
    glEnd();

    glColor3f(0,0,0);
    glBegin(GL_LINES);
        glVertex2f(0.0f,0.25f);
        glVertex2f(0.0f,0.45f);
    glEnd();
}

void signboard77() {
    float boardY = 0.58f;
    float boardH = 0.07f;
    float boardW = 0.70f;

    float x1 = -boardW/2.0f;
    float x2 =  boardW/2.0f;
    float y1 =  boardY;
    float y2 =  boardY + boardH;

    glColor3f(0.05f, 0.45f, 0.22f);
    glBegin(GL_QUADS);
        glVertex2f(x1,y1);
        glVertex2f(x2,y1);
        glVertex2f(x2,y2);
        glVertex2f(x1,y2);
    glEnd();

    glLineWidth(3.0f);
    glColor3f(0,0,0);
    glBegin(GL_LINE_LOOP);
        glVertex2f(x1,y1);
        glVertex2f(x2,y1);
        glVertex2f(x2,y2);
        glVertex2f(x1,y2);
    glEnd();
    glLineWidth(1.0f);

    glColor3f(1,1,1);
    drawCenteredFittedStrokeText77(0.0f, (y1+y2)*0.5f, boardW*0.9f, boardH*0.75f,
       "Hat Gangopara Government Primary School");
}

void walkway77() {
    glColor3f(0.12f, 0.65f, 0.12f);
    glBegin(GL_QUADS);
        glVertex2f(-0.08f, 0.25f);
        glVertex2f( 0.08f, 0.25f);
        glVertex2f( 0.06f,-0.05f);
        glVertex2f(-0.06f,-0.05f);
    glEnd();
}

void flowerBedStrip77(float x1, float x2, float y1, float y2) {
    glColor3f(0.20f, 0.35f, 0.10f);
    glBegin(GL_QUADS);
        glVertex2f(x1,y1);
        glVertex2f(x2,y1);
        glVertex2f(x2,y2);
        glVertex2f(x1,y2);
    glEnd();

    glColor3f(0.55f, 0.0f, 0.75f);
    for(float x = x1+0.05f; x <= x2-0.05f; x += 0.08f){
        circle77(x, (y1+y2)*0.5f, 0.015f);
        circle77(x+0.02f, (y1+y2)*0.5f + 0.01f, 0.012f);
        circle77(x-0.02f, (y1+y2)*0.5f - 0.01f, 0.012f);
    }
}

void woodenFenceWithGate77() {
    float yBase = 0.02f;
    float yTop  = 0.18f;

    float gateW  = 0.22f;
    float gateX1 = -gateW/2.0f;
    float gateX2 =  gateW/2.0f;

    flowerBedStrip77(-0.95f, gateX1-0.02f, yBase+0.01f, yBase+0.08f);
    flowerBedStrip77(gateX2+0.02f, 0.95f, yBase+0.01f, yBase+0.08f);

    glColor3f(0.55f, 0.35f, 0.18f);
    glBegin(GL_QUADS);
        glVertex2f(-1.0f, yBase+0.06f);
        glVertex2f(gateX1, yBase+0.06f);
        glVertex2f(gateX1, yBase+0.08f);
        glVertex2f(-1.0f, yBase+0.08f);

        glVertex2f(-1.0f, yBase+0.12f);
        glVertex2f(gateX1, yBase+0.12f);
        glVertex2f(gateX1, yBase+0.14f);
        glVertex2f(-1.0f, yBase+0.14f);

        glVertex2f(gateX2, yBase+0.06f);
        glVertex2f(1.0f,  yBase+0.06f);
        glVertex2f(1.0f,  yBase+0.08f);
        glVertex2f(gateX2, yBase+0.08f);

        glVertex2f(gateX2, yBase+0.12f);
        glVertex2f(1.0f,  yBase+0.12f);
        glVertex2f(1.0f,  yBase+0.14f);
        glVertex2f(gateX2, yBase+0.14f);
    glEnd();

    glColor3f(0.60f, 0.40f, 0.20f);
    for(float x=-1.0f; x<=1.0f; x+=0.09f)
    {
        if(x > gateX1 && x < gateX2) continue;

        float w = 0.03f;
        glBegin(GL_QUADS);
            glVertex2f(x-w, yBase);
            glVertex2f(x+w, yBase);
            glVertex2f(x+w, yTop);
            glVertex2f(x-w, yTop);
        glEnd();
    }

    glColor3f(0.45f, 0.30f, 0.15f);
    float pw = 0.035f;
    glBegin(GL_QUADS);
        glVertex2f(gateX1-pw, yBase);
        glVertex2f(gateX1+pw, yBase);
        glVertex2f(gateX1+pw, yTop+0.02f);
        glVertex2f(gateX1-pw, yTop+0.02f);

        glVertex2f(gateX2-pw, yBase);
        glVertex2f(gateX2+pw, yBase);
        glVertex2f(gateX2+pw, yTop+0.02f);
        glVertex2f(gateX2-pw, yTop+0.02f);
    glEnd();
}

void kid77(float x, float y) {
    glPushMatrix();
    glTranslatef(x,y,0);

    float h = 0.07f;
    float arm  = sin(studentWave) * (h * 0.18f);
    float leg  = sin(studentWave) * (h * 0.10f);
    float head = sin(studentWave*0.8f) * (h * 0.05f);

    glColor3ub(60,40,20);
    glBegin(GL_QUADS);
        glVertex2f(-h*0.5f, h*1.1f+head);
        glVertex2f( h*0.5f, h*1.1f+head);
        glVertex2f( h*0.5f, h*0.8f+head);
        glVertex2f(-h*0.5f, h*0.8f+head);
    glEnd();

    glColor3ub(255,224,189);
    circle77(0, h*0.7f+head, h*0.4f);

    glColor3f(0,0,0);
    circle77(-h*0.18f, h*0.75f+head, h*0.06f);
    circle77( h*0.18f, h*0.75f+head, h*0.06f);

    glBegin(GL_LINES);
        glVertex2f(-h*0.15f, h*0.60f+head);
        glVertex2f( h*0.15f, h*0.60f+head);
    glEnd();

    glColor3ub(255,255,255);
    glBegin(GL_QUADS);
        glVertex2f(-h*0.5f, h*0.35f);
        glVertex2f( h*0.5f, h*0.35f);
        glVertex2f( h*0.5f,-h*0.25f);
        glVertex2f(-h*0.5f,-h*0.25f);
    glEnd();

    glColor3ub(40,80,200);
    glBegin(GL_QUADS);
        glVertex2f(-h*0.58f, h*0.30f);
        glVertex2f(-h*0.78f, h*0.30f);
        glVertex2f(-h*0.78f,-h*0.20f);
        glVertex2f(-h*0.58f,-h*0.20f);
    glEnd();

    glColor3f(0,0,0);
    glLineWidth(2.0f);
    glBegin(GL_LINES);
        glVertex2f(h*0.5f, h*0.15f);
        glVertex2f(h*0.85f, h*0.15f + arm);

        glVertex2f(-h*0.5f, h*0.15f);
        glVertex2f(-h*0.85f, h*0.15f - arm);
    glEnd();
    glLineWidth(1.0f);

    float hipY  = -h*0.25f;
    float footY = -h*0.75f;
    float legW  = h*0.14f;

    glColor3f(0,0,0);

    glBegin(GL_QUADS);
        glVertex2f(-h*0.22f - legW, hipY);
        glVertex2f(-h*0.22f + legW, hipY);
        glVertex2f(-h*0.22f + legW, footY + leg);
        glVertex2f(-h*0.22f - legW, footY + leg);
    glEnd();

    glBegin(GL_QUADS);
        glVertex2f(h*0.22f - legW, hipY);
        glVertex2f(h*0.22f + legW, hipY);
        glVertex2f(h*0.22f + legW, footY - leg);
        glVertex2f(h*0.22f - legW, footY - leg);
    glEnd();

    float shoeH = h*0.10f;
    float shoeW = h*0.28f;

    glBegin(GL_QUADS);
        glVertex2f(-h*0.22f - shoeW, (footY + leg) - shoeH);
        glVertex2f(-h*0.22f + shoeW, (footY + leg) - shoeH);
        glVertex2f(-h*0.22f + shoeW, (footY + leg));
        glVertex2f(-h*0.22f - shoeW, (footY + leg));
    glEnd();

    glBegin(GL_QUADS);
        glVertex2f(h*0.22f - shoeW, (footY - leg) - shoeH);
        glVertex2f(h*0.22f + shoeW, (footY - leg) - shoeH);
        glVertex2f(h*0.22f + shoeW, (footY - leg));
        glVertex2f(h*0.22f - shoeW, (footY - leg));
    glEnd();

    glPopMatrix();
}

void car277(float x,float y,int type) {
    glPushMatrix();
    glTranslatef(x,y,0);

    if(type==1) glColor3ub(255,0,0);
    else        glColor3ub(0,100,255);

    glBegin(GL_QUADS);
        glVertex2f(-0.2f,0.0f);
        glVertex2f( 0.2f,0.0f);
        glVertex2f( 0.2f,0.07f);
        glVertex2f(-0.2f,0.07f);
    glEnd();

    if(type==1) glColor3ub(255,80,80);
    else        glColor3ub(80,160,255);

    glBegin(GL_QUADS);
        glVertex2f(-0.15f,0.07f);
        glVertex2f( 0.15f,0.07f);
        glVertex2f( 0.10f,0.13f);
        glVertex2f(-0.10f,0.13f);
    glEnd();

    glColor3ub(0,0,0);
    circle77(-0.12f,-0.01f,0.05f);
    circle77( 0.12f,-0.01f,0.05f);

    glPopMatrix();
}

void initPrimarySchool() {
    glClearColor(1,1,1,1);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(-1.0, 1.0, -1.0, 1.0);
    glMatrixMode(GL_MODELVIEW);
}

void displayPrimarySchool() {
    glClear(GL_COLOR_BUFFER_BIT);
    glLoadIdentity();

    sky77();
    sun77();
    cloud77(cloud1, 0.82f);
    cloud77(cloud2, 0.90f);
    cloud77(cloud3, 0.82f);

    ground77();
    woodenFenceWithGate77();

    tree77(-0.92f);
    tree77( 0.86f);

    building77();
    windows277();
    door77();
    signboard77();

    walkway77();

    kid77(-0.82f, 0.30f);
    kid77(-0.70f, 0.30f);
    kid77(-0.18f, 0.30f);
    kid77( 0.00f, 0.30f);
    kid77( 0.15f, 0.30f);
    kid77( 0.66f, 0.30f);
    kid77( 0.78f, 0.30f);

    road77();
    grassBottom77();

    car277(carLeft,  -0.48f, 1);
    car277(carRight, -0.20f, 2);

    glutSwapBuffers();
}



void display() {
    glClear(GL_COLOR_BUFFER_BIT);

    switch(currentScene) {
        case 0: // Cover
            glMatrixMode(GL_PROJECTION);
            glLoadIdentity();
            gluOrtho2D(0.0, 1600.0, 0.0, 1100.0);
            glMatrixMode(GL_MODELVIEW);
            glLoadIdentity();
            cover();
            break;

        case 1: // Instruction
            glMatrixMode(GL_PROJECTION);
            glLoadIdentity();
            gluOrtho2D(0.0, 1600.0, 0.0, 1100.0);
            glMatrixMode(GL_MODELVIEW);
            glLoadIdentity();
            instruction();
            break;

        case 4: // University
            glMatrixMode(GL_PROJECTION);
            glLoadIdentity();
            gluOrtho2D(0.0, 1600.0, 0.0, 1100.0);
            glMatrixMode(GL_MODELVIEW);
            glLoadIdentity();
            versity();
            if (isRain){
                rainFall();
            }
            break;

        case 3: // College
            glMatrixMode(GL_PROJECTION);
            glLoadIdentity();
            gluOrtho2D(0.0, 1600.0, 0.0, 1100.0);
            glMatrixMode(GL_MODELVIEW);
            glLoadIdentity();
            displayCollege49();
            break;

        case 2: // High School
            glMatrixMode(GL_PROJECTION);
            glLoadIdentity();
            gluOrtho2D(0.0, 1600.0, 0.0, 1100.0);
            glMatrixMode(GL_MODELVIEW);
            glLoadIdentity();
            displayHighSchool();
            break;

        case 5: // Primary School
            glMatrixMode(GL_PROJECTION);
            glLoadIdentity();
            gluOrtho2D(-1.0, 1.0, -1.0, 1.0);
            glMatrixMode(GL_MODELVIEW);
            glLoadIdentity();
            displayPrimarySchool();
            break;

        case 6: // Company/Office Scene
            glMatrixMode(GL_PROJECTION);
            glLoadIdentity();
            gluOrtho2D(0.0, 1600.0, 0.0, 1100.0);
            glMatrixMode(GL_MODELVIEW);
            glLoadIdentity();
            displayCompany();
            break;
    }

    glutSwapBuffers();
}


void handleKeypress(unsigned char key, int x, int y) {

    switch (key) {
        case 'I':
        case 'i':
            currentScene = 1; // Instruction
            init();
            break;

        case '1': // Primary School
            currentScene = 5;
            break;

        case '2': // High School
            currentScene = 2;
            init();
            break;

        case '3': // College
            currentScene = 3;
            init();
            break;

        case '4': // University
            currentScene = 4;
            init();
            break;

        case '5': // Company/Office
            currentScene = 6;
            init();
            break;

        case 27: // ESC
            exit(0);
            break;
    }

// University scene controls
    if (currentScene == 4) {
        switch (key) {
            case 'd':
            case 'D':
                isDay = true;
                isNight = false;
                isRain = false;
                stopRainSound();
                break;

            case 'n':
            case 'N':
                isNight = true;
                isDay = false;
                isRain = false;
                stopRainSound();
                break;

            case 'r':
            case 'R':
                isDay = false;
                isNight = false;
                isRain = !isRain;
                if (isRain) {
                    playRainSound();
                } else {
                    stopRainSound();
                }
                break;

            case 'm':
            case 'M':
                speed = 1.0f;
                break;

            case 's':
            case 'S':
                speed = 0;
                break;
        }
    }

// Company scene controls
    if (currentScene == 6) {
        switch(key){
            case 'd':
            case 'D':
                timeOfDay = 0;
                weather = 0;
                break;
            case 'n':
            case 'N':
                timeOfDay = 1;
                weather = 0;
                break;
            case 'r':
            case 'R':
                weather = 1;
                break;
            case 's':
            case 'S':
                weather = 2;
                break;
        }
    }

// College scene controls
    if (currentScene == 3) {
        switch (key) {
            case '+':
            case '=':
                gSpeed += 0.5f;
                break;

            case '-':
            case '_':
                gSpeed -= 0.5f;
                if (gSpeed < 0.0f) gSpeed = 0.0f;
                break;

            case 'w':
            case 'W':
                gSpeed += 0.5f;
                break;

            case 's':
            case 'S':
                gSpeed -= 0.5f;
                if (gSpeed < 0.0f) gSpeed = 0.0f;
                break;
        }
    }

// Primary School scene controls
    if (currentScene == 5) {
        switch (key) {
            case '+':
            case '=':
                carSpeed += 0.01f;
                break;

            case '-':
            case '_':
                if (carSpeed > 0.005f)
                    carSpeed -= 0.01f;
                break;
        }
    }
    if (gSpeed < 0.0f) gSpeed = 0.0f;
    if (gSpeed > 15.0f) gSpeed = 15.0f;

    glutPostRedisplay();
}


void SpecialInput49(int key, int, int) {
    if (currentScene == 3) { // Only for college scene
        switch(key) {
            case GLUT_KEY_UP:
                gSpeed += 0.5f;
                break;
            case GLUT_KEY_DOWN:
                gSpeed -= 0.5f;
                break;
            case GLUT_KEY_LEFT:
                moveDir = 0;
                break;
            case GLUT_KEY_RIGHT:
                moveDir = 1;
                break;
        }
        // Speed range
        if (gSpeed < 0.0f) gSpeed = 0.0f;
        if (gSpeed > 15.0f) gSpeed = 15.0f;
        glutPostRedisplay();
    }
}
void sound(){
    PlaySound("a1.wav", NULL,SND_ASYNC|SND_FILENAME|SND_LOOP);
}

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitWindowSize(800, 450);
    glutInitWindowPosition(80, 50);
    glutCreateWindow("A Visual Representation from Classroom to Career");
    glutDisplayFunc(display);
    glutKeyboardFunc(handleKeypress);
    glutSpecialFunc(SpecialInput49);
    glutTimerFunc(16, update, 0);
    init();
    sound();
    glutMainLoop();
    return 0;
}
