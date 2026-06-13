/* ═══════════════════════════════════════════════════════════════════
   input.c  —  Member E  |  IN2601 Computer Graphics
   ─────────────────────────────────────────────────────────────────
   TOPICS: 3D Transformations & Viewing
     - Spherical coordinate camera (azimuth, elevation, distance)
     - gluLookAt: builds the VIEW TRANSFORMATION MATRIX
     - Camera is a 3D transform applied before every scene draw
   ═══════════════════════════════════════════════════════════════════ */

#include <GL/glut.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include "input.h"
#include "animation.h"
#include "clipping.h"
#include "scene.h"
#include "quiz.h"

#define PI 3.14159265f
#define CLAMP(v,lo,hi) ((v)<(lo)?(lo):(v)>(hi)?(hi):(v))

/* Camera spherical coordinates */
float cam_azimuth   = 20.0f;   /* horizontal angle */
float cam_elevation = 25.0f;   /* vertical angle */
float cam_distance  = 22.0f;   /* zoom level */

int show_hud = 1;

static int drag = 0, last_x = 0, last_y = 0;

/* ── Apply camera: spherical coords → gluLookAt ─────────────────
   Converts azimuth/elevation/distance to Cartesian eye position
   then calls gluLookAt (VIEW TRANSFORMATION from lecture).        */
void input_apply_camera(void) {
    float az = cam_azimuth   * PI / 180.0f;
    float el = cam_elevation * PI / 180.0f;
    float ex = cam_distance * cosf(el) * sinf(az);
    float ey = cam_distance * sinf(el);
    float ez = cam_distance * cosf(el) * cosf(az);
    gluLookAt(ex, ey, ez,  /* eye */
              0.0,0.0,0.0, /* look at Sun */
              0.0,1.0,0.0); /* world up */
}

/* ── Keyboard ───────────────────────────────────────────────────── */
static void keyboard(unsigned char key, int x, int y)
{
    if (quiz_state != QUIZ_OFF)
    {
        quiz_key(key);
        glutPostRedisplay();
        return;
    }

    switch(key)
    {
        case ' ':
            animation_toggle_pause();
            break;

        case 'f':
        case 'F':
            animation_speed_up();
            break;

        case 's':
        case 'S':
            animation_slow_down();
            break;

        case '+':
            if (focused_planet >= 0)
                solo_distance = CLAMP(solo_distance - 0.5f, 1.5f, 30.0f);
            else
                cam_distance = CLAMP(cam_distance - 1.5f, 3.0f, 60.0f);
            break;
        case '-':
            if (focused_planet >= 0)
                solo_distance = CLAMP(solo_distance + 0.5f, 1.5f, 30.0f);
            else
                cam_distance = CLAMP(cam_distance + 1.5f, 3.0f, 60.0f);
            break;

        case 'h':
        case 'H':
            show_hud = !show_hud;
            break;

        case 'c':
        case 'C':
            show_clipping = !show_clipping;
            break;

        case 'r':
        case 'R':
            cam_azimuth = 20.0f;
            cam_elevation = 25.0f;
            cam_distance = 22.0f;
            break;

        case 27:
            if (focused_planet >= 0)
                focused_planet = -1;
            else
                exit(0);
            break;

        case '1':
            focused_planet = 0;
            break;

        case '2':
            focused_planet = 1;
            break;

        case '3':
            focused_planet = 2;
            break;

        case '4':
            focused_planet = 3;
            break;

        case '5':
            focused_planet = 4;
            break;

        case '6':
            focused_planet = 5;
            break;

        case '7':
            focused_planet = 6;
            break;

        case '8':
            focused_planet = 7;
            break;

        case 'q': case 'Q':
            if (quiz_state == QUIZ_OFF)
             quiz_state = QUIZ_SELECT;
           break;
            case 'm':
case 'M':
    show_all_moons = !show_all_moons;
    break;
    
    case 'l':
        case 'L':
            scene_set_show_labels(!scene_get_show_labels());
            break;

        case 't':
        case 'T':
            animation_reset();
            break;
    }
    glutPostRedisplay();
}

/* ── Arrow keys ─────────────────────────────────────────────────── */
static void special(int key, int x, int y) {
    switch(key) {
        case GLUT_KEY_LEFT:  cam_azimuth  -= 4.0f; break;
        case GLUT_KEY_RIGHT: cam_azimuth  += 4.0f; break;
        case GLUT_KEY_UP:
            cam_elevation = CLAMP(cam_elevation+3.0f, 2.0f, 88.0f); break;
        case GLUT_KEY_DOWN:
            cam_elevation = CLAMP(cam_elevation-3.0f, 2.0f, 88.0f); break;
    }
    glutPostRedisplay();
}

/* ── Mouse ──────────────────────────────────────────────────────── */
static void mouse_btn(int btn, int state, int x, int y) {
    if (btn == GLUT_LEFT_BUTTON) {
        drag = (state == GLUT_DOWN);
        last_x = x; last_y = y;
        /* Click-to-focus: check if mouse is near a planet */
        if (state == GLUT_UP) {
            /* Simple: cycle through planets on click in centre region */
        }
    }
    /* Scroll wheel zoom */
    if (btn == 3) {
        if (focused_planet >= 0) solo_distance = CLAMP(solo_distance-0.4f,1.5f,30.0f);
        else cam_distance = CLAMP(cam_distance-0.8f,3.0f,60.0f);
    }
    if (btn == 4) {
        if (focused_planet >= 0) solo_distance = CLAMP(solo_distance+0.4f,1.5f,30.0f);
        else cam_distance = CLAMP(cam_distance+0.8f,3.0f,60.0f);
    }
    glutPostRedisplay();
}

static void mouse_move(int x, int y) {
    if (drag) {
        cam_azimuth   += (x - last_x) * 0.45f;
        cam_elevation -= (y - last_y) * 0.45f;
        cam_elevation  = CLAMP(cam_elevation, 2.0f, 88.0f);
        last_x = x; last_y = y;
        glutPostRedisplay();
    }
}

void input_init(void) {
    glutKeyboardFunc(keyboard);
    glutSpecialFunc(special);
    glutMouseFunc(mouse_btn);
    glutMotionFunc(mouse_move);
}
