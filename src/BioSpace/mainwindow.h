#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QListWidget>
#include <QProgressBar>
#include <QLabel>
#include <QPushButton>
#include <QComboBox>
#include <QNetworkAccessManager>
#include <QNetworkReply>
#include "gestor_inventario.h"
#include <QLineEdit>
#include <QCheckBox>

class MainWindow : public QMainWindow {
    Q_OBJECT

private:
    GestorInventario* gestor;
    QNetworkAccessManager* networkManager;

    QComboBox* comboCiudades;
    QPushButton* btnConsultarClima;
    QLabel* lblEstadoClima;
    float factorClimaActual;

    QListWidget* listaPlantasWidget;
    QLineEdit* editBuscar;
    QCheckBox* chkSoloRiego;
    QPushButton* btnAgregarPlanta;
    QPushButton* btnSimularTiempo;
    QPushButton* btnRegarTodo;
    
    QLabel* lblNombreDetalle;
    QLabel* lblEspecieDetalle;
    QLabel* lblOrientacionDetalle;
    QLabel* lblHorasLuzDetalle;
    QLabel* lblDistanciaDetalle;
    QLabel* lblFotoDetalle;
    QProgressBar* barHumedadDetalle;
    QLabel* lblAlertaRiego;

    QPushButton* btnRegarSeleccionada;
    QPushButton* btnActualizarFoto;
    QPushButton* btnEliminarSeleccionada;

    void setupUI();
    void actualizarListaWidget();
    void actualizarDetalle(int indice);
    int obtenerIndiceRealSeleccionado() const;

private slots:
    void onCiudadCambiada(int index);
    void consultarClimaWeb();
    void onRespuestaClimaWeb(QNetworkReply* reply);
    void onPlantaSeleccionada(int fila);
    void onRegarSeleccionada();
    void onEliminarSeleccionada();
    void onRegarTodo();
    void onAgregarPlanta();
    void onSimularTiempo();
    void onActualizarFoto();
    void onFiltroCambiado();

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();
};

#endif // MAINWINDOW_H
