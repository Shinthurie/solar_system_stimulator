#ifndef ANIMATION_H
#define ANIMATION_H

/* Member B — Animation timer, speed control, pause */
extern float sim_speed;   /* current speed multiplier */
extern int   is_paused;   /* 0=running, 1=paused */

void  animation_init(void);
void  animation_speed_up(void);
void  animation_slow_down(void);
void  animation_toggle_pause(void);
float animation_get_speed(void);
float animation_get_elapsed_days(void);
void  animation_reset(void);

#endif
