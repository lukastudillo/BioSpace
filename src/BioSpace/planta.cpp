#include "planta.h"
#include <iostream>

using namespace std;

Planta::Planta(string _nombre, string _especie, float _humedadInicial,
               float _umbralCritico, OrientacionVentana _orientacion,
               float _horasLuz, float _distanciaVentana, string _rutaImagen)
    : nombre(_nombre), especie(_especie),
    nivelHumedad(_humedadInicial < 0.0f ? 0.0f : (_humedadInicial > 100.0f ? 100.0f : _humedadInicial)),
    umbralCritico(_umbralCritico < 0.0f ? 0.0f : (_umbralCritico > 100.0f ? 100.0f : _umbralCritico)),
    orientacion(_orientacion),
    horasLuzDiarias(_horasLuz < 0.0f ? 0.0f : (_horasLuz > 24.0f ? 24.0f : _horasLuz)),
    distanciaVentana(_distanciaVentana < 0.0f ? 0.0f : _distanciaVentana),
    rutaImagen(_rutaImagen) {}

string Planta::getNombre() const { return nombre; }
string Planta::getEspecie() const { return especie; }
float Planta::getNivelHumedad() const { return nivelHumedad; }
float Planta::getUmbralCritico() const { return umbralCritico; }
float Planta::getHorasLuz() const { return horasLuzDiarias; }
float Planta::getDistanciaVentana() const { return distanciaVentana; }
OrientacionVentana Planta::getOrientacion() const { return orientacion; }

bool Planta::necesitaRiego() const {
    return nivelHumedad <= umbralCritico;
}

void Planta::setHorasLuz(float nuevasHoras) {
    if (nuevasHoras >= 0.0f && nuevasHoras <= 24.0f) {
        horasLuzDiarias = nuevasHoras;
    }
}

void Planta::setDistanciaVentana(float nuevaDistancia) {
    if (nuevaDistancia >= 0.0f) {
        distanciaVentana = nuevaDistancia;
    } 
}
string Planta::getRutaImagen() const { return rutaImagen; }

void Planta::setRutaImagen(const string& nuevaRuta) {
    rutaImagen = nuevaRuta;
}

float Planta::obtenerFactorIntensidad() const {
    switch (orientacion) {
        case OrientacionVentana::NORTE: return 2.5f;
        case OrientacionVentana::OESTE: return 2.0f;
        case OrientacionVentana::ESTE:  return 1.5f;
        case OrientacionVentana::SUR:   return 0.8f;
        default:                        return 1.0f;
    }
}

float Planta::obtenerFactorDistancia() const {
    return 1.0f / (1.0f + 0.5f * distanciaVentana);
}

void Planta::simularPasoTiempo(float dias, float factorClima) {
    if (dias <= 0.0f) return;

    float factorOrientacion = obtenerFactorIntensidad();
    float factorDistancia = obtenerFactorDistancia();
    float tasaEvaporacion = factorOrientacion * factorClima * factorDistancia;
    float aguaPerdida = tasaEvaporacion * horasLuzDiarias * dias;

    nivelHumedad -= aguaPerdida;
    if (nivelHumedad < 0.0f) nivelHumedad = 0.0f;
}

void Planta::regar() {
    nivelHumedad = 100.0f;
}
