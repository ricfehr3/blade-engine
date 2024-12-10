#ifndef _BLADE_H_
#define _BLADE_H_

void bl_init(void);
void bl_run(void);

// MUST BE OVERRIDDEN
void bl_user_game_update(void);

#endif // _BLADE_H_
