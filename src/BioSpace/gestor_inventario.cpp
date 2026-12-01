#include "gestor_inventario.h"
#include <iostream>
#include <fstream>
#include <sstream>

using namespace std;

GestorInventario::GestorInventario(int capacidadInicial) {
    capacidad = capacidadInicial > 0 ? capacidadInicial : 5;
    cantidad = 0;
    plantas = new Planta*[capacidad];
    for (int i = 0; i < capacidad; ++i) {
        plantas[i] = nullptr;
    }
}

GestorInventario::~GestorInventario() {
    for (int i = 0; i < cantidad; ++i) {
        if (plantas[i] != nullptr) {
            delete plantas[i];
            plantas[i] = nullptr;
        }
    }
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
    if (cantidad == 0) return;
    for (int i = 0; i < cantidad; ++i) {
        plantas[i]->simularPasoTiempo(dias, factorClima);
    }
}

void GestorInventario::regarPlanta(int indice) {
    if (indice >= 0 && indice < cantidad) plantas[indice]->regar();
}

void GestorInventario::regarTodo() {
    for (int i = 0; i < cantidad; ++i) {
        if (plantas[i] != nullptr) plantas[i]->regar();
    }
}
bool GestorInventario::guardarEnArchivo(const std::string& ruta) const {
    ofstream archivo(ruta);
    if (!archivo.is_open()) return false;

    for (int i = 0; i < cantidad; ++i) {
        if (plantas[i] != nullptr) {
            archivo << plantas[i]->getNombre() << "|"
                    << plantas[i]->getEspecie() << "|"
                    << plantas[i]->getNivelHumedad() << "|"
                    << plantas[i]->getUmbralCritico() << "|"
                    << static_cast<int>(plantas[i]->getOrientacion()) << "|"
                    << plantas[i]->getHorasLuz() << "|"
                    << plantas[i]->getDistanciaVentana() << "|"
                    << plantas[i]->getRutaImagen() << "\n";
        }
    }
    archivo.close();
    return true;
}

bool GestorInventario::cargarDesdeArchivo(const std::string& ruta) {
    ifstream archivo(ruta);
    if (!archivo.is_open()) return false;

    string linea;
    while (getline(archivo, linea)) {
        if (linea.empty()) continue;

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

        float humedad = stof(humStr);
        float umbral = stof(umbStr);
        OrientacionVentana ori = static_cast<OrientacionVentana>(stoi(oriStr));
        float luz = stof(luzStr);
        float dist = stof(distStr);

        agregarPlanta(new Planta(nombre, especie, humedad, umbral, ori, luz, dist, rutaImg));
    }
    archivo.close();
    return true;
}