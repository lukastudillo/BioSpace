#ifndef GESTOR_INVENTARIO_H
#define GESTOR_INVENTARIO_H

#include "planta.h"
#include <string>
#include <ctime>

class GestorInventario {
private:
    Planta** plantas;
    int capacidad;
    int cantidad;
    time_t ultimoAcceso;

    void redimensionar();
    void limpiarTodo();

public:
    GestorInventario(int capacidadInicial = 5);
    ~GestorInventario();

    bool agregarPlanta(Planta* nuevaPlanta);
    bool eliminarPlanta(int indice);
    Planta* obtenerPlanta(int indice) const;
    int getCantidad() const;
    int getCapacidad() const;
    time_t getUltimoAcceso() const;

    bool modificarHorasLuzPlanta(int indice, float nuevasHoras);
    bool modificarDistanciaPlanta(int indice, float nuevaDistancia);

    void mostrarInventario() const;
    void simularPasoTiempoTodos(float dias, float factorClima = 1.0f);
    void regarPlanta(int indice);
    void regarTodo();
    bool guardarEnArchivo(const std::string& ruta) const;
    bool cargarDesdeArchivo(const std::string& ruta, float factorClimaActual = 1.0f, float& diasInactivoSalida = *(new float(0)));
};

#endif // GESTOR_INVENTARIO_H
