/* ═══════════════════════════════════════════════════════════════════
   main.c  —  ALL MEMBERS  |  IN2601 Computer Graphics
   Role: GLUT init, window, callbacks, wiring all modules together
   ═══════════════════════════════════════════════════════════════════ */

#include <GL/glut.h>
#include <stdio.h>
#include "scene.h"      /* 235521T */
#include "animation.h"  /* Member B */
#include "hud.h"        /* Member C */
#include "clipping.h"   /* Member D */
#include "input.h"      /* Member E */
// After the existing #include lines, add:
#include "quiz.h"
#include <math.h>

float solo_distance = 8.0f;   /* zoom for planet detail view */

/* ── DISPLAY — called every frame ───────────────────────────────── */
void display(void) {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    if (focused_planet >= 0 && quiz_state == QUIZ_OFF) {
        /* ── LEFT HALF: full solar system (no interaction, just background) ── */
        /* We don't draw the solar system on left — HUD covers it fully */

        /* ── RIGHT HALF: solo planet viewport ── */
        int vx = win_w / 2;
        int vw = win_w - vx;
        int vh = win_h;

        glViewport(vx, 0, vw, vh);
        glScissor(vx, 0, vw, vh);
        glEnable(GL_SCISSOR_TEST);
        glClear(GL_DEPTH_BUFFER_BIT);

        glMatrixMode(GL_PROJECTION);
        glLoadIdentity();
        gluPerspective(45.0, (double)vw / vh, 0.1, 300.0);
        glMatrixMode(GL_MODELVIEW);
        glLoadIdentity();

        /* Camera focused tightly on the planet */
        Planet *pp = &planets[focused_planet];

        /* Planet's current world position */
        float px = pp->orbit_a * cosf(pp->angle * 3.14159f / 180.0f);
        float pz = pp->orbit_b * sinf(pp->angle * 3.14159f / 180.0f);

        /* Camera orbits around the planet using same spherical coords as main cam */
        float dist = solo_distance;
        float az = cam_azimuth   * 3.14159f / 180.0f;
        float el = cam_elevation * 3.14159f / 180.0f;
        float ex = px + dist * cosf(el) * sinf(az);
        float ey =      dist * sinf(el);
        float ez = pz + dist * cosf(el) * cosf(az);

        gluLookAt(ex, ey, ez,   /* eye orbits around planet */
                  px, 0.0f, pz, /* look at planet center */
                  0.0f, 1.0f, 0.0f);

        solo_render = 1;
        scene_draw();
        solo_render = 0;

        glDisable(GL_SCISSOR_TEST);

        /* Restore full viewport */
        glViewport(0, 0, win_w, win_h);
        glMatrixMode(GL_PROJECTION);
        glLoadIdentity();
        gluPerspective(45.0, (double)win_w / win_h, 0.1, 300.0);
        glMatrixMode(GL_MODELVIEW);
        glLoadIdentity();

    } else {
        /* Normal full view */
        glViewport(0, 0, win_w, win_h);
        glMatrixMode(GL_MODELVIEW);
        glLoadIdentity();
        input_apply_camera();
        scene_draw();
        clipping_draw();
    }

    if (show_hud) hud_draw();
    glutSwapBuffers();
}

/* ── RESHAPE — window resize ─────────────────────────────────────── */
void reshape(int w, int h) {
    win_w = w; win_h = (h == 0 ? 1 : h);
    glViewport(0, 0, win_w, win_h);   /* viewport transform */
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(45.0, (double)win_w/win_h, 0.1, 300.0);
    glMatrixMode(GL_MODELVIEW);
}

/* ── MAIN ────────────────────────────────────────────────────────── */
int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
    glutInitWindowSize(1280, 800);
    glutInitWindowPosition(80, 60);
    glutCreateWindow("IN2601 Solar System Explorer | Group Project");

    glClearColor(0.02f, 0.02f, 0.06f, 1.0f);
    glShadeModel(GL_SMOOTH);

    /* Initialise all modules */
    scene_init();      /* 235521T */
    animation_init();  /* Member B */
    input_init();      /* Member E */
    quiz_init();

    /* Register GLUT callbacks */
    glutDisplayFunc(display);
    glutReshapeFunc(reshape);

    printf("\n=== IN2601 Solar System Explorer ===\n");
    printf("Drag Mouse  : Rotate   Arrow Keys : Orbit\n");
    printf("+ / -       : Zoom     Scroll     : Zoom\n");
    printf("SPACE       : Pause    F/S        : Speed\n");
    printf("L           : Labels On/Off\n");
    printf("T           : Reset sim time\n");
    printf("H           : HUD      C          : Clipping\n");
    printf("ESC         : Unfocus / Quit\n");
printf("Q           : Quiz Mode\n");
    printf("=====================================\n\n");

    glutMainLoop();
    return 0;
}
