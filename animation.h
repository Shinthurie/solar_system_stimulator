#ifndef ANIMATION_H
#define ANIMATION_H
extern float sim_speed;   
extern int   is_paused;   

void  animation_init(void);
void  animation_speed_up(void);
void  animation_slow_down(void);
void  animation_toggle_pause(void);
float animation_get_speed(void);
float animation_get_elapsed_days(void);
void  animation_reset(void);

#endif
