/* ═══════════════════════════════════════════════════════════════════
   quiz.h  —  Quiz Module Interface  |  IN2601 Computer Graphics
   ─────────────────────────────────────────────────────────────────
   Declares everything main.c / hud.c / input.c reference:
     - quiz_state          : current quiz state machine value
     - QUIZ_*               : state constants
     - QuizDifficulty/DIFF_*: difficulty levels for the select screen
     - quiz_init()           : called once from main()
     - quiz_key(unsigned char): called from input.c when quiz is active
     - quiz_draw()           : called from hud_draw() (already in 2D mode)
   ═══════════════════════════════════════════════════════════════════ */
#ifndef QUIZ_H
#define QUIZ_H

#ifdef __cplusplus
extern "C" {
#endif

/* ── Quiz state machine values ──────────────────────────────────── */
enum {
    QUIZ_OFF = 0,
    QUIZ_SELECT,
    QUIZ_QUESTION,
    QUIZ_CORRECT,
    QUIZ_WRONG,
    QUIZ_SUMMARY
};

/* ── Difficulty levels ──────────────────────────────────────────── */
typedef enum {
    DIFF_EASY = 0,
    DIFF_MEDIUM,
    DIFF_HARD
} QuizDifficulty;

/* ── Public state ───────────────────────────────────────────────── */
extern int            quiz_state;        /* one of QUIZ_* above */
extern int            quiz_planet_focus; /* planet index quiz wants camera on, -1 = none */
extern QuizDifficulty quiz_difficulty;   /* currently selected difficulty */

/* ── Public API ─────────────────────────────────────────────────── */
void quiz_init(void);                 /* call once from main() */
void quiz_key(unsigned char k);       /* call from input.c keyboard handler */
void quiz_draw(void);                 /* call from hud_draw(), already in 2D mode */

#ifdef __cplusplus
}
#endif

#endif /* QUIZ_H */