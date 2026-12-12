#ifndef HOME_CONTROL_H
#define HOME_CONTROL_H

#define CURTAIN_OPEN     0
#define CURTAIN_CLOSING  1
#define CURTAIN_CLOSED   2
#define CURTAIN_OPENING  3
#define KEY_EVENT_SET    1
#define KEY_EVENT_PLUS   2
#define KEY_EVENT_MINUS  4

extern int alarm_limit10;
extern int room_target10;
extern unsigned char setting_room;
extern unsigned char cooling, heating, lamp_on, curtain_state;

void control_init(void);
void control_key(unsigned char events);
void control_step(int room10, unsigned int light10,
                  unsigned char room_valid, unsigned char light_valid,
                  unsigned char heat_inhibit);
unsigned char control_outputs(void);

#endif
