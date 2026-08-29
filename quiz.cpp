
#include <GL/glut.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#include "quiz.h"
#include "scene.h"
#include "hud.h"
#include "input.h"

/* ── Constants ──────────────────────────────────────────────────── */
#define QZ_MAX_CHOICES 4
#define QZ_TOTAL_Q     50
#define QZ_QUIZ_LENGTH 10

/* ── Question data ──────────────────────────────────────────────── */
typedef struct {
    const char *question;
    const char *choices[QZ_MAX_CHOICES];
    int         correct;
    int         planet_idx;   /* which planet this question relates to */
    const char *fun_fact;
    int         difficulty;   /* 0=easy 1=medium 2=hard */
} QuizQuestion;

static const QuizQuestion question_pool[QZ_TOTAL_Q] = {

    /* ── EASY (0) ── 18 questions ─────────────────────────────── */
    { "Which planet is known as the Red Planet?",
      { "Venus","Mars","Mercury","Jupiter" }, 1, 3,
      "Iron oxide on the surface gives Mars its reddish color.", 0 },

    { "Which planet is the largest in the Solar System?",
      { "Saturn","Jupiter","Neptune","Earth" }, 1, 4,
      "Jupiter contains more than twice the mass of all other planets combined.", 0 },

    { "Which planet is famous for its beautiful rings?",
      { "Uranus","Neptune","Saturn","Jupiter" }, 2, 5,
      "Saturn's rings are mostly made of ice particles and rock.", 0 },

    { "Which planet is called Earth's twin because of its similar size?",
      { "Venus","Mars","Mercury","Saturn" }, 0, 1,
      "Venus is nearly the same size as Earth but very different in nature.", 0 },

    { "Which planet is the hottest in the Solar System?",
      { "Mercury","Venus","Mars","Jupiter" }, 1, 1,
      "Venus has a runaway greenhouse effect trapping heat.", 0 },

    { "Which planet has the Great Red Spot?",
      { "Saturn","Jupiter","Mars","Neptune" }, 1, 4,
      "The Great Red Spot is a giant storm larger than Earth.", 0 },

    { "Which planet is farthest from the Sun?",
      { "Uranus","Neptune","Saturn","Jupiter" }, 1, 7,
      "Neptune takes about 165 Earth years to orbit the Sun.", 0 },

    { "Which planet has the most moons currently known?",
      { "Earth","Jupiter","Mars","Mercury" }, 1, 4,
      "Jupiter has over 90 confirmed moons.", 0 },

    { "Which planet is the smallest in the Solar System?",
      { "Mercury","Mars","Venus","Earth" }, 0, 0,
      "Mercury is only slightly larger than Earth's Moon.", 0 },

    { "Which planet has liquid water oceans on its surface?",
      { "Mars","Earth","Venus","Mercury" }, 1, 2,
      "Earth is the only known planet with stable surface liquid water.", 0 },

    { "Which planet has two small moons named Phobos and Deimos?",
      { "Mars","Venus","Mercury","Earth" }, 0, 3,
      "Both Martian moons may be captured asteroids.", 0 },

    { "Which planet is closest to the Sun?",
      { "Venus","Earth","Mercury","Mars" }, 2, 0,
      "Mercury completes one orbit every 88 Earth days.", 0 },

    { "Which planet is sometimes called the Morning Star?",
      { "Mercury","Venus","Mars","Jupiter" }, 1, 1,
      "Venus shines brightly before sunrise and after sunset.", 0 },

    { "Which planet is known as the Blue Planet?",
      { "Neptune","Uranus","Earth","Venus" }, 2, 2,
      "Earth looks blue from space because of its oceans.", 0 },

    { "Which planet is second largest in the Solar System?",
      { "Jupiter","Neptune","Saturn","Uranus" }, 2, 5,
      "Saturn is smaller only than Jupiter.", 0 },

    { "Which planet is the first gas giant from the Sun?",
      { "Saturn","Uranus","Neptune","Jupiter" }, 3, 4,
      "Jupiter begins the outer planet region of our solar system.", 0 },

    { "Which planet has a moon named Titan?",
      { "Jupiter","Neptune","Saturn","Mars" }, 2, 5,
      "Titan is larger than the planet Mercury.", 0 },

    { "Which planet has a moon named Europa?",
      { "Saturn","Mars","Earth","Jupiter" }, 3, 4,
      "Europa may contain a liquid water ocean beneath its icy surface.", 0 },

    /* ── MEDIUM (1) ── 18 questions ────────────────────────────── */
    { "Which planet has the strongest magnetic field?",
      { "Earth","Saturn","Jupiter","Neptune" }, 2, 4,
      "Jupiter's magnetic field is 20,000 times stronger than Earth's.", 1 },

    { "Which planet rotates the fastest?",
      { "Saturn","Jupiter","Earth","Mars" }, 1, 4,
      "Jupiter spins once in about 10 hours despite its massive size.", 1 },

    { "Which planet takes the longest to orbit the Sun?",
      { "Saturn","Uranus","Jupiter","Neptune" }, 3, 7,
      "Neptune needs about 165 years for one complete orbit.", 1 },

    { "Which planet has a giant hexagon-shaped storm at its north pole?",
      { "Jupiter","Uranus","Neptune","Saturn" }, 3, 5,
      "Saturn's polar hexagon is larger than Earth and has persisted for decades.", 1 },

    { "Which planet has the highest mountain in the Solar System?",
      { "Earth","Venus","Mars","Mercury" }, 2, 3,
      "Olympus Mons on Mars stands about 22 km high — nearly 3x Everest.", 1 },

    { "Which planet experiences seasons due to its tilted axis?",
      { "Earth only","Mars only","Both Earth and Mars","Neither" }, 2, 2,
      "Both Earth and Mars have significant axial tilts causing seasons.", 1 },

    { "Which planet rotates the slowest?",
      { "Mercury","Mars","Earth","Venus" }, 3, 1,
      "Venus takes 243 Earth days to complete one rotation.", 1 },

    { "Which planet has Valles Marineris canyon system?",
      { "Venus","Mercury","Mars","Earth" }, 2, 3,
      "Valles Marineris is over 4,000 km long — as wide as the USA.", 1 },

    { "Which planet has the largest ring system?",
      { "Jupiter","Uranus","Neptune","Saturn" }, 3, 5,
      "Saturn's rings extend hundreds of thousands of kilometers.", 1 },

    { "Which planet has the moon Triton?",
      { "Uranus","Saturn","Jupiter","Neptune" }, 3, 7,
      "Triton orbits Neptune backwards — it is the only large retrograde moon.", 1 },

    { "Which planet has the moon Ganymede?",
      { "Saturn","Mars","Jupiter","Neptune" }, 2, 4,
      "Ganymede is the largest moon in the Solar System, bigger than Mercury.", 1 },

    { "Which planet has the lowest density in the Solar System?",
      { "Jupiter","Neptune","Uranus","Saturn" }, 3, 5,
      "Saturn is so light it would float if placed in a large enough ocean.", 1 },

    { "Which planet is classified as an ice giant?",
      { "Jupiter","Saturn","Uranus","Mars" }, 2, 6,
      "Uranus is composed largely of icy materials like water and ammonia.", 1 },

    { "Which planet has the brightest appearance in Earth's night sky?",
      { "Jupiter","Mars","Saturn","Venus" }, 3, 1,
      "Venus is the brightest natural object after the Sun and Moon.", 1 },

    { "Which planet's year lasts about 687 Earth days?",
      { "Venus","Mercury","Earth","Mars" }, 3, 3,
      "Mars takes nearly two Earth years to complete one orbit.", 1 },

    { "Which planet has polar ice caps made of water and CO2?",
      { "Earth only","Mars only","Both Earth and Mars","Jupiter" }, 2, 3,
      "Mars has both water ice and dry ice (CO2) in its polar caps.", 1 },

    { "Which planet has clouds of sulfuric acid?",
      { "Mars","Earth","Mercury","Venus" }, 3, 1,
      "Venus's thick cloud layers are made of highly corrosive sulfuric acid.", 1 },

    { "Which planet has the moon Io, the most volcanically active world?",
      { "Saturn","Mars","Earth","Jupiter" }, 3, 4,
      "Io has hundreds of volcanoes constantly erupting due to Jupiter's tidal forces.", 1 },

    /* ── HARD (2) ── 14 questions ──────────────────────────────── */
    { "Which planet has the coldest atmosphere despite not being farthest from the Sun?",
      { "Neptune","Saturn","Mars","Uranus" }, 3, 6,
      "Uranus is colder than Neptune due to its unusual internal heat structure.", 2 },

    { "Which planet is tilted by about 98 degrees on its side?",
      { "Venus","Neptune","Mars","Uranus" }, 3, 6,
      "Uranus essentially rolls around the Sun due to a massive ancient collision.", 2 },

    { "Which planet was discovered using mathematical predictions before observation?",
      { "Uranus","Mars","Saturn","Neptune" }, 3, 7,
      "Neptune's position was predicted by Adams and Le Verrier from orbital anomalies.", 2 },

    { "Which planet has the most eccentric orbit among the eight major planets?",
      { "Mars","Earth","Venus","Mercury" }, 3, 0,
      "Mercury's orbit is noticeably elongated compared to other planets.", 2 },

    { "Which planet helped confirm Einstein's theory of general relativity?",
      { "Venus","Earth","Mars","Mercury" }, 3, 0,
      "Mercury's orbital precession could only be explained by general relativity.", 2 },

    { "Which planet's moon Titan has lakes of liquid methane?",
      { "Jupiter","Neptune","Mars","Saturn" }, 3, 5,
      "Titan is the only moon with a thick atmosphere and surface liquids.", 2 },

    { "Which planet hosts the moon Enceladus that ejects water geysers?",
      { "Jupiter","Neptune","Uranus","Saturn" }, 3, 5,
      "Enceladus shoots water-rich plumes into space from a subsurface ocean.", 2 },

    { "Which planet hosts the moon Miranda with dramatic cliffs 10x taller than Everest?",
      { "Neptune","Saturn","Jupiter","Uranus" }, 3, 6,
      "Miranda's Verona Rupes is one of the tallest known cliffs in the Solar System.", 2 },

    { "Which planet has the largest planetary magnetosphere in the Solar System?",
      { "Saturn","Earth","Neptune","Jupiter" }, 3, 4,
      "Jupiter's magnetosphere extends millions of kilometers toward the Sun.", 2 },

    { "Which planet's rings were first mistaken for moons by Galileo?",
      { "Jupiter","Uranus","Neptune","Saturn" }, 3, 5,
      "Galileo saw Saturn's rings in 1610 but his telescope could not resolve them clearly.", 2 },

    { "Which planet has the most powerful auroras in the Solar System?",
      { "Earth","Saturn","Neptune","Jupiter" }, 3, 4,
      "Jupiter's auroras are thousands of times more powerful than Earth's.", 2 },

    { "Which planet has the largest number of Trojan asteroids sharing its orbit?",
      { "Mars","Earth","Neptune","Jupiter" }, 3, 4,
      "Thousands of Trojan asteroids share Jupiter's orbit at Lagrange points.", 2 },

    { "Which planet has a year lasting about 84 Earth years?",
      { "Neptune","Saturn","Jupiter","Uranus" }, 3, 6,
      "Uranus moves very slowly, taking 84 years to complete one orbit.", 2 },

    { "Which planet's orbit is most circular among all eight planets?",
      { "Earth","Mars","Mercury","Venus" }, 3, 1,
      "Venus has the lowest orbital eccentricity — nearly a perfect circle.", 2 },
};

