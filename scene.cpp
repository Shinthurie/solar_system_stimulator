#include <GL/glut.h>
#include <math.h>
#include <string.h>
#include "scene.h"
#include "animation.h"

#define PI 3.14159265f

/* ── Globals ──────────────────────────────────────────────────────── */
float sun_self_rot    = 0.0f;
int   focused_planet  = -1;   /* -1 = no focus */
float focus_scale     = 1.0f;
int   show_all_moons  = 0;
int   solo_render     = 0;
static int   show_labels    = 1;
float        asteroid_angles[280];   /* per-asteroid orbit angle */
static float asteroid_radii[280];    /* per-asteroid orbit radius */
static float asteroid_speeds[280];   /* per-asteroid speed       */
/* ── Planet table ─────────────────────────────────────────────────── */
/*        name        a      b     r    orb_spd self_spd  ang  srot   R      G      B  rings  ri   ro   rt  moons mc */
Planet planets[NUM_PLANETS] = {
  { "Mercury", 2.2f, 2.10f, 0.09f, 47.9f, 10.0f, 0.0f,0.0f, 0.70f,0.60f,0.50f, 0,0,0,0,
    {}, 0,
    0.03f, 0.39f },   /* axial_tilt, distance_au */

  { "Venus",   3.0f, 2.98f, 0.17f, 35.0f,  4.0f, 1.2f,0.0f, 0.90f,0.75f,0.30f, 0,0,0,0,
    {}, 0,
    177.4f, 0.72f },

  { "Earth",   4.0f, 3.98f, 0.18f, 29.8f, 15.0f, 2.5f,0.0f, 0.20f,0.50f,0.90f, 0,0,0,0,
    {{ "Moon", 0.38f, 0.06f, 36.0f, 0.0f, 0.80f,0.78f,0.72f }}, 1,
    23.5f, 1.00f },

  { "Mars",    5.2f, 5.07f, 0.11f, 24.1f, 14.6f, 0.8f,0.0f, 0.80f,0.30f,0.20f, 0,0,0,0,
    {{ "Phobos", 0.22f,0.04f,55.0f,0.0f, 0.65f,0.55f,0.45f },
     { "Deimos", 0.32f,0.03f,28.0f,1.8f, 0.60f,0.55f,0.48f }}, 2,
    25.2f, 1.52f },

  { "Jupiter", 7.5f, 7.32f, 0.55f, 13.1f, 36.0f, 3.5f,0.0f, 0.80f,0.65f,0.40f, 0,0,0,0,
    {{ "Io",      0.85f,0.07f,24.0f,0.0f, 0.90f,0.85f,0.20f },
     { "Europa",  1.10f,0.06f,18.0f,1.4f, 0.80f,0.90f,0.95f },
     { "Ganymede",1.40f,0.09f,13.0f,2.8f, 0.70f,0.65f,0.55f },
     { "Callisto",1.75f,0.08f,9.0f, 4.2f, 0.50f,0.48f,0.45f }}, 4,
    3.1f, 5.20f },

  { "Saturn",  10.0f,9.54f, 0.45f,  9.7f, 22.0f, 1.0f,0.0f, 0.90f,0.82f,0.50f,
    1, 0.62f, 1.10f, 27.0f,
    {{ "Titan",   1.60f,0.09f, 8.0f,0.0f, 0.88f,0.60f,0.25f }}, 1,
    26.7f, 9.58f },

  { "Uranus",  13.5f,13.4f, 0.30f,  6.8f, -21.0f,2.2f,0.0f, 0.50f,0.80f,0.90f,
    1, 0.40f, 0.60f, 97.0f,
    {}, 0,
    97.8f, 19.2f },

  { "Neptune", 17.0f,16.9f, 0.28f,  5.4f, 22.0f, 4.0f,0.0f, 0.20f,0.30f,0.85f, 0,0,0,0,
    {{ "Triton",  0.70f,0.06f,-6.0f,0.0f, 0.55f,0.75f,0.80f }}, 1,
    28.3f, 30.05f },
};
/* ═══════════════════════════════════════════════════════════════════
   LIGHTING SETUP
   Phong model: ambient + diffuse + specular
   Light source = GL_LIGHT0 at the Sun (origin)
   ═══════════════════════════════════════════════════════════════════ */
