#include "MicroBit.h"

MicroBit uBit;

int motor(int side, int speed) {
    uint8_t data[3] = {
        (uint8_t)side,
        0,
        (uint8_t)speed
    };

    return uBit.i2c.write(0x10 << 1, data, 3);
}

int main() {
    uBit.init();

    uBit.display.print("A");

    while (true) {

        if (uBit.buttonA.isPressed()) {

            int left = motor(0x00, 255);
            int right = motor(0x02, 255);

            if (left != 0 || right != 0) {
                motor(0x00, 0);
                motor(0x02, 0);
                uBit.display.print("E");
            } else {
                uBit.display.print("M");

                uBit.sleep(2000);

                motor(0x00, 0);
                motor(0x02, 0);

                uBit.display.print("S");
            }
        }

        uBit.sleep(100);
    }
}
