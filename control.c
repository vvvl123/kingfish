#include "control.h"

/* Temperatures: 0.1 C. One control step follows each 250 ms sample. */
int alarm_limit10, room_target10;
unsigned char setting_room;
unsigned char cooling, heating, lamp_on, curtain_state;
static unsigned char motor_ticks, dark_count, bright_count;

void control_init(void)
{
    alarm_limit10 = 450;
    room_target10 = 260;
    setting_room = 0;
    cooling = heating = lamp_on = 0;
    curtain_state = CURTAIN_CLOSED;
    motor_ticks = dark_count = bright_count = 0;
}

void control_key(unsigned char events)
{
    int delta;
    if (events & KEY_EVENT_SET) setting_room = !setting_room;
    /* Pressing plus and minus together has no effect. */
    delta = (events & KEY_EVENT_PLUS) ? 10 : 0;
    if (events & KEY_EVENT_MINUS) delta -= 10;
    if (setting_room) {
        room_target10 += delta;
        if (room_target10 < 160) room_target10 = 160;
        if (room_target10 > 320) room_target10 = 320;
    } else {
        alarm_limit10 += delta;
        if (alarm_limit10 < 200) alarm_limit10 = 200;
        if (alarm_limit10 > 800) alarm_limit10 = 800;
    }
}

void control_step(int room10, unsigned int light10,
                  unsigned char room_valid, unsigned char light_valid,
                  unsigned char heat_inhibit)
{
    /* 1 C start hysteresis; stop on reaching the selected target. */
    if (!room_valid) {
        cooling = heating = 0;
    } else if (cooling) {
        heating = 0;
        if (room10 <= room_target10) cooling = 0;
    } else if (heating) {
        cooling = 0;
        if (room10 >= room_target10 || heat_inhibit) heating = 0;
    } else if (room10 >= room_target10 + 10) {
        cooling = 1;
    } else if (room10 <= room_target10 - 10 && !heat_inhibit) {
        heating = 1;
    }
    if (heat_inhibit) heating = 0;

    /* RT2 room temperature controls the window; each stroke lasts 2 s. */
    if (motor_ticks) {
        if (--motor_ticks == 0)
            curtain_state = curtain_state == CURTAIN_OPENING ? CURTAIN_OPEN : CURTAIN_CLOSED;
    } else if (room_valid) {
        if (curtain_state == CURTAIN_CLOSED && room10 >= 280) {
            curtain_state = CURTAIN_OPENING;
            motor_ticks = 8;
        } else if (curtain_state == CURTAIN_OPEN && room10 <= 250) {
            curtain_state = CURTAIN_CLOSING;
            motor_ticks = 8;
        }
    }
    if (light_valid && light10 < 350) {
        bright_count = 0;
        if (dark_count < 12) ++dark_count;
        if (dark_count == 12) lamp_on = 1;
    } else if (light_valid && light10 > 700) {
        dark_count = 0;
        if (bright_count < 12) ++bright_count;
        if (bright_count == 12) lamp_on = 0;
    } else {
        dark_count = bright_count = 0;
    }
}

unsigned char control_outputs(void)
{
    unsigned char value;
    value = cooling ? 1 : 0;
    if (heating) value |= 2;
    if (lamp_on) value |= 4;
    if (curtain_state == CURTAIN_OPENING) value |= 8;
    if (curtain_state == CURTAIN_CLOSING) value |= 16;
    return value;
}
