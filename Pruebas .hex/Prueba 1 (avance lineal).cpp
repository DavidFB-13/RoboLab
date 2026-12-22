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
    if (!motor(0, pwm) || !motor(2, pwm - 5)) { { parar(); fallo(); }
    for (int i=0; i<200 && !botones(); ++i) uBit.sleep(10);
    if (!parar()) fallo();
    esperarSoltar();
}
int main() {
    uBit.init();
    uBit.sleep(300);
    if (!parar()) fallo();
    int indice=7; // 120
    for (;;) {
        uBit.display.scroll(ManagedString(niveles[indice]), 75);
        esperarSoltar();
        uBit.display.print("P");
        while (!botones()) uBit.sleep(10);
        uBit.sleep(50);
        int tecla = botones();
        for (int i=0; i<20 && tecla && tecla!=3; ++i) {
            uBit.sleep(10);
            int nuevo=botones();
            if (!nuevo) break;
            if (nuevo==3) tecla=3;
        }
        esperarSoltar();
        if (tecla==1 && indice>0) --indice;
        if (tecla==2 && indice<ultimo) ++indice;
        if (tecla==3) prueba(niveles[indice]);
    }
}
