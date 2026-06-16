#include <GL/glut.h>
#include "clipping.h"

int show_clipping = 0;
#define CL_XMIN  -3.5f
#define CL_XMAX   3.5f
#define CL_ZMIN  -3.5f
#define CL_ZMAX   3.5f

#define INSIDE 0   /* 0000 */
#define LEFT   1   /* 0001 */
#define RIGHT  2   /* 0010 */
#define BOTTOM 4   /* 0100 */
#define TOP    8   /* 1000 */

static int region_code(float x, float z) {
    int code = INSIDE;
    if      (x < CL_XMIN) code |= LEFT;
    else if (x > CL_XMAX) code |= RIGHT;
    if      (z < CL_ZMIN) code |= BOTTOM;
    else if (z > CL_ZMAX) code |= TOP;
    return code;
}

static int clip_cs(float *x0, float *z0, float *x1, float *z1) {
    int c0 = region_code(*x0, *z0);
    int c1 = region_code(*x1, *z1);

    while (1) {
        if (!(c0 | c1)) return 1;  /* TRIVIAL ACCEPT */
        if  (c0 & c1)  return 0;  /* TRIVIAL REJECT */

        float x, z;
        int cout = c0 ? c0 : c1;

        if      (cout & TOP)    { x = *x0 + (*x1-*x0)*(CL_ZMAX-*z0)/(*z1-*z0); z = CL_ZMAX; }
        else if (cout & BOTTOM) { x = *x0 + (*x1-*x0)*(CL_ZMIN-*z0)/(*z1-*z0); z = CL_ZMIN; }
        else if (cout & RIGHT)  { z = *z0 + (*z1-*z0)*(CL_XMAX-*x0)/(*x1-*x0); x = CL_XMAX; }
        else                    { z = *z0 + (*z1-*z0)*(CL_XMIN-*x0)/(*x1-*x0); x = CL_XMIN; }

        if (cout == c0) { *x0=x; *z0=z; c0 = region_code(x, z); }
        else            { *x1=x; *z1=z; c1 = region_code(x, z); }
    }
}

void clipping_draw(void) {
    if (!show_clipping) return;
    glDisable(GL_LIGHTING);

    /* Draw clipping window border */
    glLineWidth(2.5f);
    glColor3f(0.95f,0.20f,0.25f);
    glBegin(GL_LINE_LOOP);
        glVertex3f(CL_XMIN, 0.05f, CL_ZMIN);
        glVertex3f(CL_XMAX, 0.05f, CL_ZMIN);
        glVertex3f(CL_XMAX, 0.05f, CL_ZMAX);
        glVertex3f(CL_XMIN, 0.05f, CL_ZMAX);
    glEnd();
    glLineWidth(1.0f);
    float lines[5][4] = {
        {-6.0f,-1.0f, 6.0f, 1.0f},
        {-1.0f,-6.0f, 1.0f, 6.0f},
        {-5.0f, 2.5f, 5.0f,-2.5f},
        {-7.0f,-7.0f, 3.0f, 3.0f},
        { 2.0f,-7.0f, 2.0f, 7.0f},
    };

    for (int i = 0; i < 5; i++) {
        float x0 = lines[i][0], z0 = lines[i][1];
        float x1 = lines[i][2], z1 = lines[i][3];

        glColor3f(0.45f,0.08f,0.08f);
        glBegin(GL_LINES);
            glVertex3f(lines[i][0], 0.05f, lines[i][1]);
            glVertex3f(lines[i][2], 0.05f, lines[i][3]);
        glEnd();
        if (clip_cs(&x0, &z0, &x1, &z1)) {
            glLineWidth(2.5f);
            glColor3f(0.15f,0.95f,0.40f);
            glBegin(GL_LINES);
                glVertex3f(x0, 0.05f, z0);
                glVertex3f(x1, 0.05f, z1);
            glEnd();
            glLineWidth(1.0f);
        }
    }
    glEnable(GL_LIGHTING);
}
