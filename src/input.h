#ifndef INPUT_H
#define CONTROL_LEFT          1 << 0
#define CONTROL_RIGHT         1 << 1
#define CONTROL_UP            1 << 2
#define CONTROL_DOWN          1 << 3
#define CONTROL_JUMP          1 << 4
#define CONTROL_SPRINT        1 << 5
#define CONTROL_ATTACK_MELEE  1 << 6
#define CONTROL_ATTACK_RANGED 1 << 7

void input_init(void);
unsigned char input_collect(void);
#define INPUT_H
#else
#warning "Multiple inclusions of \"input.h\""
#endif
