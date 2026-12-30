// RoboLab | Maqueen Lite V4.2 + micro:bit V2 (CODAL)
// A/B cortos: -/+ 5 ms. Mantener A o B para elegir izquierda o derecha.
// A+B breve: un giro. Mantener A+B hasta ver T: diez giros.
// Soltar para iniciar. Cualquier boton durante la prueba cancela.
// Primero calibrar en suelo despejado. El giro es por tiempo, sin giroscopio.
#include "MicroBit.h"
MicroBit uBit;

constexpr int PASO = 5;
int tiempos[2] = {180, 180}; // I, D. Estimaciones iniciales en ms.
int lado = 1;

int botones() {
    return (uBit.buttonA.isPressed() ? 1 : 0) |
           (uBit.buttonB.isPressed() ? 2 : 0);
}

void soltar() {
    do {
        while (botones()) uBit.sleep(10);
        uBit.sleep(40);
    } while (botones());
}

bool motor(uint8_t registro, uint8_t sentido, uint8_t pwm) {
    uint8_t datos[] = {registro, sentido, pwm};
    return uBit.i2c.write(0x10 << 1, datos, 3) == 0;
}

void parar(bool error = false) {
    for (int intento = 0; ; ++intento) {
        bool izq = motor(0, 0, 0);
        bool der = motor(2, 0, 0);
        if (izq && der && !error) return;
        if (intento >= 2 || error) {
            uBit.display.print("E");
            while (true) {
                motor(0, 0, 0);
                motor(2, 0, 0);
                uBit.sleep(50);
            }
        }
        uBit.sleep(5);
    }
}

bool esperar(int ms) {
    for (int t = 0; t < ms; t += PASO) {
        if (botones()) return false;
        uBit.sleep(PASO);
    }
    return !botones();
}

bool serie(int n) {
    if (!esperar(500)) return false;
    for (int i = 0; i < n; ++i) {
        if (botones()) return false;
        // Derecha: izquierda hacia delante, derecha hacia atras.
        if (!motor(0, 1 - lado, 100) || !motor(2, lado, 95))
            parar(true);
        bool completo = esperar(tiempos[lado]);
        parar();
        if (!completo) return false;
        if (i + 1 < n && !esperar(1000)) return false;
    }
    return true;
}

void mostrar() {
    uBit.display.scroll(ManagedString(tiempos[lado]), 75);
    soltar();
    uBit.display.print(lado ? "D" : "I");
}

int main() {
    uBit.init();
    uBit.sleep(300);
    parar();
    mostrar();
    while (true) {
        while (!botones()) uBit.sleep(10);
        uBit.sleep(25);
        int tecla = botones();
        if (!tecla) continue;
        int t = 0;
        while (botones()) {
            int actual = botones();
            if (actual == 3 && tecla != 3) {
                tecla = 3;
                t = 0;
            }
            if (actual == tecla && t < 1000) {
                t += 10;
                if (t == 1000)
                    uBit.display.print(tecla == 3 ? "T" : (tecla == 1 ? "I" : "D"));
            }
            uBit.sleep(10);
        }
        soltar();
        if (tecla == 3) {
            bool ok = serie(t >= 1000 ? 10 : 1);
            uBit.display.print(ok ? "C" : "X");
            soltar();
            uBit.sleep(600);
        } else if (t >= 1000) {
            lado = tecla == 1 ? 0 : 1;
        } else {
            int nuevo = tiempos[lado] + (tecla == 1 ? -PASO : PASO);
            if (nuevo >= 50 && nuevo <= 500) tiempos[lado] = nuevo;
        }
        mostrar();
    }
}
