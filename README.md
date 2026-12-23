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

The encoder is read with interrupts, so clicks are caught even while your code is
busy. Both pins must support interrupts:

| Board | Interrupt pins |
| --- | --- |
| Uno, Nano | 2, 3 |
| Mega | 2, 3, 18, 19, 20, 21 |
| Leonardo, Micro | 0, 1, 2, 3, 7 |

Up to 4 encoders
can run at once if the board has enough interrupt pins. If the count goes the
wrong way, swap pin A and pin B.
