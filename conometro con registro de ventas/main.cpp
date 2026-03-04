#include <iostream>
#include <iomanip>
#include <vector>
#include <string>
#include <limits>
#include <chrono>
#include <thread>

using namespace std;

// ----------------------------------------------------
// Estructura para guardar una vuelta
// ----------------------------------------------------
struct Vuelta {
    int horas;
    int minutos;
    int segundos;
    int numero;     // número de vuelta
};

// ----------------------------------------------------
// Clase principal del Cronómetro
// ----------------------------------------------------
class Cronometro {
private:
    int horas = 0;
    int minutos = 0;
    int segundos = 0;

    bool corriendo = false;
    vector<Vuelta> vueltas;
    int contadorVueltas = 0;

    // Normaliza el tiempo (segundos y minutos no superen 59)
    void normalizar() {
        if (segundos >= 60) {
            minutos += segundos / 60;
            segundos %= 60;
        }
        if (minutos >= 60) {
            horas += minutos / 60;
            minutos %= 60;
        }
        // No limitamos horas (puede ser > 24 si es necesario)
    }

public:
    // Iniciar / Reanudar
    void iniciar() {
        if (!corriendo) {
            corriendo = true;
            cout << "Cronometro INICIADO / REANUDADO\n";
        } else {
            cout << "El cronometro ya esta corriendo.\n";
        }
    }

    // Detener (pausar)
    void detener() {
        if (corriendo) {
            corriendo = false;
            cout << "Cronometro DETENIDO\n";
        } else {
            cout << "El cronometro ya esta detenido.\n";
        }
    }

    // Reiniciar todo
    void reiniciar() {
        horas = 0;
        minutos = 0;
        segundos = 0;
        corriendo = false;
        vueltas.clear();
        contadorVueltas = 0;
        cout << "Cronometro REINICIADO → 00:00:00\n";
    }

    // Avanzar manualmente (para simulación)
    void avanzarSegundos(int cantidad) {
        if (cantidad <= 0) {
            cout << "Cantidad invalida.\n";
            return;
        }

        segundos += cantidad;
        normalizar();

        if (corriendo) {
            cout << "Tiempo avanzado (simulacion mientras corria)\n";
        } else {
            cout << "Tiempo avanzado (cronometro detenido)\n";
        }
    }

    // Registrar vuelta (solo si está corriendo o tiene tiempo)
    void registrarVuelta() {
        if (horas == 0 && minutos == 0 && segundos == 0) {
            cout << "No se puede registrar vuelta en 00:00:00\n";
            return;
        }

        contadorVueltas++;
        vueltas.push_back({horas, minutos, segundos, contadorVueltas});
        cout << "Vuelta " << contadorVueltas << " registrada: "
             << tiempoToString() << "\n";
    }

    // Mostrar tiempo actual formateado
    string tiempoToString() const {
        char buffer[12];
        snprintf(buffer, sizeof(buffer), "%02d:%02d:%02d",
                 horas, minutos, segundos);
        return string(buffer);
    }

    // Mostrar todas las vueltas
    void mostrarVueltas() const {
        if (vueltas.empty()) {
            cout << "No hay vueltas registradas.\n";
            return;
        }

        cout << "\n=== REGISTRO DE VUELTAS ===\n";
        cout << setw(6)  << left  << "N"
             << setw(12) << right << "Tiempo"
             << "\n";
        cout << string(20, '-') << "\n";

        for (const auto& v : vueltas) {
            cout << setw(6)  << left  << v.numero
                 << setw(12) << right << setfill('0')
                 << v.horas << ":"
                 << setw(2) << v.minutos << ":"
                 << setw(2) << v.segundos << "\n";
        }
        cout << string(20, '-') << "\n";
    }

    bool estaCorriendo() const { return corriendo; }
    int getSegundosTotales() const {
        return horas * 3600 + minutos * 60 + segundos;
    }
};

// ----------------------------------------------------
// Menú principal
// ----------------------------------------------------
void mostrarMenu() {
    cout << "\n";
    cout << "================ CRONOMETRO ================\n";
    cout << "  1. Iniciar / Reanudar\n";
    cout << "  2. Detener / Pausar\n";
    cout << "  3. Reiniciar\n";
    cout << "  4. Registrar vuelta \n";
    cout << "  5. Mostrar vueltas registradas\n";
    cout << "  6. Avanzar tiempo manualmente \n";
    cout << "  0. Salir\n";
    cout << "===========================================\n";
    cout << "Estado actual: ";
}

int main() {
    Cronometro cron;
    int opcion;

    cout << "Cronometro en consola - Simulacion\n";
    cout << "(Usa opcion 6 para simular el paso del tiempo)\n\n";

    while (true) {
        mostrarMenu();

        if (cron.estaCorriendo()) {
            cout << "CORRIENDO → " << cron.tiempoToString() << "\n";
        } else {
            cout << "DETENIDO → " << cron.tiempoToString() << "\n";
        }

        cout << "\nOpcion → ";
        cin >> opcion;

        if (cin.fail()) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            continue;
        }

        switch (opcion) {
            case 0:
                cout << "\n¡Gracias por usar el cronometro!\n";
                return 0;

            case 1:
                cron.iniciar();
                break;

            case 2:
                cron.detener();
                break;

            case 3:
                cron.reiniciar();
                break;

            case 4:
                cron.registrarVuelta();
                break;

            case 5:
                cron.mostrarVueltas();
                break;

            case 6: {
                cout << "Segundos a avanzar: ";
                int seg;
                cin >> seg;
                cron.avanzarSegundos(seg);
                break;
            }

            default:
                cout << "Opcion no valida.\n";
        }

        // Pequeña pausa para que se vea mejor
        this_thread::sleep_for(chrono::milliseconds(300));
    }

    return 0;
}