/* ── State ──────────────────────────────────────────────────────── */
int            quiz_state        = QUIZ_OFF;
int            quiz_planet_focus = -1;
QuizDifficulty quiz_difficulty   = DIFF_EASY;

static int   q_order[QZ_QUIZ_LENGTH];
static int   q_cursor        = 0;
static int   score           = 0;
static int   answered        = 0;
static int   last_choice     = -1;
static int   selected_choice = 0;
static int   diff_cursor     = 0;   /* 0=Easy 1=Medium 2=Hard on select screen */
static int   qz_rand_seeded  = 0;

/* ── Internal helpers ───────────────────────────────────────────── */
static void build_order(void) {
    int filtered[QZ_TOTAL_Q], fc = 0;
    for (int i = 0; i < QZ_TOTAL_Q; i++)
        if (question_pool[i].difficulty == (int)quiz_difficulty)
            filtered[fc++] = i;

    if (fc == 0) {
        for (int i = 0; i < QZ_TOTAL_Q; i++) filtered[fc++] = i;
    }

    /* Fisher-Yates shuffle */
    for (int i = fc - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        int tmp = filtered[i]; filtered[i] = filtered[j]; filtered[j] = tmp;
    }

    int take = (fc < QZ_QUIZ_LENGTH) ? fc : QZ_QUIZ_LENGTH;
    for (int i = 0; i < take; i++) q_order[i] = filtered[i];
}

