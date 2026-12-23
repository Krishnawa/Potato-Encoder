#ifndef ROTARYENCODER_H
#define ROTARYENCODER_H
#include <Arduino.h>

class rotaryencoder
{
public:
    // Values returned by direction()
    enum : byte
    {
        TURN_CW = 0,
        TURN_CCW = 1,
        NO_CHANGE = 2
    };

    // How many encoders can be used at the same time
    static const byte MAX_ENCODERS = 4;

    rotaryencoder(byte ROTARY_ENC_PIN_A, byte ROTARY_ENC_PIN_B);

    // Call once from setup(). Returns false if either pin has no interrupt,
    // or if MAX_ENCODERS encoders are already running.
    bool init();

    // Position: +1 for every clockwise click, -1 for every counter-clockwise click.
    int counter();

    // Direction of the latest click since the last call, or NO_CHANGE.
    // Reading it clears it back to NO_CHANGE.
    byte direction();

private:
    byte ROTARY_ENC_PIN_A;
    byte ROTARY_ENC_PIN_B;

    // Gray code: only one pin changes at each step, so the order of the states
    // tells which way the knob is turning. State = (2 * A) + B.
    // Direction     <---- ccw ----  N  ---- cw ---->
    // Index         0  1  2  3      4      5  6  7  8
    byte aState[9] = {3, 2, 0, 1, 3, 2, 0, 1, 3};

    // Changed inside the interrupt, so they must be volatile
    volatile byte encoderStatus;
    volatile byte index;
    volatile byte lastState;
    volatile int count;

    void readEncoderStatus();

    // attachInterrupt() only accepts plain functions, so each running encoder
    // gets a static function that forwards to its object.
    static rotaryencoder *encoders[MAX_ENCODERS];
    static void isr0();
    static void isr1();
    static void isr2();
    static void isr3();
};

#endif
