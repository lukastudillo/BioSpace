#include "mainwindow.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGroupBox>
#include <QMessageBox>
#include <QInputDialog>
#include <QLineEdit>
#include <QJsonDocument>
#include <QJsonObject>
#include <QFileDialog>
#include <QPixmap>
#include <QListWidgetItem>
#include <QIcon>
#include <QPainter>
#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QDialog>
#include <QFormLayout>
#include <QDialogButtonBox>
#include <QDoubleSpinBox>
#include <QCheckBox>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent), factorClimaActual(1.0f) {
    
    gestor = new GestorInventario(5);
    networkManager = new QNetworkAccessManager(this);

    if (!gestor->cargarDesdeArchivo("inventario.txt")) {
        gestor->agregarPlanta(new Planta("Monstera", "Deliciosa", 85.0f, 30.0f, OrientacionVentana::NORTE, 6.0f, 0.5f));
        gestor->agregarPlanta(new Planta("Ficus", "Benjamina", 40.0f, 35.0f, OrientacionVentana::ESTE, 4.0f, 1.2f));
    }

    setupUI();

    connect(networkManager, &QNetworkAccessManager::finished, this, &MainWindow::onRespuestaClimaWeb);

    consultarClimaWeb();
    actualizarListaWidget();
    actualizarDetalle(-1);
}

MainWindow::~MainWindow() {
    gestor->guardarEnArchivo("inventario.txt");
    delete gestor;
}