static const QuizQuestion *current_q(void) {
    return &question_pool[q_order[q_cursor % QZ_QUIZ_LENGTH]];
}

/* ── 2D drawing helpers (prefixed qz_ to avoid name collisions) ──── */
static void qz_fill(float x, float y, float w, float h, float shade, float a) {
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glColor4f(shade, shade, shade, a);
    glBegin(GL_QUADS);
        glVertex2f(x,   y);   glVertex2f(x+w, y);
        glVertex2f(x+w, y+h); glVertex2f(x,   y+h);
    glEnd();
    glDisable(GL_BLEND);
}

static void qz_text(float x, float y, const char *s, void *font) {
    glColor3f(1.0f, 1.0f, 1.0f);
    glRasterPos2f(x, y);
    for (const char *c = s; *c; c++)
        glutBitmapCharacter(font, *c);
}

static void qz_text_wrap(float x, float y, const char *s,
                          float line_h, int max_w, void *font) {
    char line[128]; int li = 0;
    float cy = y;
    for (const char *p = s; ; p++) {
        if (*p == '\0' || li >= max_w) {
            if (li > 0) {
                line[li] = '\0';
                qz_text(x, cy, line, font);
                cy -= line_h; li = 0;
            }
            if (*p == '\0') break;
        }
        line[li++] = *p;
    }
}
//
/* ── DDA LINE ALGORITHM — used to draw panel/choice borders ──────── */
static void qz_dda_line(int x0, int y0, int x1, int y1) {
    int dx = x1 - x0;
    int dy = y1 - y0;
    int steps = abs(dx) > abs(dy) ? abs(dx) : abs(dy);
    if (steps == 0) steps = 1;

    float xInc = (float)dx / steps;
    float yInc = (float)dy / steps;
    float x = (float)x0, y = (float)y0;

    glColor3f(1.0f, 1.0f, 1.0f);
    glBegin(GL_POINTS);
    for (int i = 0; i <= steps; i++) {
        glVertex2f(roundf(x), roundf(y));
        x += xInc;
        y += yInc;
    }
    glEnd();
}

