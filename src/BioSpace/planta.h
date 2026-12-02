#ifndef PLANTA_H
#define PLANTA_H

#include <string>

enum class OrientacionVentana {
    NORTE,
    OESTE,
    ESTE,
    SUR
};

class Planta {
private:
    std::string nombre;
    std::string especie;
    float nivelHumedad;
    float umbralCritico;
    OrientacionVentana orientacion;
    float horasLuzDiarias;
    float distanciaVentana;
    std::string rutaImagen;
    float obtenerFactorIntensidad() const;
    float obtenerFactorDistancia() const;

public:
    Planta(std::string _nombre, std::string _especie, float _humedadInicial,
           float _umbralCritico, OrientacionVentana _orientacion,
           float _horasLuz, float _distanciaVentana = 0.0f,
           std::string _rutaImagen = "");
    std::string getRutaImagen() const;
    void setRutaImagen(const std::string& nuevaRuta);
    std::string getNombre() const;
    std::string getEspecie() const;
    float getNivelHumedad() const;
    float getUmbralCritico() const;
    float getHorasLuz() const;
    float getDistanciaVentana() const;
    OrientacionVentana getOrientacion() const;
    bool necesitaRiego() const;

    void setHorasLuz(float nuevasHoras);
    void setDistanciaVentana(float nuevaDistancia);

    void simularPasoTiempo(float dias, float factorClima = 1.0f);
    void regar();
};

#endif // PLANTA_H