void MainWindow::setupUI() {
    setWindowTitle("BioSpace - Gestor y Simulador Hidrico Domestico");
    resize(920, 620);

    QWidget* centralWidget = new QWidget(this);
    QVBoxLayout* mainLayout = new QVBoxLayout(centralWidget);
    mainLayout->setContentsMargins(16, 16, 16, 16);
    mainLayout->setSpacing(14);
    QHBoxLayout* climaLayout = new QHBoxLayout();
    climaLayout->addWidget(new QLabel("Ciudad de Chile:"));
    
    comboCiudades = new QComboBox();
    comboCiudades->addItems({"Santiago", "Valparaiso", "Concepcion", "Antofagasta", "Temuco"});
    climaLayout->addWidget(comboCiudades);

    btnConsultarClima = new QPushButton("🌦️ Consultar Clima Web");
    climaLayout->addWidget(btnConsultarClima);

    lblEstadoClima = new QLabel("Clima: Obteniendo datos...");
    lblEstadoClima->setStyleSheet("font-weight: bold; color: #2E7D32;");
    climaLayout->addWidget(lblEstadoClima);
    climaLayout->addStretch();

    btnRegarTodo = new QPushButton("🚿 Regar Todo el Jardin");
    btnRegarTodo->setStyleSheet("QPushButton { background-color: #0288D1; color: white; }""QPushButton:hover { background-color: #0277BD; }" );
    climaLayout->addWidget(btnRegarTodo);

    mainLayout->addLayout(climaLayout);

    QHBoxLayout* bodyLayout = new QHBoxLayout();
    bodyLayout->setSpacing(14);

    QGroupBox* boxLista = new QGroupBox("Jardin de Plantas");
    QVBoxLayout* listaLayout = new QVBoxLayout(boxLista);
    editBuscar = new QLineEdit();
    editBuscar->setPlaceholderText("Buscar por nombre o especie...");
    chkSoloRiego = new QCheckBox("Solo mostrar las que necesitan riego");
    listaLayout->addWidget(editBuscar);
    listaLayout->addWidget(chkSoloRiego);
    listaPlantasWidget = new QListWidget();
    listaPlantasWidget->setViewMode(QListView::IconMode);
    listaPlantasWidget->setIconSize(QSize(96, 96));
    listaPlantasWidget->setGridSize(QSize(120, 140));
    listaPlantasWidget->setResizeMode(QListView::Adjust);
    listaPlantasWidget->setMovement(QListView::Static);
    listaPlantasWidget->setSpacing(10);
    listaPlantasWidget->setWordWrap(true);
    listaLayout->addWidget(listaPlantasWidget);

    QHBoxLayout* btnListaLayout = new QHBoxLayout();
    btnAgregarPlanta = new QPushButton("🌿 Agregar Planta");
    btnSimularTiempo = new QPushButton("☀️ Simular Tiempo");
    btnListaLayout->addWidget(btnAgregarPlanta);
    btnListaLayout->addWidget(btnSimularTiempo);
    listaLayout->addLayout(btnListaLayout);

    bodyLayout->addWidget(boxLista, 1);

    QGroupBox* boxDetalle = new QGroupBox("Detalle de Planta Seleccionada");
    QVBoxLayout* detalleLayout = new QVBoxLayout(boxDetalle);
    detalleLayout->setSpacing(8);

    QHBoxLayout* topDetalleLayout = new QHBoxLayout();
    QVBoxLayout* infoLayout = new QVBoxLayout();
    infoLayout->setSpacing(6);

    lblNombreDetalle = new QLabel("Seleccione una planta de la lista");
    lblNombreDetalle->setStyleSheet("font-size: 15px; font-weight: bold; color: #333333;");
    lblEspecieDetalle = new QLabel("Especie: -");
    lblOrientacionDetalle = new QLabel("Orientacion: -");
    lblHorasLuzDetalle = new QLabel("Horas de Luz: -");
    lblDistanciaDetalle = new QLabel("Distancia a Ventana: -");

    infoLayout->addWidget(lblNombreDetalle);
    infoLayout->addWidget(lblEspecieDetalle);
    infoLayout->addWidget(lblOrientacionDetalle);
    infoLayout->addWidget(lblHorasLuzDetalle);
    infoLayout->addWidget(lblDistanciaDetalle);
    infoLayout->addStretch();

    lblFotoDetalle = new QLabel("Sin foto");
    lblFotoDetalle->setFixedSize(140, 140);
    lblFotoDetalle->setAlignment(Qt::AlignCenter);
    lblFotoDetalle->setStyleSheet("border: 1px solid #CBD5E1; border-radius: 8px; background-color: #F8FAFC; color: #94A3B8;");

    topDetalleLayout->addLayout(infoLayout, 1);
    topDetalleLayout->addWidget(lblFotoDetalle);

    barHumedadDetalle = new QProgressBar();
    barHumedadDetalle->setRange(0, 100);
    barHumedadDetalle->setValue(0);

    lblAlertaRiego = new QLabel("");
    lblAlertaRiego->setStyleSheet("color: #D32F2F; font-weight: bold;");

    detalleLayout->addLayout(topDetalleLayout);
    detalleLayout->addWidget(new QLabel("Nivel de Humedad del Sustrato:"));
    detalleLayout->addWidget(barHumedadDetalle);
    detalleLayout->addWidget(lblAlertaRiego);
    detalleLayout->addStretch();

    QHBoxLayout* btnDetalleLayout = new QHBoxLayout();
    btnRegarSeleccionada = new QPushButton("💧 Regar esta Planta");
    btnRegarSeleccionada->setStyleSheet(
        "QPushButton { background-color: #22C55E; color: white; }"
        "QPushButton:hover { background-color: #16A34A; }"
        "QPushButton:disabled { background-color: #F1F5F9; color: #94A3B8; }"
        );
    btnEliminarSeleccionada = new QPushButton("🗑️ Eliminar Planta");
    btnEliminarSeleccionada->setStyleSheet(
        "QPushButton { background-color: #EF4444; color: white; }"
        "QPushButton:hover { background-color: #DC2626; }"
        "QPushButton:disabled { background-color: #F1F5F9; color: #94A3B8; }"
        );
    btnDetalleLayout->addWidget(btnRegarSeleccionada);
    btnDetalleLayout->addWidget(btnEliminarSeleccionada);
    btnActualizarFoto = new QPushButton("📷 Actualizar Foto");
    detalleLayout->addLayout(btnDetalleLayout);
    btnDetalleLayout->addWidget(btnActualizarFoto);
    bodyLayout->addWidget(boxDetalle, 1);
    mainLayout->addLayout(bodyLayout);
    mainLayout->setContentsMargins(16, 16, 16, 16);
    mainLayout->setSpacing(14);
    bodyLayout->setSpacing(14);
    detalleLayout->setSpacing(8);
    setCentralWidget(centralWidget);

    connect(comboCiudades, QOverload<int>::of(&QComboBox::currentIndexChanged), this, &MainWindow::onCiudadCambiada);
    connect(btnConsultarClima, &QPushButton::clicked, this, &MainWindow::consultarClimaWeb);
    connect(listaPlantasWidget, &QListWidget::currentRowChanged, this, &MainWindow::onPlantaSeleccionada);
    connect(btnRegarSeleccionada, &QPushButton::clicked, this, &MainWindow::onRegarSeleccionada);
    connect(btnEliminarSeleccionada, &QPushButton::clicked, this, &MainWindow::onEliminarSeleccionada);
    connect(btnRegarTodo, &QPushButton::clicked, this, &MainWindow::onRegarTodo);
    connect(btnAgregarPlanta, &QPushButton::clicked, this, &MainWindow::onAgregarPlanta);
    connect(btnSimularTiempo, &QPushButton::clicked, this, &MainWindow::onSimularTiempo);
    connect(btnActualizarFoto, &QPushButton::clicked, this, &MainWindow::onActualizarFoto);
    connect(editBuscar, &QLineEdit::textChanged, this, &MainWindow::onFiltroCambiado);
    connect(chkSoloRiego, &QCheckBox::toggled, this, &MainWindow::onFiltroCambiado);
    this->setStyleSheet(R"(
    QMainWindow {
        background-color: #F4F6F8;
    }
    QWidget {
        font-family: 'Segoe UI', Arial, sans-serif;
        font-size: 13px;
        color: #1E293B;
    }
    QGroupBox {
        background-color: #FFFFFF;
        border: 1px solid #E2E8F0;
        border-radius: 10px;
        margin-top: 14px;
        padding: 12px;
        font-weight: bold;
    }
    QGroupBox::title {
        subcontrol-origin: margin;
        left: 12px;
        padding: 0 6px;
        color: #334155;
    }
    QListWidget {
        background-color: #FFFFFF;
        border: 1px solid #E2E8F0;
        border-radius: 8px;
        outline: none;
    }
    QListWidget::item {
        padding: 10px;
        border-bottom: 1px solid #F1F5F9;
        border-radius: 6px;
    }
    QListWidget::item:selected {
        background-color: #DCFCE7;
        color: #166534;
        font-weight: bold;
    }
    QListWidget::item:hover:!selected {
        background-color: #F8FAFC;
    }
    QPushButton {
        background-color: #E2E8F0;
        color: #1E293B;
        border: none;
        border-radius: 6px;
        padding: 8px 14px;
        font-weight: 600;
    }
    QPushButton:hover {
        background-color: #CBD5E1;
    }
    QPushButton:disabled {
        background-color: #F1F5F9;
        color: #94A3B8;
    }
    QComboBox {
        background-color: #FFFFFF;
        border: 1px solid #CBD5E1;
        border-radius: 6px;
        padding: 6px 10px;
    }
    QProgressBar {
        border: none;
        background-color: #E2E8F0;
        border-radius: 6px;
        height: 18px;
        text-align: center;
        font-weight: bold;
    }
    QProgressBar::chunk {
        border-radius: 6px;
        background-color: #22C55E;
    }
)");
}