static void setup_lighting(void) {
    GLfloat pos[]  = { 0.0f,0.0f,0.0f,1.0f };  /* point light at origin */
    GLfloat amb[]  = { 0.04f,0.04f,0.06f,1.0f }; /* very dark space ambient */
    GLfloat diff[] = { 1.0f, 0.95f,0.85f,1.0f }; /* warm sunlight */
    GLfloat spec[] = { 0.8f, 0.8f, 0.8f, 1.0f }; /* specular highlights */

    glLightfv(GL_LIGHT0, GL_POSITION, pos);
    glLightfv(GL_LIGHT0, GL_AMBIENT,  amb);
    glLightfv(GL_LIGHT0, GL_DIFFUSE,  diff);
    glLightfv(GL_LIGHT0, GL_SPECULAR, spec);
    glEnable(GL_LIGHT0);
    glEnable(GL_LIGHTING);
}

/* ═══════════════════════════════════════════════════════════════════
   SCENE INIT
   Enable: Z-Buffer, Back-face culling, Lighting, Colour material
   ═══════════════════════════════════════════════════════════════════ */
void scene_init(void) {
    /* Z-Buffer visible surface detection */
    glEnable(GL_DEPTH_TEST);
    glDepthFunc(GL_LESS);

    /* Back-face culling — discard polygons facing away from camera */
    glEnable(GL_CULL_FACE);
    glCullFace(GL_BACK);
    glFrontFace(GL_CCW);

    /* Use glColor3f to set material colour */
    glEnable(GL_COLOR_MATERIAL);
    glColorMaterial(GL_FRONT, GL_AMBIENT_AND_DIFFUSE);

    /* Material specular shininess */
    GLfloat matSpec[] = { 0.4f,0.4f,0.4f,1.0f };
    glMaterialfv(GL_FRONT, GL_SPECULAR,  matSpec);
    glMaterialf(GL_FRONT,  GL_SHININESS, 40.0f);

    /* Blend for ring transparency */
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    setup_lighting();

    /* Pre-compute asteroid belt positions (NEW) */
    unsigned int s = 99999u;
    for (int i = 0; i < 280; i++) {
        s = s * 1664525u + 1013904223u;
        asteroid_radii[i]  = 6.0f + (float)(s & 0xFF) / 200.0f;
        s = s * 1664525u + 1013904223u;
        asteroid_angles[i] = (float)(s & 0xFFFF) / 10430.0f;
        /* Outer asteroids orbit slower (Kepler's 3rd law approximation) */
        asteroid_speeds[i] = 0.08f / asteroid_radii[i];
    }
}

/* ═══════════════════════════════════════════════════════════════════
   SCENE UPDATE  (smooth focus_scale lerp)
   dt = delta time in seconds
   ═══════════════════════════════════════════════════════════════════ */
void scene_update(float dt) {
    float target = (focused_planet >= 0) ? 3.8f : 1.0f;
    /* Smooth lerp: approach target at 5 units/sec */
    focus_scale += (target - focus_scale) * dt * 5.0f;

    /* Rotate asteroid belt (NEW) */
    if (dt > 0) {
        for (int i = 0; i < 280; i++) {
            asteroid_angles[i] += asteroid_speeds[i] * dt * sim_speed;
            if (asteroid_angles[i] > 2.0f * 3.14159265f)
                asteroid_angles[i] -= 2.0f * 3.14159265f;
        }
    }
}

/* ── Draw 800 background stars ─────────────────────────────────── */
static void draw_stars(void) {
    glDisable(GL_LIGHTING);  /* stars always bright */
    glPointSize(1.5f);
    glColor3f(1.0f,1.0f,1.0f);

    /* LCG pseudo-random for consistent star positions each frame */
    unsigned int s = 12345u;
    glBegin(GL_POINTS);
    for (int i = 0; i < 800; i++) {
        s = s * 1664525u + 1013904223u;
        float x = ((float)(s & 0xFFFF) / 32768.0f - 1.0f) * 40.0f;
        s = s * 1664525u + 1013904223u;
        float y = ((float)(s & 0xFFFF) / 32768.0f - 1.0f) * 40.0f;
        s = s * 1664525u + 1013904223u;
        float z = ((float)(s & 0xFFFF) / 32768.0f - 1.0f) * 40.0f;
        glVertex3f(x, y, z);
    }
    glEnd();
    glEnable(GL_LIGHTING);
}

