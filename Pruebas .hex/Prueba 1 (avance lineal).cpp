#include "MicroBit.h"

MicroBit uBit;

void motor(int side, int speed) {
    if (speed > 255) speed = 255;
    if (speed < -255) speed = -255;

    uint8_t data[3] = {
        (uint8_t)side,
        (uint8_t)(speed < 0 ? 1 : 0),
        (uint8_t)(speed < 0 ? -speed : speed)
    };

    uBit.i2c.write(0x10 << 1, data, 3);
}

void move(int left, int right) {
    motor(0x00, left);
    motor(0x02, right);
}

int main() {
    uBit.init();

    // Esperar 3 segundos
    uBit.sleep(3000);

    // Avanzar durante 2 segundos
    move(120, 120);
    uBit.sleep(2000);

    // Detener motores
    move(0, 0);

    while (true) {
        uBit.sleep(1000);
    }
}