void MainWindow::consultarClimaWeb() {
    QString ciudad = comboCiudades->currentText();
    double lat = -33.4489, lon = -70.6693;

    if (ciudad == "Valparaiso") { lat = -33.0472; lon = -71.6127; }
    else if (ciudad == "Concepcion") { lat = -36.8201; lon = -73.0444; }
    else if (ciudad == "Antofagasta") { lat = -23.6509; lon = -70.3975; }
    else if (ciudad == "Temuco") { lat = -38.7359; lon = -72.5904; }

    QString urlStr = QString("https://api.open-meteo.com/v1/forecast?latitude=%1&longitude=%2&current_weather=true").arg(lat).arg(lon);
    networkManager->get(QNetworkRequest(QUrl(urlStr)));
    lblEstadoClima->setText("Consultando API web para " + ciudad + "...");
}

void MainWindow::onRespuestaClimaWeb(QNetworkReply* reply) {
    if (reply->error() == QNetworkReply::NoError) {
        QByteArray responseData = reply->readAll();
        QJsonDocument jsonDoc = QJsonDocument::fromJson(responseData);
        QJsonObject jsonObj = jsonDoc.object();
        QJsonObject currentWeather = jsonObj["current_weather"].toObject();

        int weatherCode = currentWeather["weathercode"].toInt();
        double temp = currentWeather["temperature"].toDouble();

        if (weatherCode == 0) {
            factorClimaActual = 1.10f;
            lblEstadoClima->setText(QString("%1: Soleado (%2 C) - Factor Clima: 1.10").arg(comboCiudades->currentText()).arg(temp));
        } else if (weatherCode >= 1 && weatherCode <= 3) {
            factorClimaActual = 0.75f;
            lblEstadoClima->setText(QString("%1: Parcialmente Nublado (%2 C) - Factor Clima: 0.75").arg(comboCiudades->currentText()).arg(temp));
        } else {
            factorClimaActual = 0.40f;
            lblEstadoClima->setText(QString("%1: Cubierto/Lluvia (%2 C) - Factor Clima: 0.40").arg(comboCiudades->currentText()).arg(temp));
        }
    } else {
        factorClimaActual = 1.00f;
        lblEstadoClima->setText("Sin conexion web. Usando Clima Estandar (1.00)");
    }
    reply->deleteLater();
}