/* Rectangle border drawn as 4 edges via the DDA line algorithm */
static void qz_outline_rect_dda(float x, float y, float w, float h) {
    int x0 = (int)x,     y0 = (int)y;
    int x1 = (int)(x+w), y1 = (int)(y+h);
    qz_dda_line(x0, y0, x1, y0);  /* bottom */
    qz_dda_line(x1, y0, x1, y1);  /* right  */
    qz_dda_line(x1, y1, x0, y1);  /* top    */
    qz_dda_line(x0, y1, x0, y0);  /* left   */
}

/* ── MIDPOINT CIRCLE ALGORITHM — "correct" marker ─────────────────── */
static void qz_plot_circle_pts(int xc, int yc, int x, int y) {
    glBegin(GL_POINTS);
        glVertex2i(xc + x, yc + y);
        glVertex2i(xc - x, yc + y);
        glVertex2i(xc + x, yc - y);
        glVertex2i(xc - x, yc - y);
        glVertex2i(xc + y, yc + x);
        glVertex2i(xc - y, yc + x);
        glVertex2i(xc + y, yc - x);
        glVertex2i(xc - y, yc - x);
    glEnd();
}

static void qz_draw_correct_marker(float cx, float cy, int radius) {
    int xc = (int)cx, yc = (int)cy, r = radius;
    int x = 0, y = r;
    int p = 1 - r;

    glColor3f(1.0f, 1.0f, 1.0f);
    qz_plot_circle_pts(xc, yc, x, y);
    while (x < y) {
        x++;
        if (p < 0) p += 2 * x + 1;
        else { y--; p += 2 * x - 2 * y + 1; }
        qz_plot_circle_pts(xc, yc, x, y);
    }
}

