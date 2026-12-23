#include "rotaryencoder.h"

// ESP8266 and ESP32 need interrupt code to be in RAM
#if defined(ESP8266) || defined(ESP32)
#define ENCODER_ISR IRAM_ATTR
#else
#define ENCODER_ISR
#endif

// Not every Arduino board package defines this
#ifndef NOT_AN_INTERRUPT
#define NOT_AN_INTERRUPT -1
#endif

rotaryencoder *rotaryencoder::encoders[MAX_ENCODERS] = {};

void ENCODER_ISR rotaryencoder::isr0() { encoders[0]->readEncoderStatus(); }
void ENCODER_ISR rotaryencoder::isr1() { encoders[1]->readEncoderStatus(); }
void ENCODER_ISR rotaryencoder::isr2() { encoders[2]->readEncoderStatus(); }
void ENCODER_ISR rotaryencoder::isr3() { encoders[3]->readEncoderStatus(); }

rotaryencoder::rotaryencoder(byte ROTARY_ENC_PIN_A, byte ROTARY_ENC_PIN_B)
{
    this->ROTARY_ENC_PIN_A = ROTARY_ENC_PIN_A;
    this->ROTARY_ENC_PIN_B = ROTARY_ENC_PIN_B;

    encoderStatus = NO_CHANGE;
    index = 4;
    lastState = 3;
    count = 0;
}

bool rotaryencoder::init()
{
    static void (*const isrs[MAX_ENCODERS])() = {isr0, isr1, isr2, isr3};

    if (digitalPinToInterrupt(ROTARY_ENC_PIN_A) == NOT_AN_INTERRUPT ||
        digitalPinToInterrupt(ROTARY_ENC_PIN_B) == NOT_AN_INTERRUPT)
    {
        return false;
    }

    // Take the first free slot, or keep ours if init() is called again
    byte slot = 0;
    while (slot < MAX_ENCODERS && encoders[slot] != nullptr && encoders[slot] != this)
    {
        slot++;
    }
    if (slot == MAX_ENCODERS)
    {
        return false;
    }
    encoders[slot] = this;

    pinMode(ROTARY_ENC_PIN_A, INPUT_PULLUP);
    pinMode(ROTARY_ENC_PIN_B, INPUT_PULLUP);

    attachInterrupt(digitalPinToInterrupt(ROTARY_ENC_PIN_A), isrs[slot], CHANGE);
    attachInterrupt(digitalPinToInterrupt(ROTARY_ENC_PIN_B), isrs[slot], CHANGE);
    return true;
}

// Runs inside the interrupt every time pin A or pin B changes
void ENCODER_ISR rotaryencoder::readEncoderStatus()
{
    byte A_Output = digitalRead(ROTARY_ENC_PIN_A);
    byte B_Output = digitalRead(ROTARY_ENC_PIN_B);
    byte currentState = (2 * A_Output) + B_Output;

    if (currentState == lastState)
    {
        return;
    }
    lastState = currentState;

    if (currentState == aState[index + 1])
    {
        index = index + 1;
        if (index == 8)
        {
            count = count + 1;
            encoderStatus = TURN_CW;
        }
    }
    else if (currentState == aState[index - 1])
    {
        index = index - 1;
        if (index == 0)
        {
            count = count - 1;
            encoderStatus = TURN_CCW;
        }
    }

    // State 3 is the resting position between clicks, so always start the
    // next click from the middle, even if a step was missed.
    if (currentState == 3)
    {
        index = 4;
    }
}

int rotaryencoder::counter()
{
    // An int takes two reads on 8-bit boards, so stop the interrupt from
    // changing it halfway through.
    noInterrupts();
    int tempCount = count;
    interrupts();
    return tempCount;
}

byte rotaryencoder::direction()
{
    noInterrupts();
    byte tempStatus = encoderStatus;
    encoderStatus = NO_CHANGE;
    interrupts();
    return tempStatus;
}