void MainWindow::onCiudadCambiada(int) {
    consultarClimaWeb();
}

void MainWindow::actualizarListaWidget() {
    int indicePrevio = obtenerIndiceRealSeleccionado();
    QString filtro = editBuscar->text().trimmed().toLower();
    bool soloRiego = chkSoloRiego->isChecked();

    listaPlantasWidget->clear();
    int filaASeleccionar = -1;

    for (int i = 0; i < gestor->getCantidad(); ++i) {
        Planta* p = gestor->obtenerPlanta(i);
        QString nombreOriginal = QString::fromStdString(p->getNombre());
        QString especieOriginal = QString::fromStdString(p->getEspecie());

        if (!filtro.isEmpty() &&
            !nombreOriginal.toLower().contains(filtro) &&
            !especieOriginal.toLower().contains(filtro)) {
            continue;
        }

        if (soloRiego && !p->necesitaRiego()) {
            continue;
        }

        QString nombre = nombreOriginal;
        if (p->necesitaRiego()) {
            nombre += "\n[RIEGO]";
        }

        QPixmap pixmap(QString::fromStdString(p->getRutaImagen()));
        if (pixmap.isNull()) {
            pixmap = QPixmap(96, 96);
            pixmap.fill(QColor("#E2E8F0"));
            QPainter painter(&pixmap);
            painter.setPen(QColor("#64748B"));
            painter.drawText(pixmap.rect(), Qt::AlignCenter, "Sin foto");
        } else {
            pixmap = pixmap.scaled(96, 96, Qt::KeepAspectRatioByExpanding, Qt::SmoothTransformation);
        }

        QListWidgetItem* item = new QListWidgetItem(QIcon(pixmap), nombre);
        item->setTextAlignment(Qt::AlignHCenter | Qt::AlignBottom);
        item->setData(Qt::UserRole, i);
        listaPlantasWidget->addItem(item);

        if (i == indicePrevio) {
            filaASeleccionar = listaPlantasWidget->count() - 1;
        }
    }

    if (filaASeleccionar >= 0) {
        listaPlantasWidget->setCurrentRow(filaASeleccionar);
    }
}

void MainWindow::onPlantaSeleccionada(int) {
    actualizarDetalle(obtenerIndiceRealSeleccionado());
}

void MainWindow::actualizarDetalle(int indice) {
    if (indice < 0 || indice >= gestor->getCantidad()) {
        lblNombreDetalle->setText("Seleccione una planta de la lista");
        lblEspecieDetalle->setText("Especie: -");
        lblOrientacionDetalle->setText("Orientacion: -");
        lblHorasLuzDetalle->setText("Horas de Luz: -");
        lblDistanciaDetalle->setText("Distancia a Ventana: -");

        barHumedadDetalle->setValue(0);
        lblAlertaRiego->setText("");
        btnRegarSeleccionada->setEnabled(false);
        btnActualizarFoto->setEnabled(false);
        btnEliminarSeleccionada->setEnabled(false);
        lblFotoDetalle->clear();
        lblFotoDetalle->setText("Sin foto");
        return;
    }

    btnRegarSeleccionada->setEnabled(true);
    btnActualizarFoto->setEnabled(true);
    btnEliminarSeleccionada->setEnabled(true);

    Planta* p = gestor->obtenerPlanta(indice);
    lblNombreDetalle->setText(QString::fromStdString(p->getNombre()));
    lblEspecieDetalle->setText("Especie: " + QString::fromStdString(p->getEspecie()));
    
    QString oriStr = "NORTE";
    if (p->getOrientacion() == OrientacionVentana::OESTE) oriStr = "OESTE";
    else if (p->getOrientacion() == OrientacionVentana::ESTE) oriStr = "ESTE";
    else if (p->getOrientacion() == OrientacionVentana::SUR) oriStr = "SUR";

    lblOrientacionDetalle->setText("Orientacion Ventana: " + oriStr);
    lblHorasLuzDetalle->setText(QString("Horas de Luz Diarias: %1 hrs/dia").arg(p->getHorasLuz()));
    lblDistanciaDetalle->setText(QString("Distancia a la Ventana: %1 m").arg(p->getDistanciaVentana()));
    QString rutaFoto = QString::fromStdString(p->getRutaImagen());
    QPixmap pixmap(rutaFoto);
    if (!rutaFoto.isEmpty() && !pixmap.isNull()) {
        lblFotoDetalle->setPixmap(pixmap.scaled(lblFotoDetalle->size(), Qt::KeepAspectRatio, Qt::SmoothTransformation));
    } else {
        lblFotoDetalle->clear();
        lblFotoDetalle->setText("Sin foto");
    }
    barHumedadDetalle->setValue(static_cast<int>(p->getNivelHumedad()));

    if (p->necesitaRiego()) {
       barHumedadDetalle->setStyleSheet("QProgressBar::chunk { border-radius: 6px; background-color: #EF4444; }");
        lblAlertaRiego->setText("ALERTA DE RIEGO: Humedad por debajo de " + QString::number(p->getUmbralCritico()) + "%");
    } else {
       barHumedadDetalle->setStyleSheet("QProgressBar::chunk { border-radius: 6px; background-color: #22C55E; }");
        lblAlertaRiego->setText("Humedad en nivel adecuado.");
    }
}