/* ── Draw elliptic orbit path ──────────────────────────────────── */
/* ECLIPTIC ORBIT: uses parametric ellipse x=a*cos(t), z=b*sin(t) */
static void draw_orbit(Planet *p) {
    glDisable(GL_LIGHTING);
    glColor3f(0.20f,0.25f,0.35f);
    glBegin(GL_LINE_LOOP);
    for (int i = 0; i < 360; i++) {
        float t = i * PI / 180.0f;
        /* Ellipse: x = semi-major * cos, z = semi-minor * sin */
        glVertex3f(p->orbit_a * cosf(t), 0.0f, p->orbit_b * sinf(t));
    }
    glEnd();
    glEnable(GL_LIGHTING);
}

/* ── Draw the Sun ─────────────────────────────────────────────── */
static void draw_sun(void) {
    /* Emissive material: Sun glows regardless of incoming light */
    GLfloat emit[]   = { 1.0f,0.88f,0.20f,1.0f };
    GLfloat noemit[] = { 0.0f,0.0f, 0.0f, 1.0f };

    glMaterialfv(GL_FRONT, GL_EMISSION, emit);
    glColor3f(1.0f,0.90f,0.25f);
    glPushMatrix();
        glRotatef(sun_self_rot, 0.0f,1.0f,0.0f); /* Sun self-rotates */
        glutSolidSphere(0.8, 40, 40);
    glPopMatrix();
    glMaterialfv(GL_FRONT, GL_EMISSION, noemit);  /* reset emission */
}

/* ── Draw Saturn / Uranus ring system ─────────────────────────── */
/* Uses GL_QUAD_STRIP as concentric ring bands (covers Filling topic) */
static void draw_rings(Planet *p) {
    glEnable(GL_BLEND);
    glDisable(GL_CULL_FACE);   /* rings visible from both sides */

    /* Tilt ring plane by ring_tilt degrees around X axis */
    glRotatef(p->ring_tilt, 1.0f,0.0f,0.0f);

    int bands = 16;
    for (int band = 0; band < bands; band++) {
        float t0 = (float)band      / bands;
        float t1 = (float)(band+1) / bands;
        float r0 = p->ring_inner + (p->ring_outer - p->ring_inner) * t0;
        float r1 = p->ring_inner + (p->ring_outer - p->ring_inner) * t1;

        /* Vary alpha for natural look: dense near inner edge */
        float alpha = 0.08f + 0.55f * sinf(t0 * PI)
                      * (0.4f + 0.6f * fabsf(sinf(t0 * PI * 4)));

        glColor4f(p->r, p->g * 0.85f, p->b * 0.5f, alpha);

        glBegin(GL_QUAD_STRIP);
        for (int i = 0; i <= 72; i++) {
            float ang = i * PI * 2.0f / 72;
            glNormal3f(0.0f,1.0f,0.0f);
            glVertex3f(r0 * cosf(ang), 0.0f, r0 * sinf(ang));
            glVertex3f(r1 * cosf(ang), 0.0f, r1 * sinf(ang));
        }
        glEnd();
    }

    glDisable(GL_BLEND);
    glEnable(GL_CULL_FACE);
}

/* ── Draw one moon (called inside parent planet's push/pop) ────── */
static void draw_moon(Moon *m) {
    /* Orbit path for moon */
    glDisable(GL_LIGHTING);
    glColor3f(0.3f,0.3f,0.4f);
    glBegin(GL_LINE_LOOP);
    for (int i = 0; i < 64; i++) {
        float t = i * PI * 2.0f / 64;
        glVertex3f(m->orbit_r * cosf(t), 0.0f, m->orbit_r * sinf(t));
    }
    glEnd();
    glEnable(GL_LIGHTING);

    /* NESTED TRANSFORM: moon revolves around planet
       We are already inside the planet's pushed matrix */
    glPushMatrix();
        glRotatef(m->angle, 0.0f,1.0f,0.0f);  /* orbit revolution */
        glTranslatef(m->orbit_r, 0.0f, 0.0f); /* move to orbit distance */
        glColor3f(m->r, m->g, m->b);
        glutSolidSphere(m->radius, 12, 12);
    glPopMatrix();
}

