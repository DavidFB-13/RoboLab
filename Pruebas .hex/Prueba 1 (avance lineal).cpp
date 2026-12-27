// Maqueen Lite V4.2 + micro:bit V2 / CODAL. Probar con ruedas elevadas.
// A baja, B sube, A+B y soltar inicia. Cualquier boton interrumpe.
#include "MicroBit.h"
MicroBit uBit;
constexpr int direccion = 0x10 << 1;
constexpr int niveles[] = {50,60,70,80,90,100,110,120,130,140,150,160,170,180,190,200,210,220,230,240,250,255};
constexpr int ultimo = sizeof(niveles)/sizeof(niveles[0])-1;

int botones() {
    return (uBit.buttonA.isPressed()?1:0) | (uBit.buttonB.isPressed()?2:0);
}
void esperarSoltar() {
    do { while (botones()) uBit.sleep(10); uBit.sleep(40); } while (botones());
}
bool motor(uint8_t reg, uint8_t pwm) {
    uint8_t datos[] = {reg, 0, pwm};
    return uBit.i2c.write(direccion, datos, 3) == 0;
}
bool parar() {
    for (int i=0; i<3; ++i) {
        bool izq = motor(0,0);
        bool der = motor(2,0);
        if (izq && der) return true;
        uBit.sleep(10);
    }
    return false;
}
void fallo() {
    uBit.display.print("E");
    for (;;) { parar(); uBit.sleep(150); }
}
void prueba(int pwm) {
    if (!motor(0, pwm) || !motor(2, pwm - 5)) { parar(); fallo(); }
    for (int i=0; i<200 && !botones(); ++i) uBit.sleep(10);
    if (!parar()) fallo();
    esperarSoltar();
}
int main() {
    uBit.init();
    uBit.sleep(300);

    if (!parar()) fallo();

    while (true) {
        int izq = uBit.io.P13.getDigitalValue();
        int der = uBit.io.P14.getDigitalValue();

        if (izq == 0 && der == 0)
            uBit.display.print("2");
        else if (izq == 0)
            uBit.display.print("I");
        else if (der == 0)
            uBit.display.print("D");
        else
            uBit.display.print("0");

        uBit.sleep(30);
    }
}