void MainWindow::onRegarSeleccionada() {
    int indice = obtenerIndiceRealSeleccionado();
    if (indice >= 0) {
        gestor->regarPlanta(indice);
        gestor->guardarEnArchivo("inventario.txt");
        actualizarListaWidget();
        actualizarDetalle(obtenerIndiceRealSeleccionado());
    }
}

void MainWindow::onRegarTodo() {
    gestor->regarTodo();
    gestor->guardarEnArchivo("inventario.txt");
    actualizarListaWidget();
    actualizarDetalle(obtenerIndiceRealSeleccionado());
    QMessageBox::information(this, "Riego General", "Se han regado todas las plantas del jardin al 100%.");
}

void MainWindow::onEliminarSeleccionada() {
    int indice = obtenerIndiceRealSeleccionado();
    if (indice >= 0) {
        gestor->eliminarPlanta(indice);
        gestor->guardarEnArchivo("inventario.txt");
        listaPlantasWidget->setCurrentRow(-1);
        actualizarListaWidget();
        actualizarDetalle(-1);
    }
}

void MainWindow::onAgregarPlanta() {
    QDialog dialog(this);
    dialog.setWindowTitle("Agregar Nueva Planta");
    dialog.setMinimumWidth(360);

    QFormLayout* form = new QFormLayout(&dialog);

    QLineEdit* editNombre = new QLineEdit(&dialog);
    QLineEdit* editEspecie = new QLineEdit(&dialog);

    QComboBox* comboOri = new QComboBox(&dialog);
    comboOri->addItems({"Norte", "Oeste", "Este", "Sur"});

    QDoubleSpinBox* spinHumedad = new QDoubleSpinBox(&dialog);
    spinHumedad->setRange(0.0, 100.0);
    spinHumedad->setValue(100.0);
    spinHumedad->setSuffix(" %");

    QDoubleSpinBox* spinUmbral = new QDoubleSpinBox(&dialog);
    spinUmbral->setRange(0.0, 100.0);
    spinUmbral->setValue(30.0);
    spinUmbral->setSuffix(" %");

    QDoubleSpinBox* spinLuz = new QDoubleSpinBox(&dialog);
    spinLuz->setRange(0.0, 24.0);
    spinLuz->setValue(6.0);
    spinLuz->setSuffix(" hrs");

    QDoubleSpinBox* spinDist = new QDoubleSpinBox(&dialog);
    spinDist->setRange(0.0, 10.0);
    spinDist->setValue(0.5);
    spinDist->setSingleStep(0.1);
    spinDist->setSuffix(" m");

    QHBoxLayout* fotoLayout = new QHBoxLayout();
    QLineEdit* editFoto = new QLineEdit(&dialog);
    editFoto->setReadOnly(true);
    editFoto->setPlaceholderText("Sin foto seleccionada");
    QPushButton* btnFoto = new QPushButton("Buscar...", &dialog);
    fotoLayout->addWidget(editFoto);
    fotoLayout->addWidget(btnFoto);

    connect(btnFoto, &QPushButton::clicked, &dialog, [&]() {
        QString ruta = QFileDialog::getOpenFileName(&dialog, "Seleccionar Foto de la Planta", "", "Imagenes (*.png *.jpg *.jpeg *.bmp)");
        if (!ruta.isEmpty()) {
            editFoto->setText(ruta);
        }
    });

    form->addRow("Nombre:", editNombre);
    form->addRow("Especie:", editEspecie);
    form->addRow("Orientacion:", comboOri);
    form->addRow("Humedad Inicial:", spinHumedad);
    form->addRow("Umbral Critico:", spinUmbral);
    form->addRow("Horas de Luz:", spinLuz);
    form->addRow("Distancia Ventana:", spinDist);
    form->addRow("Foto:", fotoLayout);

    QDialogButtonBox* botones = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel, &dialog);
    form->addRow(botones);

    connect(botones, &QDialogButtonBox::accepted, &dialog, &QDialog::accept);
    connect(botones, &QDialogButtonBox::rejected, &dialog, &QDialog::reject);

    if (dialog.exec() == QDialog::Accepted) {
        QString nombre = editNombre->text().trimmed();
        QString especie = editEspecie->text().trimmed();
        if (nombre.isEmpty() || especie.isEmpty()) {
            QMessageBox::warning(this, "Datos incompletos", "Debes ingresar nombre y especie.");
            return;
        }

        OrientacionVentana ori = OrientacionVentana::NORTE;
        if (comboOri->currentIndex() == 1) ori = OrientacionVentana::OESTE;
        else if (comboOri->currentIndex() == 2) ori = OrientacionVentana::ESTE;
        else if (comboOri->currentIndex() == 3) ori = OrientacionVentana::SUR;

        QString rutaFoto = editFoto->text();
        QString rutaRelativa = "";
        if (!rutaFoto.isEmpty()) {
            QDir().mkpath("fotos");
            QFileInfo info(rutaFoto);
            rutaRelativa = "fotos/" + info.fileName();
            if (QFileInfo(rutaFoto).absoluteFilePath() != QFileInfo(rutaRelativa).absoluteFilePath()) {
                if (QFile::exists(rutaRelativa)) {
                    QFile::remove(rutaRelativa);
                }
                QFile::copy(rutaFoto, rutaRelativa);
            }
        }

        gestor->agregarPlanta(new Planta(
            nombre.toStdString(),
            especie.toStdString(),
            static_cast<float>(spinHumedad->value()),
            static_cast<float>(spinUmbral->value()),
            ori,
            static_cast<float>(spinLuz->value()),
            static_cast<float>(spinDist->value()),
            rutaRelativa.toStdString()
            ));
        gestor->guardarEnArchivo("inventario.txt");
        actualizarListaWidget();
    }
}

