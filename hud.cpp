/* ═══════════════════════════════════════════════════════════════════
   hud.c  —  Member C  |  IN2601 Computer Graphics
   ─────────────────────────────────────────────────────────────────
   TOPICS: Drawing 2D Primitives, Region Fill, 2D Transformations
     - glOrtho → 2D window-to-viewport mapping (2D Viewing)
     - GL_QUADS → filled rectangle (Region Fill)
     - GL_LINE_LOOP → outlined rectangle (2D Primitive)
     - glutBitmapCharacter → text rendering
     - 2D TRANSFORMS: all HUD elements positioned in pixel space
   ═══════════════════════════════════════════════════════════════════ */

#include <GL/glut.h>
#include <stdio.h>
#include "hud.h"
#include "animation.h"
#include "scene.h"
#include "quiz.h"
#include <math.h>


typedef struct {
    const char *name;
    const char *type;
    const char *diameter;
    const char *distance;
    const char *day_len;
    const char *year_len;
    const char *moons;
    const char *temp;
     const char *facts[12];
} PlanetInfo;

static const PlanetInfo planet_info[8] = {

{
    "MERCURY", "Rocky / Terrestrial",
    "4,879 km", "57.9M km from Sun",
    "58.6 Earth days", "88 Earth days",
    "0 moons", "-180 to 430 C",

    {
        "Smallest planet in the Solar System.",
        "No atmosphere to retain heat.",
        "Extreme temperature swings (600°C).",
        "Heavily cratered surface like the Moon.",
        "One of the fastest orbiting planets.",
        "Iron core takes up most of its radius.",
        "Sun appears 3x larger than on Earth.",
        "One solar day = 176 Earth days.",
        "No moons or ring system.",
        "Surface experiences constant solar radiation.",
        NULL
    }
},

{
    "VENUS", "Rocky / Terrestrial",
    "12,104 km", "108.2M km from Sun",
    "243 Earth days (retrograde)", "225 Earth days",
    "0 moons", "465 C average",

    {
        "Hottest planet in the Solar System.",
        "Surface can melt lead.",
        "Thick CO2 atmosphere (96%).",
        "Atmospheric pressure 92x Earth.",
        "Rotates backwards (retrograde).",
        "Day is longer than its year.",
        "Covered in sulfuric acid clouds.",
        "Volcanic plains dominate surface.",
        "No liquid water exists.",
        "Sun rises in the west.",
        NULL
    }
},

{
    "EARTH", "Rocky / Terrestrial",
    "12,742 km", "149.6M km from Sun",
    "24 hours", "365.25 days",
    "1 moon (Luna)", "15 C average",

    {
        "Only known planet with life.",
        "71% surface covered by water.",
        "Atmosphere is nitrogen-oxygen based.",
        "Has one large natural satellite.",
        "Magnetic field protects from solar wind.",
        "Tectonic plates constantly move.",
        "One Astronomical Unit from the Sun.",
        "Supports millions of species.",
        "Rotates once every 24 hours.",
        "Has liquid water on surface.",
        NULL
    }
},

{
    "MARS", "Rocky / Terrestrial",
    "6,779 km", "227.9M km from Sun",
    "24.6 hours", "687 Earth days",
    "2 moons (Phobos, Deimos)", "-60 C average",

    {
        "Known as the Red Planet.",
        "Home to Olympus Mons volcano.",
        "Has the largest canyon (Valles Marineris).",
        "Thin CO2 atmosphere.",
        "Dust storms can cover entire planet.",
        "Evidence of ancient water flows.",
        "Two small irregular moons.",
        "Polar ice caps contain frozen CO2.",
        "Day length similar to Earth.",
        "Target for human exploration.",
        NULL
    }
},

{
    "JUPITER", "Gas Giant",
    "139,820 km", "778.5M km from Sun",
    "9.9 hours (fastest rotation)", "11.86 Earth years",
    "95 moons", "-110 C clouds",

    {
        "Largest planet in Solar System.",
        "Could fit 1300 Earths inside.",
        "Great Red Spot is a giant storm.",
        "Storm has lasted over 350 years.",
        "Strongest magnetic field.",
        "Fastest rotating planet.",
        "Has faint ring system.",
        "95 known moons orbit it.",
        "Four Galilean moons discovered by Galileo.",
        "Acts as cosmic shield for inner planets.",
        NULL
    }
},

{
    "SATURN", "Gas Giant",
    "116,460 km", "1.43B km from Sun",
    "10.7 hours", "29.46 Earth years",
    "146 moons", "-140 C clouds",

    {
        "Famous for its ring system.",
        "Rings made of ice and rock.",
        "Ring system is extremely thin.",
        "Second largest planet.",
        "Has 146 confirmed moons.",
        "Titan has a thick atmosphere.",
        "Titan has liquid methane lakes.",
        "Less dense than water.",
        "Strong storm systems occur.",
        "Beautiful visible ring structure.",
        NULL
    }
},

{
    "URANUS", "Ice Giant",
    "50,724 km", "2.87B km from Sun",
    "17.2 hours (retrograde)", "84 Earth years",
    "28 moons", "-195 C",

    {
        "Rotates on its side (97° tilt).",
        "Likely hit by massive collision.",
        "Blue-green color from methane.",
        "Has faint ring system.",
        "Extremely cold atmosphere.",
        "84-year orbit around Sun.",
        "28 known moons.",
        "First planet discovered with telescope.",
        "Experiences extreme seasons.",
        "Ice and gas composition.",
        NULL
    }
},

{
    "NEPTUNE", "Ice Giant",
    "49,244 km", "4.50B km from Sun",
    "16.1 hours", "164.8 Earth years",
    "16 moons", "-200 C",

    {
        "Farthest planet from the Sun.",
        "Strongest winds in Solar System.",
        "Wind speeds over 2100 km/h.",
        "Deep blue color from methane.",
        "Has faint ring system.",
        "Triton is its largest moon.",
        "Triton orbits backwards.",
        "Only visited by Voyager 2.",
        "Very active storm systems.",
        "Takes 165 years to orbit Sun.",
        NULL
    }
}

};
int win_w = 1280, win_h = 800;