/* ── MIDPOINT ELLIPSE ALGORITHM — "wrong" marker ──────────────────── */
static void qz_plot_ellipse_pts(int xc, int yc, int x, int y) {
    glBegin(GL_POINTS);
        glVertex2i(xc + x, yc + y);
        glVertex2i(xc - x, yc + y);
        glVertex2i(xc + x, yc - y);
        glVertex2i(xc - x, yc - y);
    glEnd();
}

static void qz_draw_wrong_marker(float cx, float cy, int radX, int radY) {
    int xc = (int)cx, yc = (int)cy;
    float rx2 = (float)radX * radX;
    float ry2 = (float)radY * radY;

    int x = 0, y = radY;
    glColor3f(1.0f, 1.0f, 1.0f);

    /* Region 1 */
    float p1 = ry2 - rx2 * radY + 0.25f * rx2;
    while (rx2 * (y - 0.5f) > ry2 * (x + 1)) {
        qz_plot_ellipse_pts(xc, yc, x, y);
        if (p1 < 0) {
            p1 += ry2 * (2 * x + 3);
        } else {
            p1 += ry2 * (2 * x + 3) + rx2 * (-2 * y + 2);
            y--;
        }
        x++;
    }

    /* Region 2 */
    float p2 = ry2 * (x + 0.5f) * (x + 0.5f) + rx2 * (y - 1) * (y - 1) - rx2 * ry2;
    while (y >= 0) {
        qz_plot_ellipse_pts(xc, yc, x, y);
        if (p2 > 0) {
            p2 += rx2 * (-2 * y + 3);
        } else {
            p2 += rx2 * (-2 * y + 3) + ry2 * (2 * x + 2);
            x++;
        }
        y--;
    }
}

/* ── BOUNDARY FILL ALGORITHM ───────────────────────────────────────
   Stack-based boundary fill: starting at (x,y), plots pixels white
   and spreads to 4-connected neighbours, stopping when a pixel is
   already the boundary colour (white) or already filled (white),
   or when it leaves the given bounding box [bx0,by0]-[bx1,by1].

   Reads back from the back buffer (GL_BACK) since this overlay is
   drawn with double buffering; bounding box keeps the read/scan
   region small for performance.                                    */
typedef struct { int x, y; } QzPoint;
#define QZ_FILL_STACK 4096

static void qz_boundary_fill(int x, int y, int bx0, int by0, int bx1, int by1) {
    static QzPoint stack[QZ_FILL_STACK];
    int top = 0;
    stack[top++] = (QzPoint){ x, y };

    glReadBuffer(GL_BACK);
    glColor3f(1.0f, 1.0f, 1.0f);

    while (top > 0) {
        QzPoint p = stack[--top];

        if (p.x < bx0 || p.x > bx1 || p.y < by0 || p.y > by1) continue;

        GLubyte px[3];
        glReadPixels(p.x, p.y, 1, 1, GL_RGB, GL_UNSIGNED_BYTE, px);

        /* stop at boundary/already-filled (white) pixels */
        if (px[0] > 200 && px[1] > 200 && px[2] > 200) continue;

        glBegin(GL_POINTS);
            glVertex2i(p.x, p.y);
        glEnd();

        if (top + 4 < QZ_FILL_STACK) {
            stack[top++] = (QzPoint){ p.x + 1, p.y };
            stack[top++] = (QzPoint){ p.x - 1, p.y };
            stack[top++] = (QzPoint){ p.x, p.y + 1 };
            stack[top++] = (QzPoint){ p.x, p.y - 1 };
        }
    }
    glFlush();
}


void quiz_init(void) {
    if (!qz_rand_seeded) {
        srand((unsigned)time(NULL));
        qz_rand_seeded = 1;
    }
    build_order();
    q_cursor        = 0;
    score           = 0;
    answered        = 0;
    selected_choice = 0;
}