int MainWindow::obtenerIndiceRealSeleccionado() const {
    QListWidgetItem* item = listaPlantasWidget->currentItem();
    if (item == nullptr) return -1;
    return item->data(Qt::UserRole).toInt();
}

void MainWindow::onFiltroCambiado() {
    actualizarListaWidget();
    actualizarDetalle(obtenerIndiceRealSeleccionado());
}

void MainWindow::onSimularTiempo() {
    bool ok;
    double dias = QInputDialog::getDouble(this, "Simular Tiempo", "Dias a simular:", 1.0, 0.1, 30.0, 1, &ok);
    if (ok && dias > 0) {
        gestor->simularPasoTiempoTodos(dias, factorClimaActual);
        gestor->guardarEnArchivo("inventario.txt");
        actualizarListaWidget();
        actualizarDetalle(obtenerIndiceRealSeleccionado());
    }
}

void MainWindow::onActualizarFoto() {
    int indice = obtenerIndiceRealSeleccionado();
    if (indice >= 0) {
        QString rutaFoto = QFileDialog::getOpenFileName(this, "Seleccionar Foto de la Planta", "", "Imagenes (*.png *.jpg *.jpeg *.bmp)");
        if (!rutaFoto.isEmpty()) {
            QDir().mkpath("fotos");
            QFileInfo info(rutaFoto);
            QString rutaRelativa = "fotos/" + info.fileName();
            if (QFileInfo(rutaFoto).absoluteFilePath() != QFileInfo(rutaRelativa).absoluteFilePath()) {
                if (QFile::exists(rutaRelativa)) {
                    QFile::remove(rutaRelativa);
                }
                QFile::copy(rutaFoto, rutaRelativa);
            }

            Planta* p = gestor->obtenerPlanta(indice);
            if (p != nullptr) {
                p->setRutaImagen(rutaRelativa.toStdString());
                gestor->guardarEnArchivo("inventario.txt");
                actualizarListaWidget();
                actualizarDetalle(obtenerIndiceRealSeleccionado());
            }
        }
    }
}