#ifndef INPUT_H
#define INPUT_H
/* Member E — keyboard, mouse, camera */
extern float cam_azimuth, cam_elevation, cam_distance;
extern float solo_distance;
extern int   show_hud;
void  input_init(void);
void  input_apply_camera(void);
#endif