static void quiz_start(void) {
    quiz_difficulty = (QuizDifficulty)diff_cursor;
    build_order();
    q_cursor        = 0;
    score           = 0;
    answered        = 0;
    selected_choice = 0;
    quiz_state      = QUIZ_QUESTION;

    /* Camera: orbit toward the relevant planet but do NOT focus/enlarge it */
    quiz_planet_focus = current_q()->planet_idx;
    focused_planet    = -1;   /* never enlarge planet during quiz */
    if (quiz_planet_focus >= 0) {
        cam_distance  = 8.0f;
        cam_elevation = 25.0f;
    }
}

static void quiz_stop(void) {
    quiz_state        = QUIZ_OFF;
    quiz_planet_focus = -1;
    focused_planet    = -1;
    cam_distance      = 22.0f;
    cam_elevation     = 25.0f;
}

/* Called from input.c keyboard handler whenever quiz_state != QUIZ_OFF */
void quiz_key(unsigned char k) {

    /* ── DIFFICULTY SELECT SCREEN ─────────────────────────────── */
    if (quiz_state == QUIZ_SELECT) {
        switch (k) {
            case 'w': case 'W':
                diff_cursor = (diff_cursor + 2) % 3; break;   /* up */
            case 's': case 'S':
                diff_cursor = (diff_cursor + 1) % 3; break;   /* down */
            case '1': diff_cursor = 0; break;
            case '2': diff_cursor = 1; break;
            case '3': diff_cursor = 2; break;
            case '\r': case ' ':
                quiz_start(); break;
            case 27:
                quiz_state = QUIZ_OFF; break;
        }
        return;
    }

    /* ── SUMMARY SCREEN ───────────────────────────────────────── */
    if (quiz_state == QUIZ_SUMMARY) {
        if (k == 'q' || k == 'Q' || k == 27 || k == '\r') quiz_stop();
        return;
    }

    /* ── CORRECT / WRONG FLASH ────────────────────────────────── */
    if (quiz_state == QUIZ_CORRECT || quiz_state == QUIZ_WRONG) {
        answered++;
        if (answered >= QZ_QUIZ_LENGTH) {
            quiz_state = QUIZ_SUMMARY;
        } else {
            q_cursor++;
            selected_choice   = 0;
            quiz_state        = QUIZ_QUESTION;
            /* Update camera planet but never enlarge */
            quiz_planet_focus = current_q()->planet_idx;
            focused_planet    = -1;
            if (quiz_planet_focus >= 0) {
                cam_distance  = 8.0f;
                cam_elevation = 25.0f;
            } else {
                cam_distance  = 22.0f;
            }
        }
        return;
    }

    /* ── QUESTION ─────────────────────────────────────────────── */
    switch (k) {
        case '1': selected_choice = 0; break;
        case '2': selected_choice = 1; break;
        case '3': selected_choice = 2; break;
        case '4': selected_choice = 3; break;
        case 'w': case 'W':
            selected_choice = (selected_choice + 3) % QZ_MAX_CHOICES; break;
        case 's': case 'S':
            selected_choice = (selected_choice + 1) % QZ_MAX_CHOICES; break;
        case '\r': case ' ': {
            last_choice = selected_choice;
            if (selected_choice == current_q()->correct) {
                score++;
                quiz_state = QUIZ_CORRECT;
            } else {
                quiz_state = QUIZ_WRONG;
            }
            break;
        }
        case 27:
            quiz_stop();
            break;
    }
}

