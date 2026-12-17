// Medidor de agua en lagunas del Perú con algoritmos probabilísticos
// Curso: Análisis y Diseño de Algoritmos - UNA Puno
//   1) Numérico: int_prob en 2D (promedio de profundidades al azar)
//   2) Monte Carlo: volumen 3D por acierto o fallo + simulación del lago Titicaca
//   3) Las Vegas: quicksort con pivote aleatorio para ordenar sondeos
// Compilar: g++ -O2 -std=c++17 lagunas.cpp -o lagunas
#include <iostream>
#include <iomanip>
#include <vector>
#include <random>
#include <cmath>
#include <algorithm>
#include <string>
using namespace std;

mt19937_64 gen(random_device{}());
double uniforme(double u, double v) { return uniform_real_distribution<double>(u, v)(gen); }
int uniforme_entero(int u, int v) { return uniform_int_distribution<int>(u, v)(gen); }
double normal() { return normal_distribution<double>(0.0, 1.0)(gen); }

// ---------------- Modelo de laguna ----------------
// Fondo elíptico: h(x,z) = hmax * (1 - s^2)^p, con s^2 = (x/a)^2 + (z/b)^2.
// Su profundidad media es hmax/(p+1); se elige p para que coincida con la media publicada,
// y b para que el área de la elipse (pi*a*b) sea el área publicada.
struct Laguna {
    string nombre, fuente;
    double area, largo, hmax, volumen; // m2, m, m, m3 (datos publicados)
    double a, b, p;
    void ajustar() {
        a = largo / 2.0;
        b = area / (M_PI * a);
        double media = volumen / area;
        p = hmax / media - 1.0;
    }
    double h(double x, double z) const { // profundidad en (x,z); 0 fuera del agua
        double s2 = (x / a) * (x / a) + (z / b) * (z / b);
        return s2 >= 1.0 ? 0.0 : hmax * pow(1.0 - s2, p);
    }
};

// 1) Algoritmo numérico probabilístico (int_prob del curso, en 2D)
double int_prob(const Laguna& L, long n) {
    double suma = 0.0;
    for (long i = 1; i <= n; i++) {
        double x = uniforme(-L.a, L.a), z = uniforme(-L.b, L.b);
        suma += L.h(x, z);
    }
    return (2 * L.a) * (2 * L.b) * (suma / n);
}

// 2a) Monte Carlo de acierto o fallo en 3D: caja de a x b x hmax
double montecarlo_volumen(const Laguna& L, long n, double& error95) {
    long aciertos = 0;
    double Vcaja = (2 * L.a) * (2 * L.b) * L.hmax;
    for (long i = 1; i <= n; i++) {
        double x = uniforme(-L.a, L.a), z = uniforme(-L.b, L.b), y = uniforme(0, L.hmax);
        if (y < L.h(x, z)) aciertos++; // el punto quedó dentro del agua
    }
    double p = double(aciertos) / n;
    error95 = 1.96 * Vcaja * sqrt(p * (1 - p) / n);
    return Vcaja * p;
}

// 2b) Monte Carlo del nivel del lago Titicaca (balance anual, Lima-Quispe et al. 2025)
//   dH = (P + Q - E - O) / 1000   [mm sobre el área del lago -> m]
const double P_MED = 744, P_SD = 144, Q_MED = 958, Q_SD = 392, EVAP = 1616, O_MED = 121;
const double UMBRAL = 3807.5, MIN_1943 = 3806.7, MAX_1986 = 3811.8, NIVEL_MEDIO = 3809.7, RHO = 0.7;
double paso_anual(double h, double k) {
    double z1 = normal(), z2 = normal();
    double P = max(0.0, P_MED + P_SD * z1);
    double Q = max(0.0, Q_MED + Q_SD * (RHO * z1 + sqrt(1 - RHO * RHO) * z2));
    double O = h > UMBRAL ? k * O_MED * pow((h - UMBRAL) / 2.2, 3) : 0.0; // salida por el Desaguadero
    return h + (P + Q - EVAP - O) / 1000.0;
}
double calibrar_salida() { // escala k tal que el nivel medio simulado sea 3809.7 m
    double lo = 0.05, hi = 3.0;
    for (int it = 0; it < 25; it++) {
        double k = (lo + hi) / 2, h = NIVEL_MEDIO, s = 0;
        for (int y = 0; y < 20000; y++) { h = paso_anual(h, k); s += h; }
        if (s / 20000 > NIVEL_MEDIO) lo = k; else hi = k;
    }
    return (lo + hi) / 2;
}