/* ── Switch to 2D pixel-coordinate projection ────────────────────
   This is the 2D VIEWING transformation from the lecture:
   glOrtho maps world (0,0)→(win_w,win_h) to screen coords.       */
static void begin_2d(void) {
    glDisable(GL_DEPTH_TEST);
    glDisable(GL_LIGHTING);
    glMatrixMode(GL_PROJECTION);
    glPushMatrix();
    glLoadIdentity();
    glOrtho(0, win_w, 0, win_h, -1, 1);  /* pixel-space 2D projection */
    glMatrixMode(GL_MODELVIEW);
    glPushMatrix();
    glLoadIdentity();
}

static void end_2d(void) {
    glMatrixMode(GL_PROJECTION); glPopMatrix();
    glMatrixMode(GL_MODELVIEW);  glPopMatrix();
    glEnable(GL_DEPTH_TEST);
    glEnable(GL_LIGHTING);
}

/* ── Filled rectangle — Region Fill (GL_QUADS) ──────────────────── */
static void fill_rect(float x, float y, float w, float h,
                       float r, float g, float b, float a) {
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glColor4f(r, g, b, a);
    glBegin(GL_QUADS);         /* REGION FILL: filled polygon primitive */
        glVertex2f(x,     y);
        glVertex2f(x+w,   y);
        glVertex2f(x+w,   y+h);
        glVertex2f(x,     y+h);
    glEnd();
    glDisable(GL_BLEND);
}

/* ── Rectangle outline — 2D Drawing Primitive (GL_LINE_LOOP) ───── */
static void outline_rect(float x, float y, float w, float h,
                          float r, float g, float b) {
    glColor3f(r, g, b);
    glBegin(GL_LINE_LOOP);
        glVertex2f(x, y);  glVertex2f(x+w, y);
        glVertex2f(x+w, y+h);  glVertex2f(x, y+h);
    glEnd();
}

/* ── Bitmap text at screen position ────────────────────────────── */
static void draw_text(float x, float y, const char* s,
                       float r, float g, float b) {
    glColor3f(r, g, b);
    glRasterPos2f(x, y);
    for (const char* c = s; *c; c++)
        glutBitmapCharacter(GLUT_BITMAP_HELVETICA_12, *c);
}