/* ── Draw difficulty select screen ─────────────────────────────── */
static void draw_select_screen(float px, float py, float panel_w, float panel_h) {
    const char *titles[3] = { "1. EASY",   "2. MEDIUM",  "3. HARD" };
    const char *descs[3]  = {
        "Basic facts about each planet - great for beginners!",
        "Moons, storms, orbital data - test your knowledge.",
        "Deep science, missions, rare facts - experts only!"
    };

    qz_text(px + panel_w*0.5f - 80, py + panel_h - 55,
            "SELECT DIFFICULTY", GLUT_BITMAP_HELVETICA_18);
    qz_text(px + panel_w*0.5f - 150, py + panel_h - 77,
            "W/S or 1-3 to choose   ENTER to start   ESC to cancel",
            GLUT_BITMAP_HELVETICA_12);

    float bw = panel_w - 60.0f;
    float bh = 64.0f;
    float bx = px + 30.0f;
    float by = py + panel_h - 160.0f;

    for (int i = 0; i < 3; i++) {
        float cy = by - i * (bh + 12.0f);
        int sel = (diff_cursor == i);

        qz_outline_rect_dda(bx, cy, bw, bh);

        /* Selection indicator: small square, boundary-filled when chosen */
        float ix = bx + 8.0f, iy = cy + bh - 26.0f, isz = 14.0f;
        qz_outline_rect_dda(ix, iy, isz, isz);
        if (sel) {
            glFlush();
            int cx = (int)(ix + isz * 0.5f);
            int cyc = (int)(iy + isz * 0.5f);
            qz_boundary_fill(cx, cyc,
                             (int)ix + 1, (int)iy + 1,
                             (int)(ix + isz) - 1, (int)(iy + isz) - 1);
        }

        qz_text(bx+30, cy+bh-20, titles[i], GLUT_BITMAP_HELVETICA_18);
        qz_text(bx+30, cy+bh-40, descs[i], GLUT_BITMAP_HELVETICA_12);
    }

    qz_text(px+20, py+18, "Press ENTER or SPACE to start with highlighted difficulty",
            GLUT_BITMAP_HELVETICA_12);
}

