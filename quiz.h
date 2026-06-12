#ifndef QUIZ_H
#define QUIZ_H

typedef enum {
    QUIZ_OFF,
    QUIZ_SELECT,    /* NEW: difficulty selection screen */
    QUIZ_QUESTION,
    QUIZ_CORRECT,
    QUIZ_WRONG,
    QUIZ_SUMMARY
} QuizState;

typedef enum {
    DIFF_EASY   = 0,
    DIFF_MEDIUM = 1,
    DIFF_HARD   = 2
} QuizDifficulty;

extern int            quiz_state;
extern int            quiz_planet_focus;
extern QuizDifficulty quiz_difficulty;

void quiz_init(void);
void quiz_start(void);
void quiz_stop(void);
void quiz_key(unsigned char k);
void quiz_draw(void);

#endif