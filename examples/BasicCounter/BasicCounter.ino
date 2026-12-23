#include <rotaryencoder.h>

// Both pins must support interrupts. On an Uno or Nano these are 2 and 3.
const byte ROTARY_ENC_PIN_A = 3;
const byte ROTARY_ENC_PIN_B = 2;

rotaryencoder encoder(ROTARY_ENC_PIN_A, ROTARY_ENC_PIN_B);

void setup()
{
    Serial.begin(9600);
    if (!encoder.init())
    {
        Serial.println("These pins do not support interrupts");
    }
    Serial.println("Start Now!");
}

void loop()
{
    byte turn = encoder.direction();

    if (turn != rotaryencoder::NO_CHANGE)
    {
        Serial.print(turn == rotaryencoder::TURN_CW ? "CW  " : "CCW ");
        Serial.println(encoder.counter());
    }
}
