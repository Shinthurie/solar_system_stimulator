/* ═══════════════════════════════════════════════════════════════════
   quiz.cpp  —  Educational Quiz Mode  |  Solar System Explorer
   ─────────────────────────────────────────────────────────────────
   TOPICS COVERED:
   [1] 2D HUD Overlay       — glOrtho + GL_QUADS for panels
   [2] State Machine        — QUIZ_OFF / QUIZ_SELECT / QUESTION / CORRECT / WRONG / SUMMARY
   [3] Camera Integration   — orbits camera around relevant planet
   [4] Randomised Questions — Fisher-Yates shuffle on question indices
   [5] Score Tracking       — correct / total counters + star rating
   ═══════════════════════════════════════════════════════════════════ */

#include <GL/glut.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>
#include "quiz.h"
#include "scene.h"
#include "hud.h"
#include "input.h"

/* ── Constants ──────────────────────────────────────────────────── */
#define MAX_CHOICES   4
#define TOTAL_Q      50
#define QUIZ_LENGTH  10
#define FLASH_TIME   1.8f

/* ── Question data ──────────────────────────────────────────────── */
typedef struct {
    const char *question;
    const char *choices[MAX_CHOICES];
    int         correct;
    int         planet_idx;
    const char *fun_fact;
    int         difficulty;   /* 0=easy 1=medium 2=hard */
} Question;

static const Question question_pool[TOTAL_Q] = {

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
int quiz_state        = QUIZ_OFF;
int quiz_planet_focus = -1;

static int   q_order[TOTAL_Q];
static int   q_cursor       = 0;
static int   score          = 0;
static int   answered       = 0;
static int   last_choice    = -1;
static float flash_timer    = 0.0f;
static int   selected_choice = 0;

/* difficulty selection cursor on the select screen */
static int   diff_cursor    = 0;   /* 0=Easy 1=Medium 2=Hard */

QuizDifficulty quiz_difficulty = DIFF_EASY;

/* ── Internal helpers ───────────────────────────────────────────── */
static void build_order(void) {
    /* Build filtered pool matching current difficulty */
    int filtered[TOTAL_Q], fc = 0;
    for (int i = 0; i < TOTAL_Q; i++)
        if (question_pool[i].difficulty == (int)quiz_difficulty)
            filtered[fc++] = i;

    /* Fallback: use all questions if none match */
    if (fc == 0) {
        for (int i = 0; i < TOTAL_Q; i++) filtered[fc++] = i;
    }

    /* Fisher-Yates shuffle */
    for (int i = fc - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        int tmp = filtered[i]; filtered[i] = filtered[j]; filtered[j] = tmp;
    }

    int take = (fc < QUIZ_LENGTH) ? fc : QUIZ_LENGTH;
    for (int i = 0; i < take; i++) q_order[i] = filtered[i];
}

static const Question *current_q(void) {
    return &question_pool[q_order[q_cursor % QUIZ_LENGTH]];
}

/* ── 2D drawing helpers ─────────────────────────────────────────── */
static void qfill(float x, float y, float w, float h,
                   float r, float g, float b, float a) {
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glColor4f(r, g, b, a);
    glBegin(GL_QUADS);
        glVertex2f(x,   y);   glVertex2f(x+w, y);
        glVertex2f(x+w, y+h); glVertex2f(x,   y+h);
    glEnd();
    glDisable(GL_BLEND);
}

static void qoutline(float x, float y, float w, float h,
                      float r, float g, float b, float thick) {
    glLineWidth(thick);
    glColor3f(r, g, b);
    glBegin(GL_LINE_LOOP);
        glVertex2f(x,   y);   glVertex2f(x+w, y);
        glVertex2f(x+w, y+h); glVertex2f(x,   y+h);
    glEnd();
    glLineWidth(1.0f);
}

static void qtext(float x, float y, const char *s,
                   float r, float g, float b, void *font) {
    glColor3f(r, g, b);
    glRasterPos2f(x, y);
    for (const char *c = s; *c; c++)
        glutBitmapCharacter(font, *c);
}

static void qtext_wrap(float x, float y, const char *s,
                        float r, float g, float b, float line_h,
                        int max_w, void *font) {
    char line[128]; int li = 0;
    float cy = y;
    for (const char *p = s; ; p++) {
        if (*p == '\0' || li >= max_w) {
            if (li > 0) {
                line[li] = '\0';
                qtext(x, cy, line, r, g, b, font);
                cy -= line_h; li = 0;
            }
            if (*p == '\0') break;
        }
        line[li++] = *p;
    }
}

static void draw_stars_rating(float cx, float y, int n) {
    float star_w = 28.0f;
    float sx = cx - (3 * star_w * 0.5f);
    for (int i = 0; i < 3; i++) {
        float x = sx + i * star_w;
        int filled = (i < n);
        qfill(x, y, 22, 22,
              filled ? 1.0f : 0.2f,
              filled ? 0.85f: 0.2f,
              filled ? 0.0f : 0.2f, 0.95f);
        qoutline(x, y, 22, 22, 1.0f, 0.85f, 0.0f, 1.5f);
        qtext(x+5, y+5, filled ? "*" : ".", 0,0,0,
              GLUT_BITMAP_HELVETICA_18);
    }
}

/* ── Public API ─────────────────────────────────────────────────── */

void quiz_init(void) {
    srand((unsigned)time(NULL));
    build_order();
    q_cursor        = 0;
    score           = 0;
    answered        = 0;
    selected_choice = 0;
    flash_timer     = 0.0f;
}

void quiz_start(void) {
    quiz_difficulty = (QuizDifficulty)diff_cursor;
    build_order();
    q_cursor        = 0;
    score           = 0;
    answered        = 0;
    selected_choice = 0;
    flash_timer     = 0.0f;
    quiz_state      = QUIZ_QUESTION;

    /* Camera: orbit around the relevant planet but do NOT focus/enlarge it */
    quiz_planet_focus = current_q()->planet_idx;
    focused_planet    = -1;   /* never enlarge planet during quiz */
    if (quiz_planet_focus >= 0) {
        cam_distance  = 8.0f;
        cam_elevation = 25.0f;
    }
}

void quiz_stop(void) {
    quiz_state        = QUIZ_OFF;
    quiz_planet_focus = -1;
    focused_planet    = -1;
    cam_distance      = 22.0f;
    cam_elevation     = 25.0f;
}

/* Called from keyboard handler in input.cpp */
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
        if (answered >= QUIZ_LENGTH) {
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
            selected_choice = (selected_choice + 3) % MAX_CHOICES; break;
        case 's': case 'S':
            selected_choice = (selected_choice + 1) % MAX_CHOICES; break;
        case '\r': case ' ': {
            last_choice = selected_choice;
            if (selected_choice == current_q()->correct) {
                score++;
                quiz_state = QUIZ_CORRECT;
            } else {
                quiz_state = QUIZ_WRONG;
            }
            flash_timer = FLASH_TIME;
            break;
        }
        case 27:
            quiz_stop();
            break;
    }
}

