#include "gestor_inventario.h"
#include <iostream>
#include <string>

using namespace std;

void mostrarMenu() {
    cout << "\n==============================================" << endl;
    cout << "   BIOSPACE v2.0 - CONTROL DE SIMULACION     " << endl;
    cout << "==============================================" << endl;
    cout << "1. Agregar nueva planta" << endl;
    cout << "2. Ver estado e inventario completo" << endl;
    cout << "3. Modificar horas de luz individuales" << endl;
    cout << "4. Modificar distancia a la ventana (m)" << endl;
    cout << "5. Simular paso del tiempo con Factor Clima" << endl;
    cout << "6. Regar una planta" << endl;
    cout << "7. Regar todo el jardin" << endl;
    cout << "8. Eliminar una planta" << endl;
    cout << "9. Salir del programa" << endl;
    cout << "==============================================" << endl;
    cout << "Seleccione una opcion (1-9): ";
}

OrientacionVentana seleccionarOrientacion(int opcion) {
    switch (opcion) {
        case 1: return OrientacionVentana::NORTE;
        case 2: return OrientacionVentana::OESTE;
        case 3: return OrientacionVentana::ESTE;
        case 4: return OrientacionVentana::SUR;
        default: return OrientacionVentana::NORTE;
    }
}

float seleccionarFactorClimaCiudad(int opcionCiudad) {
    switch (opcionCiudad) {
        case 1: cout << "Santiago: Soleado (Factor 1.10)" << endl; return 1.10f;
        case 2: cout << "Valparaiso: Nublado parcial (Factor 0.75)" << endl; return 0.75f;
        case 3: cout << "Concepcion: Nublado (Factor 0.60)" << endl; return 0.60f;
        case 4: cout << "Antofagasta: Sol intenso (Factor 1.25)" << endl; return 1.25f;
        case 5: cout << "Temuco/Valdivia: Lluvia (Factor 0.35)" << endl; return 0.35f;
        default: return 1.0f;
    }
}

int main() {
    GestorInventario gestor(5);

    if (!gestor.cargarDesdeArchivo("inventario.txt")) {
        gestor.agregarPlanta(new Planta("Monstera", "Deliciosa", 85.0f, 30.0f, OrientacionVentana::NORTE, 6.0f, 0.5f));
        gestor.agregarPlanta(new Planta("Ficus", "Benjamina", 40.0f, 35.0f, OrientacionVentana::ESTE, 4.0f, 1.2f));
    }

    cout << "Bienvenido a BioSpace v2.0" << endl;

    int opcion = 0;
    do {
        mostrarMenu();
        if (!(cin >> opcion)) {
            cin.clear();
            cin.ignore(1000, '\n');
            continue;
        }

        switch (opcion) {
            case 1: {
                string nombre, especie;
                float humedadInicial, umbralCritico, horasLuz, distancia;
                int oriOpcion;

                cout << "\n--- AGREGAR PLANTA ---" << endl;
                cout << "Nombre: "; cin.ignore(); getline(cin, nombre);
                cout << "Especie: "; getline(cin, especie);
                cout << "Humedad inicial (%): "; cin >> humedadInicial;
                cout << "Umbral critico (%): "; cin >> umbralCritico;
                cout << "Horas luz diarias (0-24): "; cin >> horasLuz;
                cout << "Distancia a la ventana (m): "; cin >> distancia;
                cout << "Orientacion (1.Norte, 2.Oeste, 3.Este, 4.Sur): "; cin >> oriOpcion;

                gestor.agregarPlanta(new Planta(nombre, especie, humedadInicial, umbralCritico, seleccionarOrientacion(oriOpcion), horasLuz, distancia));
                break;
            }
            case 2:
                gestor.mostrarInventario();
                break;
            case 3: {
                gestor.mostrarInventario();
                if (gestor.getCantidad() > 0) {
                    int idx; float hrs;
                    cout << "Indice de planta (1-" << gestor.getCantidad() << "): "; cin >> idx;
                    cout << "Nuevas horas de luz: "; cin >> hrs;
                    gestor.modificarHorasLuzPlanta(idx - 1, hrs);
                }
                break;
            }
            case 4: {
                gestor.mostrarInventario();
                if (gestor.getCantidad() > 0) {
                    int idx; float dist;
                    cout << "Indice de planta (1-" << gestor.getCantidad() << "): "; cin >> idx;
                    cout << "Nueva distancia (m): "; cin >> dist;
                    gestor.modificarDistanciaPlanta(idx - 1, dist);
                }
                break;
            }
            case 5: {
                if (gestor.getCantidad() == 0) break;
                float dias; int cOpt;
                cout << "Dias a simular: "; cin >> dias;
                cout << "Ciudad (1.Santiago, 2.Valparaiso, 3.Concepcion, 4.Antofagasta, 5.Temuco): "; cin >> cOpt;
                gestor.simularPasoTiempoTodos(dias, seleccionarFactorClimaCiudad(cOpt));
                break;
            }
            case 6: {
                gestor.mostrarInventario();
                if (gestor.getCantidad() > 0) {
                    int idx; cout << "Planta a regar (1-" << gestor.getCantidad() << "): "; cin >> idx;
                    gestor.regarPlanta(idx - 1);
                }
                break;
            }
            case 7:
                gestor.regarTodo();
                cout << "Todas las plantas regadas al 100%." << endl;
                break;
            case 8: {
                gestor.mostrarInventario();
                if (gestor.getCantidad() > 0) {
                    int idx; cout << "Planta a eliminar (1-" << gestor.getCantidad() << "): "; cin >> idx;
                    gestor.eliminarPlanta(idx - 1);
                }
                break;
            }
            case 9:
                cout << "Cerrando programa..." << endl;
                break;
            default:
                cout << "Opcion invalida." << endl;
                break;
        }
    } while (opcion != 9);

    cout << "Programa finalizado." << endl;
    gestor.guardarEnArchivo("inventario.txt");
    return 0;
}