// 3) Las Vegas: quicksort con pivote aleatorio (orden de mayor a menor profundidad)
long comparaciones;
int pivotear(vector<double>& T, int i, int j, int p) {
    swap(T[i], T[p]);
    double piv = T[i]; int l = i;
    for (int k = i + 1; k <= j; k++) { comparaciones++; if (T[k] > piv) { l++; swap(T[l], T[k]); } }
    swap(T[i], T[l]);
    return l;
}
void quicksort(vector<double>& T, int i, int j) {
    if (i < j) {
        int p = uniforme_entero(i, j);
        int l = pivotear(T, i, j, p);
        quicksort(T, i, l - 1);
        quicksort(T, l + 1, j);
    }
}

int main() {
    cout << fixed;
    // Datos de batimetrías oficiales
    vector<Laguna> lagunas = {
        {"Parón (Áncash)", "ANA 2020", 1656330, 3170, 55, 52896862},
        {"Palcacocha (Áncash)", "ANA 2020", 514157, 1590, 71, 17403353},
        {"Chinancocha (Áncash)", "ANA 2020", 579950, 1472, 29, 11747150},
        {"Lagunillas (Puno)", "IMARPE 2015", 65.71e6, 17500, 53.4, 0.99e9},
    };
    cout << "=== 1 y 2a: volumen de agua (millones de m3) con n = 100 000 puntos ===\n";
    cout << left << setw(24) << "Laguna" << right << setw(12) << "Oficial" << setw(12) << "int_prob" << setw(14) << "MonteCarlo" << setw(12) << "+-95%" << "\n";
    for (auto& L : lagunas) {
        L.ajustar();
        double e, v1 = int_prob(L, 100000), v2 = montecarlo_volumen(L, 100000, e);
        cout << left << setw(24) << L.nombre << right << setprecision(2) << setw(12) << L.volumen / 1e6 << setw(12) << v1 / 1e6
             << setw(14) << v2 / 1e6 << setw(12) << e / 1e6 << "\n";
    }

    cout << "\n=== Convergencia en Parón: el error baja como 1/sqrt(n) ===\n";
    Laguna& P = lagunas[0];
    for (long n = 100; n <= 1000000; n *= 10) {
        double s = 0; int R = 50;
        double dummy;
        for (int r = 0; r < R; r++) s += fabs(montecarlo_volumen(P, n, dummy) - P.volumen) / P.volumen;
        cout << "n = " << setw(8) << n << "   error medio = " << setprecision(3) << 100 * s / R << " %\n";
    }

    cout << "\n=== 2b: Monte Carlo del lago Titicaca, 10 años desde 3808.53 m (sep 2026) ===\n";
    double k = calibrar_salida();
    int N = 20000, sequia = 0, record = 0, inundacion = 0;
    for (int r = 0; r < N; r++) {
        double h = 3808.53; bool s = false, m = false, f = false;
        for (int y = 0; y < 10; y++) {
            h = paso_anual(h, k);
            if (h < UMBRAL) s = true;
            if (h < MIN_1943) m = true;
            if (h > MAX_1986) f = true;
        }
        sequia += s; record += m; inundacion += f;
    }
    cout << setprecision(1);
    cout << "Baja del umbral del Desaguadero:      " << 100.0 * sequia / N << " %\n";
    cout << "Baja más que la sequía de 1943:       " << 100.0 * record / N << " %\n";
    cout << "Supera el nivel de la inundación 1986: " << 100.0 * inundacion / N << " %\n";

    cout << "\n=== 3: Las Vegas, quicksort aleatorio de 40 sondeos ===\n";
    vector<double> sondeos;
    for (int i = 0; i < 40; i++) {
        double x, z;
        do { x = uniforme(-P.a, P.a); z = uniforme(-P.b, P.b); } while (P.h(x, z) <= 0);
        sondeos.push_back(P.h(x, z));
    }
    for (int corrida = 1; corrida <= 5; corrida++) {
        vector<double> T = sondeos; comparaciones = 0;
        quicksort(T, 0, (int)T.size() - 1);
        cout << "Corrida " << corrida << ": " << comparaciones << " comparaciones, más profundo = "
             << setprecision(2) << T[0] << " m, ordenado = " << (is_sorted(T.rbegin(), T.rend()) ? "sí" : "no") << "\n";
    }
    return 0;
}
