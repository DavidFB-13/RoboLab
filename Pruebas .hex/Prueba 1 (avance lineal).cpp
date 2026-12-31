// RoboLab | Maqueen Lite V4.2 + micro:bit V2 (CODAL)
// A/B cortos: -/+ 1 ms. Mantener A o B para elegir izquierda o derecha.
// A+B breve: un giro. Mantener A+B hasta ver 4: cuatro giros.
// Soltar para iniciar. Cualquier boton durante la prueba cancela.
// Primero calibrar en suelo despejado. El giro es por tiempo, sin giroscopio.
#include "MicroBit.h"
#include "Timer.h"
MicroBit uBit;

constexpr int PASO = 1;
int tiempos[2] = {118, 195}; // I, D. Tiempo inicial por giro en ms.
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

// Restar en unsigned permite que el contador cruce el limite de 32 bits.
uint32_t ahoraUs() {
    return static_cast<uint32_t>(codal::system_timer_current_time_us());
}

bool esperar(int ms, bool enGiro = false) {
    const uint32_t inicio = ahoraUs();
    const uint32_t duracion = static_cast<uint32_t>(ms) * 1000u;
    while (true) {
        if (botones()) return false;
        const uint32_t transcurrido = ahoraUs() - inicio;
        if (transcurrido >= duracion) return true;
        // Ceder al planificador salvo al final del pulso de los motores.
        if (!enGiro || duracion - transcurrido > 10000u)
            uBit.sleep(5);
    }
}

bool serie(int n) {
    if (!esperar(500)) return false;
    for (int i = 0; i < n; ++i) {
        if (botones()) return false;
        // Derecha: izquierda hacia delante, derecha hacia atras.
        if (!motor(0, 1 - lado, 100) || !motor(2, lado, 95))
            parar(true);
        bool completo = esperar(tiempos[lado], true);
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
        uint32_t inicio = ahoraUs();
        bool larga = false;
        while (botones()) {
            int actual = botones();
            if (actual == 3 && tecla != 3) {
                tecla = 3;
                inicio = ahoraUs();
                larga = false;
            }
            if (actual == tecla && !larga && ahoraUs() - inicio >= 1000000u) {
                larga = true;
                uBit.display.print(tecla == 3 ? "4" : (tecla == 1 ? "I" : "D"));
            }
            uBit.sleep(10);
        }
        soltar();
        if (tecla == 3) {
            bool ok = serie(larga ? 4 : 1);
            uBit.display.print(ok ? "C" : "X");
            soltar();
            uBit.sleep(600);
        } else if (larga) {
            lado = tecla == 1 ? 0 : 1;
        } else {
            int nuevo = tiempos[lado] + (tecla == 1 ? -PASO : PASO);
            if (nuevo >= 50 && nuevo <= 500) tiempos[lado] = nuevo;
        }
        mostrar();
    }
}