/* ── Draw difficulty select screen ─────────────────────────────── */
static void draw_select_screen(float px, float py, float panel_w, float panel_h) {
    const char *titles[3]  = { "EASY",   "MEDIUM",  "HARD"   };
    const char *descs[3]   = {
        "Basic facts about each planet — great for beginners!",
        "Moons, storms, orbital data — test your knowledge.",
        "Deep science, missions, rare facts — experts only!"
    };
    float r[3] = { 0.20f, 1.00f, 0.95f };
    float g[3] = { 0.85f, 0.75f, 0.30f };
    float b[3] = { 0.30f, 0.10f, 0.10f };

   // Move title up
qtext(px + panel_w*0.5f - 130, py + panel_h - 55,
      "SELECT DIFFICULTY", 1.0f, 0.85f, 0.20f, GLUT_BITMAP_HELVETICA_18);
qtext(px + panel_w*0.5f - 150, py + panel_h - 77,
      "W/S or 1-3 to choose   ENTER to start   ESC to cancel",
      0.55f, 0.55f, 0.70f, GLUT_BITMAP_HELVETICA_12);


    float bw = panel_w - 60.0f;
    float bh = 64.0f;
    float bx = px + 30.0f;
    float by = py + panel_h - 160.0f;   

    for (int i = 0; i < 3; i++) {
        float cy = by - i * (bh + 12.0f);
        int sel = (diff_cursor == i);

        /* Background */
        qfill(bx, cy, bw, bh,
              sel ? r[i]*0.25f : 0.05f,
              sel ? g[i]*0.20f : 0.07f,
              sel ? b[i]*0.10f : 0.15f,
              sel ? 0.95f : 0.80f);

        /* Border */
        if (sel)
            qoutline(bx, cy, bw, bh, r[i], g[i], b[i], 2.5f);
        else
            qoutline(bx, cy, bw, bh, 0.25f, 0.30f, 0.45f, 1.0f);

        /* Number badge */
        char badge[4]; snprintf(badge, sizeof(badge), "%d", i+1);
        qfill(bx+8, cy+20, 26, 26, r[i]*0.3f, g[i]*0.3f, 0.20f, 0.95f);
        qtext(bx+13, cy+28, badge, 1.0f, 1.0f, 1.0f, GLUT_BITMAP_HELVETICA_18);

        /* Title */
        qtext(bx+46, cy+bh-20, titles[i], r[i], g[i], b[i], GLUT_BITMAP_HELVETICA_18);

        /* Description */
        qtext(bx+46, cy+bh-40, descs[i], 0.75f, 0.75f, 0.80f, GLUT_BITMAP_HELVETICA_12);

        /* Selected arrow */
        if (sel)
            qtext(bx+bw-30, cy+bh-22, "<<", r[i], g[i], b[i], GLUT_BITMAP_HELVETICA_18);
    }

    qtext(px+20, py+18, "Press ENTER or SPACE to start with highlighted difficulty",
          0.50f, 0.55f, 0.70f, GLUT_BITMAP_HELVETICA_12);
}

