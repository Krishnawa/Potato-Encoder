# Potato-Encoder

This is an Arduino based rotary encoder library.

## Install

Download this repository as a ZIP, then in the Arduino IDE choose
Sketch > Include Library > Add .ZIP Library.

## Use

```cpp
#include <rotaryencoder.h>

rotaryencoder encoder(3, 2); // pin A, pin B

void setup() {
  Serial.begin(9600);
  encoder.init();
}

void loop() {
  if (encoder.direction() != rotaryencoder::NO_CHANGE) {
    Serial.println(encoder.counter());
  }
}
```

- `init()` sets up the pins. It returns `false` if a pin does not support interrupts.
- `counter()` returns the position.
- `direction()` returns `TURN_CW`, `TURN_CCW` or `NO_CHANGE` for the latest click, then clears it.

Both pins must support interrupts (2 and 3 on an Uno or Nano). Up to 4 encoders
can run at once if the board has enough interrupt pins. If the count goes the
wrong way, swap pin A and pin B.
