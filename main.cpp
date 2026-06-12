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

/* ── DISPLAY — called every frame ───────────────────────────────── */
void display(void) {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    /* Set up camera (3D view transform) */
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
    input_apply_camera();    /* Member E */

    /* Draw 3D scene */
    scene_draw();            /* 235521T */

    /* Cohen-Sutherland clipping demo */
    clipping_draw();         /* Member D */

    /* 2D HUD on top (switches to ortho internally) */
    if (show_hud) hud_draw(); /* Member C */

    glutSwapBuffers();       /* DOUBLE BUFFERING */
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