/* Draw a billboard text label at world position (wx, wy, wz) */
static void draw_label(const char *text, float wx, float wy, float wz) {
    glDisable(GL_LIGHTING);
    glDisable(GL_DEPTH_TEST);   /* always on top */
    glColor3f(0.85f, 0.85f, 1.0f);
    glRasterPos3f(wx, wy, wz);
    while (*text)
        glutBitmapCharacter(GLUT_BITMAP_HELVETICA_12, *text++);
    glEnable(GL_DEPTH_TEST);
    glEnable(GL_LIGHTING);
}

/* ── Draw one planet ──────────────────────────────────────────── */
/* 3D TRANSFORMATION SEQUENCE per planet:
      glRotatef(angle, Y)   → orbit revolution around Sun
      glTranslatef(x,0,z)   → move along ellipse using parametric eq
      glRotatef(self_rot, Y) → self-rotation
   All wrapped in glPushMatrix / glPopMatrix so transforms don't leak  */
static void draw_planet(int idx) {
    Planet *p = &planets[idx];
    int     is_focused = (focused_planet == idx);
    float   scale      = is_focused ? focus_scale : 1.0f;

    /* Draw orbit ellipse first (in world space, no push needed) */
      if (!solo_render) draw_orbit(p);

    /* ── PUSH: isolate this planet's transforms ── */
    glPushMatrix();

        /* STEP 1: Parametric ellipse position
           x = a * cos(angle),  z = b * sin(angle)
           This is the ecliptic orbit equation */
        float wx = p->orbit_a * cosf(p->angle * PI / 180.0f);
        float wz = p->orbit_b * sinf(p->angle * PI / 180.0f);
        glTranslatef(wx, 0.0f, wz);  /* move to position on ellipse */

        /* STEP 2: Planet self-rotation */
        /* Axial tilt — applied before self-rotation (NEW) */
        glRotatef(p->axial_tilt, 0.0f, 0.0f, 1.0f);
        glRotatef(p->self_rot,   0.0f, 1.0f, 0.0f);

        /* STEP 3: Scale if focused (planet expands on click) */
        if (is_focused) {
            glScalef(scale, scale, scale);
        }

        /* Set material colour */
        glColor3f(p->r, p->g, p->b);

        /* Draw planet sphere */
        glutSolidSphere(p->planet_r, 32, 32);

        /* Rings (inside planet's push so they inherit position) */
        if (p->has_rings) draw_rings(p);

        /* Moons — drawn when focused OR always (your choice) */
       for (int mi = 0; mi < p->moon_count; mi++) {
           if (is_focused || show_all_moons || solo_render)
                draw_moon(&p->moons[mi]);
        }

    glPopMatrix(); /* ── POP: next planet starts fresh ── */

    /* Planet name label (NEW) */
    if (show_labels) {
        float wx = p->orbit_a * cosf(p->angle * PI / 180.0f);
        float wz = p->orbit_b * sinf(p->angle * PI / 180.0f);
        draw_label(p->name, wx, p->planet_r * 1.4f + 0.15f, wz);
    }
}

/* ── Draw 280 asteroid belt particles ─────────────────────────── */
static void draw_asteroids(void) {
    glDisable(GL_LIGHTING);
    glPointSize(1.2f);
    unsigned int s = 99999u;
    glBegin(GL_POINTS);
    for (int i = 0; i < 280; i++) {
        s = s * 1664525u + 1013904223u;
        float br = 0.3f + (float)(s & 0xFF) / 400.0f;
        glColor3f(br, br*0.9f, br*0.7f);
        s = s * 1664525u + 1013904223u;
        float y = (float)(s & 7) * 0.02f - 0.07f;
        glVertex3f(asteroid_radii[i] * cosf(asteroid_angles[i]),
                   y,
                   asteroid_radii[i] * 0.96f * sinf(asteroid_angles[i]));
    }
    glEnd();
    glEnable(GL_LIGHTING);
}

/* ═══════════════════════════════════════════════════════════════════
   SCENE DRAW  — called every frame from main.c display()
   ═══════════════════════════════════════════════════════════════════ */
void scene_draw(void) {
    setup_lighting();
    draw_stars();
    if (!solo_render) {
        draw_asteroids();
        draw_sun();
        for (int i = 0; i < NUM_PLANETS; i++)
            draw_planet(i);
    } else {
        /* Solo mode: planet only, sun still used for lighting but not drawn */
        if (focused_planet >= 0)
            draw_planet(focused_planet);
    }
}
void scene_set_show_labels(int v) { show_labels = v; }
int  scene_get_show_labels(void)  { return show_labels; }
