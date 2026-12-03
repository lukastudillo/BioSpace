#include "gestor_inventario.h"
#include <iostream>
#include <fstream>
#include <sstream>

using namespace std;

GestorInventario::GestorInventario(int capacidadInicial) {
    capacidad = capacidadInicial > 0 ? capacidadInicial : 5;
    cantidad = 0;
    ultimoAcceso = time(nullptr);
    plantas = new Planta*[capacidad];
    for (int i = 0; i < capacidad; ++i) {
        plantas[i] = nullptr;
    }
}

void GestorInventario::limpiarTodo() {
    for (int i = 0; i < cantidad; ++i) {
        if (plantas[i] != nullptr) {
            delete plantas[i];
            plantas[i] = nullptr;
        }
    }
    cantidad = 0;
}

GestorInventario::~GestorInventario() {
    limpiarTodo();
    delete[] plantas;
    plantas = nullptr;
}

void GestorInventario::redimensionar() {
    int nuevaCapacidad = capacidad * 2;
    Planta** nuevoArreglo = new Planta*[nuevaCapacidad];

    for (int i = 0; i < cantidad; ++i) nuevoArreglo[i] = plantas[i];
    for (int i = cantidad; i < nuevaCapacidad; ++i) nuevoArreglo[i] = nullptr;

    delete[] plantas;
    plantas = nuevoArreglo;
    capacidad = nuevaCapacidad;
}

bool GestorInventario::agregarPlanta(Planta* nuevaPlanta) {
    if (nuevaPlanta == nullptr) return false;
    if (cantidad >= capacidad) redimensionar();

    plantas[cantidad] = nuevaPlanta;
    cantidad++;
    return true;
}

bool GestorInventario::eliminarPlanta(int indice) {
    if (indice < 0 || indice >= cantidad) return false;

    delete plantas[indice];

    for (int i = indice; i < cantidad - 1; ++i) {
        plantas[i] = plantas[i + 1];
    }
    plantas[cantidad - 1] = nullptr;
    cantidad--;
    return true;
}

bool GestorInventario::modificarHorasLuzPlanta(int indice, float nuevasHoras) {
    if (indice >= 0 && indice < cantidad && plantas[indice] != nullptr) {
        plantas[indice]->setHorasLuz(nuevasHoras);
        return true;
    }
    return false;
}

bool GestorInventario::modificarDistanciaPlanta(int indice, float nuevaDistancia) {
    if (indice >= 0 && indice < cantidad && plantas[indice] != nullptr) {
        plantas[indice]->setDistanciaVentana(nuevaDistancia);
        return true;
    }
    return false;
}

Planta* GestorInventario::obtenerPlanta(int indice) const {
    if (indice >= 0 && indice < cantidad) return plantas[indice];
    return nullptr;
}

int GestorInventario::getCantidad() const { return cantidad; }
int GestorInventario::getCapacidad() const { return capacidad; }
time_t GestorInventario::getUltimoAcceso() const { return ultimoAcceso; }

void GestorInventario::mostrarInventario() const {
    if (cantidad == 0) {
        cout << "Inventario vacio." << endl;
        return;
    }
    for (int i = 0; i < cantidad; ++i) {
        cout << i + 1 << ". " << plantas[i]->getNombre() << " (" << plantas[i]->getEspecie() << ")"
             << " - Humedad: " << plantas[i]->getNivelHumedad() << "%"
             << " - Luz: " << plantas[i]->getHorasLuz() << "h/dia"
             << " - Distancia: " << plantas[i]->getDistanciaVentana() << "m";
        if (plantas[i]->necesitaRiego()) cout << " [RIEGO REQUERIDO]";
        cout << endl;
    }
}

void GestorInventario::simularPasoTiempoTodos(float dias, float factorClima) {
    if (cantidad == 0 || dias <= 0.0f) return;
    for (int i = 0; i < cantidad; ++i) {
        if (plantas[i] != nullptr) {
            plantas[i]->simularPasoTiempo(dias, factorClima);
        }
    }
}

void GestorInventario::regarPlanta(int indice) {
    if (indice >= 0 && indice < cantidad && plantas[indice] != nullptr) {
        plantas[indice]->regar();
    }
}

void GestorInventario::regarTodo() {
    for (int i = 0; i < cantidad; ++i) {
        if (plantas[i] != nullptr) plantas[i]->regar();
    }
}

bool GestorInventario::guardarEnArchivo(const std::string& ruta) const {
    ofstream archivo(ruta);
    if (!archivo.is_open()) return false;

    archivo << "TIMESTAMP|" << time(nullptr) << "
";

    for (int i = 0; i < cantidad; ++i) {
        if (plantas[i] != nullptr) {
            archivo << plantas[i]->getNombre() << "|"
                    << plantas[i]->getEspecie() << "|"
                    << plantas[i]->getNivelHumedad() << "|"
                    << plantas[i]->getUmbralCritico() << "|"
                    << static_cast<int>(plantas[i]->getOrientacion()) << "|"
                    << plantas[i]->getHorasLuz() << "|"
                    << plantas[i]->getDistanciaVentana() << "|"
                    << plantas[i]->getRutaImagen() << "
";
        }
    }
    archivo.close();
    return true;
}

bool GestorInventario::cargarDesdeArchivo(const std::string& ruta, float factorClimaActual, float& diasInactivoSalida) {
    ifstream archivo(ruta);
    if (!archivo.is_open()) return false;

    limpiarTodo();

    string linea;
    time_t timestampGuardado = 0;

    while (getline(archivo, linea)) {
        if (linea.empty()) continue;

        if (linea.rfind("TIMESTAMP|", 0) == 0) {
            timestampGuardado = static_cast<time_t>(stoll(linea.substr(10)));
            continue;
        }

        stringstream ss(linea);
        string nombre, especie, humStr, umbStr, oriStr, luzStr, distStr, rutaImg;

        getline(ss, nombre, '|');
        getline(ss, especie, '|');
        getline(ss, humStr, '|');
        getline(ss, umbStr, '|');
        getline(ss, oriStr, '|');
        getline(ss, luzStr, '|');
        getline(ss, distStr, '|');
        getline(ss, rutaImg);

        try {
            float humedad = stof(humStr);
            float umbral = stof(umbStr);
            OrientacionVentana ori = static_cast<OrientacionVentana>(stoi(oriStr));
            float luz = stof(luzStr);
            float dist = stof(distStr);

            agregarPlanta(new Planta(nombre, especie, humedad, umbral, ori, luz, dist, rutaImg));
        } catch (...) {
            continue;
        }
    }
    archivo.close();

    if (timestampGuardado > 0) {
        ultimoAcceso = timestampGuardado;
        time_t ahora = time(nullptr);
        if (ahora > timestampGuardado) {
            double segundosInactivo = difftime(ahora, timestampGuardado);
            float diasInactivo = static_cast<float>(segundosInactivo / 86400.0);
            diasInactivoSalida = diasInactivo;
            if (diasInactivo > 0.001f) {
                simularPasoTiempoTodos(diasInactivo, factorClimaActual);
            }
        }
    }

    return true;
}
