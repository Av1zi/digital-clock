#include <8051.h>
#include <stdint.h>

#define DEBOUNCE_MS 20
#define HOLD_MS 2000
#define TIMER0_RELOAD 6  /* 256 - 250 counts at 1 MHz */

enum segment {
    SEG_A = 1 << 0, SEG_B = 1 << 1, SEG_F = 1 << 2, SEG_G = 1 << 3,
    SEG_D = 1 << 4, SEG_E = 1 << 5, SEG_C = 1 << 6
};

/* P1 sinks segment current. P1.7 stays high. */
#define GLYPH(segments) (0xff ^ (segments))

static const __code uint8_t glyphs[] = {
    GLYPH(SEG_A | SEG_B | SEG_C | SEG_D | SEG_E | SEG_F),
    GLYPH(SEG_B | SEG_C),
    GLYPH(SEG_A | SEG_B | SEG_D | SEG_E | SEG_G),
    GLYPH(SEG_A | SEG_B | SEG_C | SEG_D | SEG_G),
    GLYPH(SEG_B | SEG_C | SEG_F | SEG_G),
    GLYPH(SEG_A | SEG_C | SEG_D | SEG_F | SEG_G),
    GLYPH(SEG_A | SEG_C | SEG_D | SEG_E | SEG_F | SEG_G),
    GLYPH(SEG_A | SEG_B | SEG_C),
    GLYPH(SEG_A | SEG_B | SEG_C | SEG_D | SEG_E | SEG_F | SEG_G),
    GLYPH(SEG_A | SEG_B | SEG_C | SEG_D | SEG_F | SEG_G)
};

/* One low output enables a PNP. Minutes units uses SEL5. */
static const __code uint8_t digit_select[] = {
    0xfe, 0xfd, 0xfb, 0xef, 0xf7, 0xdf
};

enum position { H10, H1, M10, M1, S10, S1, DIGITS };

static uint8_t digits[DIGITS];
static uint8_t scan_position;
static uint8_t quarter_ms;
static uint16_t milliseconds;
static uint8_t debounce;
static uint16_t held_ms;
static __bit button_down;
static __bit setting_hours;

static void advance_hour(void)
{
    if (++digits[H1] == 10) {
        digits[H1] = 0;
        ++digits[H10];
    }
    if (digits[H10] == 2 && digits[H1] == 4) {
        digits[H10] = 0;
        digits[H1] = 0;
    }
}

/* Returns true at the end of the hour. */
static uint8_t advance_minute(void)
{
    if (++digits[M1] != 10)
        return 0;
    digits[M1] = 0;
    if (++digits[M10] != 6)
        return 0;
    digits[M10] = 0;
    return 1;
}

static void tick_clock(void)
{
    if (++milliseconds != 1000)
        return;
    milliseconds = 0;
    if (++digits[S1] != 10)
        return;
    digits[S1] = 0;
    if (++digits[S10] != 6)
        return;
    digits[S10] = 0;
    if (advance_minute())
        advance_hour();
}

static void read_button(void)
{
    const uint8_t pressed = !P3_7;

    if (pressed != button_down) {
        if (++debounce == DEBOUNCE_MS) {
            debounce = 0;
            button_down = pressed;
            if (button_down) {
                held_ms = 0;
            } else if (held_ms < HOLD_MS) {
                if (setting_hours) {
                    advance_hour();
                } else {
                    advance_minute();
                    digits[S10] = 0;
                    digits[S1] = 0;
                    milliseconds = 0;
                }
            }
            return;
        }
    } else {
        debounce = 0;
    }

    if (button_down && held_ms < HOLD_MS && ++held_ms == HOLD_MS)
        setting_hours = !setting_hours;
}

void timer0_isr(void) __interrupt(1) __using(1)
{
    if (++quarter_ms != 4)
        return;
    quarter_ms = 0;

    P3 = 0xff;  /* Disable every digit before changing segments. */
    if (!setting_hours || scan_position >= M10 || milliseconds < 500) {
        P1 = glyphs[digits[scan_position]];
        P3 = digit_select[scan_position];  /* P3.7 remains an input. */
    } else {
        P1 = 0xff;
    }
    if (++scan_position == DIGITS)
        scan_position = 0;

    tick_clock();
    read_button();
}

void main(void)
{
    P3 = 0xff;
    P1 = 0xff;
    TMOD = 0x02;  /* Timer 0, 8-bit auto-reload, using the 12 MHz crystal. */
    TH0 = TIMER0_RELOAD;
    TL0 = TIMER0_RELOAD;
    ET0 = 1;
    EA = 1;
    TR0 = 1;

    for (;;) {
        /* The timer interrupt handles timekeeping, scanning, and the button. */
    }
}