/* ── Main HUD draw ─────────────────────────────────────────────── */
void hud_draw(void) {
    begin_2d();

    /* ── Title panel (top-left) ────────────────────────────────── */
    fill_rect(10, win_h-70, 240, 60, 0.04f,0.06f,0.14f, 0.85f);
    outline_rect(10, win_h-70, 240, 60, 0.24f,0.49f,1.0f);
    draw_text(20, win_h-28, "SOLAR SYSTEM EXPLORER", 1.0f,0.85f,0.20f);
    draw_text(20, win_h-44, "IN2601 Computer Graphics",0.65f,0.75f,0.90f);

    /* ── Speed panel ───────────────────────────────────────────── */
    char buf[64];
    float spd = animation_get_speed();
    snprintf(buf, sizeof(buf), "Speed: %.1fx  %s",
             spd, is_paused ? "[PAUSED]" : "");

    fill_rect(10, win_h-100, 240, 24, 0.04f,0.06f,0.14f, 0.80f);
    draw_text(18, win_h-88, buf, 0.20f,0.95f,0.55f);

    /* Speed bar — FILLED RECTANGLE as progress bar (Region Fill) */
    fill_rect(10, win_h-112, 220, 8, 0.1f,0.1f,0.2f, 0.90f);
    fill_rect(10, win_h-112, (spd/10.0f)*220.0f, 8,
              0.15f,0.85f,0.45f, 0.95f);

    if (focused_planet >= 0 && quiz_state == QUIZ_OFF) {
        const PlanetInfo *pi = &planet_info[focused_planet];
        Planet *pp = &planets[focused_planet];

        int half = win_w / 2;
        int panel_h = win_h - 120;

        /* Solid left panel */
        fill_rect(0, 0, half, panel_h, 0.02f, 0.03f, 0.09f, 1.0f);
        outline_rect(0, 0, half, panel_h, 0.90f, 0.55f, 0.15f);

        /* Accent bar at top */
        fill_rect(0, panel_h - 4, half, 4, pp->r, pp->g * 0.7f, pp->b * 0.4f, 1.0f);

        /* Planet name large */
        glColor3f(1.0f, 0.78f, 0.20f);
        glRasterPos2f(24, panel_h - 36);
        for (const char *c = pi->name; *c; c++)
            glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, *c);

        /* Type badge */
        char type_buf[80];
        snprintf(type_buf, sizeof(type_buf), "%s%s", pi->type,
                 pp->has_rings ? "   [ Ring System ]" : "");
        draw_text(24, panel_h - 58, type_buf, 0.45f, 0.80f, 1.0f);

        /* Divider */
        glColor3f(0.25f, 0.35f, 0.55f);
        glBegin(GL_LINES);
            glVertex2f(14, panel_h - 68);
            glVertex2f(half - 14, panel_h - 68);
        glEnd();

        /* ── Stats grid — evenly spaced across panel height ── */
        char row[128];
        int col1 = 28, col2 = half / 2 + 14;

        /* Divide available space: header=80px, bottom=36px, rest for content */
        float content_top = panel_h - 82;
        float content_bot = 36.0f;
        float content_h   = content_top - content_bot;

        /* Stats block takes top 38% of content area */
        float stats_top = content_top;
        float stat_row_h = content_h * 0.38f / 4.0f;  /* 4 stat rows */

        for (int si = 0; si < 4; si++) {
            float sy = stats_top - si * stat_row_h;

            const char *label1 = "", *val1 = "", *label2 = "", *val2 = "";
            char v1[128], v2[128];

            if (si == 0) {
                label1 = "DIAMETER";
                snprintf(v1, sizeof(v1), "%s", pi->diameter);
                val1 = v1;
                label2 = "DISTANCE";
                snprintf(v2, sizeof(v2), "%s  (%.2f AU)", pi->distance, pp->distance_au);
                val2 = v2;
            } else if (si == 1) {
                label1 = "DAY LENGTH";
                snprintf(v1, sizeof(v1), "%s", pi->day_len);
                val1 = v1;
                label2 = "YEAR LENGTH";
                snprintf(v2, sizeof(v2), "%s", pi->year_len);
                val2 = v2;
            } else if (si == 2) {
                label1 = "MOONS";
                snprintf(v1, sizeof(v1), "%s", pi->moons);
                val1 = v1;
                label2 = "TEMPERATURE";
                snprintf(v2, sizeof(v2), "%s", pi->temp);
                val2 = v2;
            } else {
                label1 = "AXIAL TILT";
                snprintf(v1, sizeof(v1), "%.1f degrees", pp->axial_tilt);
                val1 = v1;
                label2 = "SIM TIME";
                char sim_buf[64];
                snprintf(sim_buf, sizeof(sim_buf), "%.0f Earth days",
                         animation_get_elapsed_days());
                snprintf(v2, sizeof(v2), "%s", sim_buf);
                val2 = v2;
            }

            draw_text(col1,  sy,      label1, 0.35f, 0.65f, 1.0f);
            draw_text(col1,  sy - 16, val1,   0.88f, 0.88f, 0.88f);
            draw_text(col2,  sy,      label2, 0.35f, 0.65f, 1.0f);
            draw_text(col2,  sy - 16, val2,   0.88f, 0.88f, 0.88f);
        }

        /* Divider between stats and facts */
        float div_y = stats_top - 4 * stat_row_h - 14;
        glColor3f(0.22f, 0.32f, 0.50f);
        glBegin(GL_LINES);
            glVertex2f(14, div_y);
            glVertex2f(half - 14, div_y);
        glEnd();

        /* Facts block fills remaining space evenly */
        float facts_top = div_y - 22;
        int   fact_count = 0;
        while (fact_count < 10 && pi->facts[fact_count] != NULL) fact_count++;

        float fact_step = (facts_top - content_bot - 10) / (fact_count + 1);
        /* clamp step so lines don't overlap or over-spread */
        if (fact_step > 28.0f) fact_step = 28.0f;
        if (fact_step < 16.0f) fact_step = 16.0f;

        draw_text(28, facts_top, "DISCOVERY FACTS", 0.28f, 0.82f, 0.52f);

        for (int i = 0; i < fact_count; i++) {
            float fy = facts_top - (i + 1) * fact_step;
            if (fy < content_bot + 4) break;

            /* Bullet */
            glColor3f(0.28f, 0.75f, 0.48f);
            glPointSize(4.0f);
            glBegin(GL_POINTS);
                glVertex2f(22, fy + 5);
            glEnd();

            /* Alternating brightness for readability */
            float br = (i % 2 == 0) ? 0.85f : 0.70f;
            draw_text(34, fy, pi->facts[i], br * 0.82f, br, br * 0.82f);
        }

        /* Bottom hint bar */
        fill_rect(0, 0, half, 30, 0.03f, 0.04f, 0.12f, 1.0f);
        glColor3f(0.22f, 0.32f, 0.50f);
        glBegin(GL_LINES);
            glVertex2f(0, 30); glVertex2f(half, 30);
        glEnd();
        draw_text(14, 10, "1-8: Switch planet    +/-: Zoom    Drag: Rotate    ESC: Back",
                  0.38f, 0.48f, 0.68f);
                  
        /* Right side thin overlay label at top */
        draw_text(half + 12, win_h - 22, pi->name, 0.80f, 0.60f, 1.0f);
        if (pp->moon_count > 0) {
            char mc[32];
            snprintf(mc, sizeof(mc), "%d moon%s orbiting",
                     pp->moon_count, pp->moon_count > 1 ? "s" : "");
            draw_text(half + 12, win_h - 40, mc, 0.55f, 0.75f, 0.90f);
        }
    }
    /* ── Controls (bottom-left) — only when no planet focused ───── */
    if (focused_planet < 0) {
    fill_rect(10, 10, 265, 125, 0.04f, 0.06f, 0.14f, 0.80f);
    outline_rect(10, 10, 265, 125, 0.25f, 0.30f, 0.45f);
    outline_rect(10, 10, 265, 125, 0.25f,0.30f,0.45f);
    draw_text(20,118, "CONTROLS",             0.24f,0.60f,1.0f);
    draw_text(20, 98, "Mouse Drag  : Rotate view",  0.75f,0.75f,0.75f);
    draw_text(20, 84, "Arrow Keys  : Orbit camera", 0.75f,0.75f,0.75f);
    draw_text(20, 70, "+ / -       : Zoom in / out",0.75f,0.75f,0.75f);
    draw_text(20, 56, "SPACE       : Pause/Resume", 0.75f,0.75f,0.75f);
    draw_text(20, 42, "F/S         : Speed up/down",0.75f,0.75f,0.75f);
    draw_text(20, 28, "H:HUD  C:Clip  R:Reset  ESC",0.75f,0.75f,0.75f);
    draw_text(20, 14,  "1-8: Focus planet  M:Moons  Q:Quiz", 0.75f,0.75f,0.75f);
    }
    quiz_draw();
    end_2d();
}
