#ifndef GESTOR_INVENTARIO_H
#define GESTOR_INVENTARIO_H

#include "planta.h"
#include <string>

class GestorInventario {
private:
    Planta** plantas;
    int capacidad;
    int cantidad;

    void redimensionar();

public:
    GestorInventario(int capacidadInicial = 5);
    ~GestorInventario();

    bool agregarPlanta(Planta* nuevaPlanta);
    bool eliminarPlanta(int indice);
    Planta* obtenerPlanta(int indice) const;
    int getCantidad() const;
    int getCapacidad() const;

    bool modificarHorasLuzPlanta(int indice, float nuevasHoras);
    bool modificarDistanciaPlanta(int indice, float nuevaDistancia);

    void mostrarInventario() const;
    void simularPasoTiempoTodos(float dias, float factorClima = 1.0f);
    void regarPlanta(int indice);
    void regarTodo();
    bool guardarEnArchivo(const std::string& ruta) const;
    bool cargarDesdeArchivo(const std::string& ruta);
};

#endif // GESTOR_INVENTARIO_H