/* ── Main draw — called from hud_draw() while already in 2D mode ── */
void quiz_draw(void) {
    if (quiz_state == QUIZ_OFF) return;

    float pw = (float)win_w;
    float ph = (float)win_h;

    float panel_w = 640.0f;
    float panel_h = (quiz_state == QUIZ_SELECT)  ? 360.0f :
                     (quiz_state == QUIZ_SUMMARY) ? 320.0f : 400.0f;
    float px = (pw - panel_w) * 0.5f;
    float py = (ph - panel_h) * 0.5f;

    /* Dim background behind the panel */
    qz_fill(0, 0, pw, ph, 0.0f, 0.55f);

    /* Main panel background */
    qz_fill(px, py, panel_w, panel_h, 0.05f, 0.95f);

    /* Border drawn with the DDA line algorithm */
    qz_outline_rect_dda(px, py, panel_w, panel_h);

    /* Header bar / title */
    if (quiz_state == QUIZ_SELECT) {
        qz_text(px+12, py+panel_h-22, "SOLAR SYSTEM QUIZ", GLUT_BITMAP_HELVETICA_18);
    } else if (quiz_state == QUIZ_SUMMARY) {
        qz_text(px+12, py+panel_h-22, "QUIZ COMPLETE", GLUT_BITMAP_HELVETICA_18);
    } else {
        char header[80];
        const char *diff_name = (quiz_difficulty==DIFF_EASY) ? "EASY" :
                                 (quiz_difficulty==DIFF_MEDIUM) ? "MEDIUM" : "HARD";
        snprintf(header, sizeof(header),
                 "SOLAR SYSTEM QUIZ  |  %s  |  Q %d/%d  |  Score: %d",
                 diff_name, answered+1, QZ_QUIZ_LENGTH, score);
        qz_text(px+12, py+panel_h-22, header, GLUT_BITMAP_HELVETICA_18);
    }
    qz_text(px+panel_w-90, py+panel_h-22, "[ESC=exit]", GLUT_BITMAP_HELVETICA_12);

    /* ── SELECT SCREEN ────────────────────────────────────────── */
    if (quiz_state == QUIZ_SELECT) {
        draw_select_screen(px, py, panel_w, panel_h);
        return;
    }

    /* ── SUMMARY SCREEN ───────────────────────────────────────── */
    if (quiz_state == QUIZ_SUMMARY) {
        char s1[64];
        snprintf(s1, sizeof(s1), "You scored  %d  out of  %d", score, QZ_QUIZ_LENGTH);
        qz_text(px + (panel_w-280)*0.5f, py+panel_h-90, s1, GLUT_BITMAP_HELVETICA_18);

        const char *msg =
            (score == QZ_QUIZ_LENGTH)        ? "Outstanding! You know the solar system!" :
            (score >= QZ_QUIZ_LENGTH * 3/4)  ? "Good work! Keep exploring the planets."   :
            (score >= QZ_QUIZ_LENGTH / 2)    ? "Not bad. Review the planets and try again!" :
                                                "Keep studying - the universe awaits!";
        qz_text(px+20, py+panel_h-130, msg, GLUT_BITMAP_HELVETICA_18);

        qz_text(px+20, py+30, "Press ENTER or Q to exit quiz", GLUT_BITMAP_HELVETICA_12);
        return;
    }

    /* ── QUESTION + CHOICES ───────────────────────────────────── */
    const QuizQuestion *q = current_q();

    float qy = py + panel_h - 70;
    qz_text_wrap(px+16, qy, q->question, 18.0f, 56, GLUT_BITMAP_HELVETICA_18);

    float choice_h  = 44.0f;
    float choice_w  = panel_w - 32.0f;
    float choice_x  = px + 16.0f;
    float choice_y0 = py + panel_h - 145.0f;

    for (int i = 0; i < QZ_MAX_CHOICES; i++) {
        float cy = choice_y0 - i * (choice_h + 8.0f);

        int is_sel     = (selected_choice == i);
        int is_correct = (i == q->correct);
        int is_wrong   = (i == last_choice && !is_correct);

        /* Outline drawn with DDA: selection box, or after answering */
        if (quiz_state == QUIZ_CORRECT || quiz_state == QUIZ_WRONG) {
            qz_outline_rect_dda(choice_x, cy, choice_w, choice_h);

            /* Markers: midpoint circle for correct, midpoint ellipse for
               wrong, then filled solid via boundary fill */
            float mark_cx = choice_x + choice_w - 24.0f;
            float mark_cy = cy + choice_h * 0.5f;
            if (is_correct && quiz_state == QUIZ_CORRECT) {
                int rad = 16;
                qz_draw_correct_marker(mark_cx, mark_cy, rad);
                glFlush();
                qz_boundary_fill((int)mark_cx, (int)mark_cy,
                                 (int)mark_cx - rad, (int)mark_cy - rad,
                                 (int)mark_cx + rad, (int)mark_cy + rad);
            } else if (is_wrong) {
                int radX = 18, radY = 14;
                qz_draw_wrong_marker(mark_cx, mark_cy, radX, radY);
                glFlush();
                qz_boundary_fill((int)mark_cx, (int)mark_cy,
                                 (int)mark_cx - radX, (int)mark_cy - radY,
                                 (int)mark_cx + radX, (int)mark_cy + radY);
            }
        } else if (is_sel) {
            qz_outline_rect_dda(choice_x, cy, choice_w, choice_h);

            /* Selection indicator: small square, boundary-filled */
            float ix = choice_x + choice_w - 32.0f;
            float iy = cy + (choice_h - 14.0f) * 0.5f;
            float isz = 14.0f;
            qz_outline_rect_dda(ix, iy, isz, isz);
            glFlush();
            qz_boundary_fill((int)(ix + isz*0.5f), (int)(iy + isz*0.5f),
                             (int)ix + 1, (int)iy + 1,
                             (int)(ix + isz) - 1, (int)(iy + isz) - 1);
        }

        char label[8];
        snprintf(label, sizeof(label), "%d.", i + 1);
        qz_text(choice_x+8,  cy+16, label, GLUT_BITMAP_HELVETICA_18);
        qz_text(choice_x+36, cy+16, q->choices[i], GLUT_BITMAP_HELVETICA_18);
    }

    /* Result text / footer */
    if (quiz_state == QUIZ_CORRECT || quiz_state == QUIZ_WRONG) {
        int ok = (quiz_state == QUIZ_CORRECT);
        float bx = px+16, by = py+14;

        qz_text(bx, by+36, ok ? "CORRECT!" : "WRONG!", GLUT_BITMAP_HELVETICA_18);
        qz_text(bx, by+16, q->fun_fact, GLUT_BITMAP_HELVETICA_12);
        qz_text(bx + panel_w - 200, by+16, "Press any key to continue", GLUT_BITMAP_HELVETICA_12);
    } else {
        qz_text(px+16, py+10,
                "W/S or 1-4 to select   ENTER/SPACE to answer   ESC to exit",
                GLUT_BITMAP_HELVETICA_12);
    }
}