/* ── Main draw — called from hud_draw() while already in 2D mode ── */
void quiz_draw(void) {
    if (quiz_state == QUIZ_OFF) return;

    float pw = (float)win_w;
    float ph = (float)win_h;

    float panel_w = 640.0f;
    float panel_h = (quiz_state == QUIZ_SELECT)  ? 360.0f :
                    (quiz_state == QUIZ_SUMMARY)  ? 320.0f : 400.0f;
    float px = (pw - panel_w) * 0.5f;
    float py = (ph - panel_h) * 0.5f;

    /* Full-screen dim */
    qfill(0, 0, pw, ph, 0.0f, 0.0f, 0.08f, 0.55f);

    /* Main panel */
    qfill(px, py, panel_w, panel_h, 0.03f, 0.05f, 0.15f, 0.97f);

    /* Border colour by state */
    if      (quiz_state == QUIZ_SELECT)  qoutline(px,py,panel_w,panel_h, 0.30f,0.70f,1.00f, 2.5f);
    else if (quiz_state == QUIZ_CORRECT) qoutline(px,py,panel_w,panel_h, 0.10f,0.95f,0.40f, 2.5f);
    else if (quiz_state == QUIZ_WRONG)   qoutline(px,py,panel_w,panel_h, 0.95f,0.20f,0.20f, 2.5f);
    else if (quiz_state == QUIZ_SUMMARY) qoutline(px,py,panel_w,panel_h, 1.00f,0.85f,0.00f, 2.5f);
    else                                  qoutline(px,py,panel_w,panel_h, 0.20f,0.50f,1.00f, 2.5f);

    /* Header bar */
    qfill(px, py+panel_h-36, panel_w, 36, 0.08f,0.12f,0.30f, 1.0f);

    /* Header text */
    if (quiz_state == QUIZ_SELECT) {
        qtext(px+12, py+panel_h-22, "SOLAR SYSTEM QUIZ",
              0.90f,0.85f,1.0f, GLUT_BITMAP_HELVETICA_18);
    } else if (quiz_state == QUIZ_SUMMARY) {
        qtext(px+12, py+panel_h-22, "QUIZ COMPLETE",
              0.90f,0.85f,1.0f, GLUT_BITMAP_HELVETICA_18);
    } else {
        char header[80];
        const char *diff_name = (quiz_difficulty==DIFF_EASY) ? "EASY" :
                                (quiz_difficulty==DIFF_MEDIUM) ? "MEDIUM" : "HARD";
        snprintf(header, sizeof(header),
                 "SOLAR SYSTEM QUIZ  |  %s  |  Q %d/%d  |  Score: %d",
                 diff_name, answered+1, QUIZ_LENGTH, score);
        qtext(px+12, py+panel_h-22, header, 0.90f,0.85f,1.0f, GLUT_BITMAP_HELVETICA_18);
    }
    qtext(px+panel_w-90, py+panel_h-22, "[ESC=exit]",
          0.45f,0.45f,0.65f, GLUT_BITMAP_HELVETICA_12);

    /* ── SELECT SCREEN ────────────────────────────────────────── */
    if (quiz_state == QUIZ_SELECT) {
        draw_select_screen(px, py, panel_w, panel_h);
        return;
    }

    /* ── SUMMARY SCREEN ───────────────────────────────────────── */
    if (quiz_state == QUIZ_SUMMARY) {
        char s1[64], s2[64];
        snprintf(s1, sizeof(s1), "You scored  %d  out of  %d", score, QUIZ_LENGTH);
        qtext(px + (panel_w-280)*0.5f, py+panel_h-90,
              s1, 1.0f,0.9f,0.3f, GLUT_BITMAP_HELVETICA_18);

        int stars = (score >= 9) ? 3 : (score >= 6) ? 2 : (score >= 3) ? 1 : 0;
        draw_stars_rating(px + panel_w*0.5f, py + panel_h - 160, stars);

        const char *msg =
            (stars == 3) ? "Outstanding! You know the solar system!" :
            (stars == 2) ? "Good work! Keep exploring the planets."   :
            (stars == 1) ? "Not bad. Review the planets and try again!" :
                           "Keep studying - the universe awaits!";
        qtext(px+20, py+panel_h-200, msg, 0.75f,0.85f,0.95f, GLUT_BITMAP_HELVETICA_18);

        snprintf(s2, sizeof(s2), "Press ENTER or Q to exit quiz");
        qtext(px+20, py+30, s2, 0.50f,0.55f,0.65f, GLUT_BITMAP_HELVETICA_12);
        return;
    }

    /* ── QUESTION + CHOICES ───────────────────────────────────── */
    const Question *q = current_q();

    float qy = py + panel_h - 70;
    qtext_wrap(px+16, qy, q->question,
               1.0f, 0.95f, 0.70f, 18.0f, 56,
               GLUT_BITMAP_HELVETICA_18);

    float choice_h  = 44.0f;
    float choice_w  = panel_w - 32.0f;
    float choice_x  = px + 16.0f;
    float choice_y0 = py + panel_h - 145.0f;

    for (int i = 0; i < MAX_CHOICES; i++) {
        float cy = choice_y0 - i * (choice_h + 8.0f);

        int is_sel     = (selected_choice == i);
        int is_correct = (i == q->correct);
        int is_wrong   = (i == last_choice && !is_correct);

        float br, bg, bb, ba;
        if (quiz_state == QUIZ_CORRECT || quiz_state == QUIZ_WRONG) {
            /* FIX: only highlight wrong answer red, correct answer green */
            /* do NOT highlight the correct answer when player got it wrong */
            if (is_wrong)       { br=0.40f; bg=0.05f; bb=0.05f; ba=0.92f; }
            else if (is_correct && quiz_state == QUIZ_CORRECT)
                                { br=0.05f; bg=0.35f; bb=0.10f; ba=0.92f; }
            else                { br=0.06f; bg=0.08f; bb=0.18f; ba=0.80f; }
        } else {
            if (is_sel)         { br=0.10f; bg=0.18f; bb=0.42f; ba=0.92f; }
            else                { br=0.06f; bg=0.08f; bb=0.18f; ba=0.80f; }
        }
        qfill(choice_x, cy, choice_w, choice_h, br, bg, bb, ba);

        /* Border: only outline wrong/correct when player got it RIGHT */
        if (quiz_state == QUIZ_CORRECT || quiz_state == QUIZ_WRONG) {
            if (is_wrong)
                qoutline(choice_x,cy,choice_w,choice_h, 0.95f,0.20f,0.20f, 2.0f);
            else if (is_correct && quiz_state == QUIZ_CORRECT)
                qoutline(choice_x,cy,choice_w,choice_h, 0.15f,0.95f,0.40f, 2.0f);
        } else if (is_sel) {
            qoutline(choice_x,cy,choice_w,choice_h, 0.30f,0.65f,1.00f, 2.0f);
        }

        char badge[4]; snprintf(badge, sizeof(badge), "%d", i+1);
        qfill(choice_x+6, cy+10, 24, 24, 0.15f,0.20f,0.45f, 0.95f);
        qtext(choice_x+11, cy+16, badge, 0.7f,0.8f,1.0f, GLUT_BITMAP_HELVETICA_18);
        qtext(choice_x+40, cy+16, q->choices[i], 0.90f,0.90f,0.90f, GLUT_BITMAP_HELVETICA_18);
    }

    /* Result flash */
    if (quiz_state == QUIZ_CORRECT || quiz_state == QUIZ_WRONG) {
        int ok = (quiz_state == QUIZ_CORRECT);
        float bx = px+16, by = py+14, bw = panel_w-32, bh = 56;
        qfill(bx, by, bw, bh,
              ok ? 0.05f : 0.45f,
              ok ? 0.45f : 0.05f,
              0.05f, 0.92f);
        qoutline(bx, by, bw, bh,
                 ok ? 0.15f : 0.95f,
                 ok ? 0.95f : 0.15f,
                 0.15f, 2.0f);
        qtext(bx+12, by+36,
              ok ? "CORRECT!" : "WRONG!",
              ok ? 0.2f : 1.0f,
              ok ? 1.0f : 0.3f,
              0.2f, GLUT_BITMAP_HELVETICA_18);
        qtext(bx+12, by+16, q->fun_fact,
              0.85f,0.85f,0.85f, GLUT_BITMAP_HELVETICA_12);
        qtext(bx+bw-160, by+16, "Press any key to continue",
              0.55f,0.55f,0.65f, GLUT_BITMAP_HELVETICA_12);
    } else {
        qtext(px+16, py+10,
              "W/S or 1-4 to select   ENTER/SPACE to answer   ESC to exit",
              0.45f,0.50f,0.65f, GLUT_BITMAP_HELVETICA_12);
    }
}