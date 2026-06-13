#ifndef SCENE_H
#define SCENE_H

typedef struct {
    const char*  name;
    float  orbit_r;
    float  radius;
    float  speed;
    float  angle;
    float  r, g, b;
} Moon;

#define MAX_MOONS 4

typedef struct {
    const char*  name;
    float  orbit_a;
    float  orbit_b;
    float  planet_r;
    float  orbit_speed;
    float  self_speed;
    float  angle;
    float  self_rot;
    float  r, g, b;
    int    has_rings;
    float  ring_inner, ring_outer;
    float  ring_tilt;
    Moon   moons[MAX_MOONS];
    int    moon_count;
    /* ── NEW FIELDS ── */
    float  axial_tilt;    /* degrees — Earth=23.5, Uranus=97.8 etc */
    float  distance_au;   /* real AU from Sun — for HUD display    */
} Planet;

#define NUM_PLANETS 8

extern Planet  planets[NUM_PLANETS];
extern float   sun_self_rot;
extern int     focused_planet;
extern float   focus_scale;
extern int     show_all_moons;
extern int     solo_render;
/* ── NEW: asteroid belt animation state ── */
extern float   asteroid_angles[280];

void scene_init(void);
void scene_draw(void);
void scene_update(float dt);

/* ── NEW ── */
void scene_set_show_labels(int v);
int  scene_get_show_labels(void);

#endif
