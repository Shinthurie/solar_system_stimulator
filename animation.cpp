/* ═══════════════════════════════════════════════════════════════════
   animation.c  —  Member B  |  IN2601 Computer Graphics
   ─────────────────────────────────────────────────────────────────
   TOPICS: Computer Animation
     - Real-time animation loop (glutTimerFunc ~60 FPS)
     - Double buffering (glutSwapBuffers called from main.c display)
     - Keyframe system: sim_speed scales all planet angles
     - Periodic motion: angles wrap at 360 degrees
   ═══════════════════════════════════════════════════════════════════ */

#include <GL/glut.h>
#include "animation.h"
#include "scene.h"   /* for planets[], sun_self_rot */

#define TIMER_MS 16     /* 1000/16 ≈ 62.5 FPS */

float sim_speed = 1.0f;
int   is_paused = 0;
static float elapsed_days = 0.0f;   /* NEW */

/* ── Timer callback — THE animation loop ─────────────────────────
   Called every TIMER_MS ms by GLUT.
   Updates all planet orbital angles and requests redraw.          */
static void timer_cb(int val) {
    if (!is_paused) {
        float dt = (TIMER_MS / 1000.0f) * sim_speed;

        /* Update each planet orbit angle — KEYFRAME: speed is the scale */
        for (int i = 0; i < NUM_PLANETS; i++) {
            planets[i].angle    += planets[i].orbit_speed * dt;
            planets[i].self_rot += planets[i].self_speed  * dt;
            /* PERIODIC MOTION: wrap at 360 */
            if (planets[i].angle    > 360.0f) planets[i].angle    -= 360.0f;
            if (planets[i].self_rot > 360.0f) planets[i].self_rot -= 360.0f;

            /* Update moon angles too */
            for (int m = 0; m < planets[i].moon_count; m++) {
                planets[i].moons[m].angle += planets[i].moons[m].speed * dt;
                if (planets[i].moons[m].angle > 360.0f)
                    planets[i].moons[m].angle -= 360.0f;
            }
            /* Accumulate simulated days (NEW) */
        elapsed_days += dt * 365.0f;
        }
        sun_self_rot += 2.0f * dt;
        if (sun_self_rot > 360.0f) sun_self_rot -= 360.0f;

        /* Update focus_scale lerp in scene.c */
        scene_update(dt);
    }

    glutPostRedisplay();                      /* request redraw */
    glutTimerFunc(TIMER_MS, timer_cb, 0);    /* re-register */
}

void animation_init(void) {
    glutTimerFunc(TIMER_MS, timer_cb, 0);   /* start the loop */
}

void animation_speed_up(void) {
    if (sim_speed < 10.0f) sim_speed += 0.5f;
}
void animation_slow_down(void) {
    sim_speed -= 0.2f;
    if (sim_speed < 0.1f) sim_speed = 0.1f;
}
void  animation_toggle_pause(void) { is_paused = !is_paused; }
float animation_get_speed(void)    { return sim_speed; }
float animation_get_elapsed_days(void) { return elapsed_days; }
void  animation_reset(void)            { elapsed_days = 0.0f; }
