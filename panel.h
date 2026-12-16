#ifndef PANEL_H
#define PANEL_H

#include <string>
#include "graficos.h"
#include "tipos.h"


struct Iconos {
    sf::Texture lleno, gato, puerta, basura;
    bool cargados = false;
};
bool cargarIconos(Iconos& iconos, const std::string& carpeta = "assets/img/");


struct DatosPanel {
    int ciclo = 0;
    int terminados = 0;
    long long sumaAtencion = 0;       
    double ocupacionPromedio = 0.0;   

    bool hayEspera = false;           
    Bloque enEspera{0, 0, 0, 0};      

    bool hayEjecucion = false;        
    Bloque enEjecucion{0, 0, 0, 0};

    bool hayEntrada = false;          
    Bloque entrada{0, 0, 0, 0};

    bool hayDescarga = false;         
    Bloque descarga{0, 0, 0, 0};

    bool pausado = false;
    int velMs = 1000;                 
};


void dibujarPanel(sf::RenderTarget& t, const Fuentes& f, const Iconos& iconos,
                  const DatosPanel& d, sf::FloatRect area);


enum class AccionPanel { Ninguna, Pausa, MasRapido, MasLento, Terminar };
AccionPanel accionDeEvento(const sf::Event& evento);

// Misma regla que mainRR.cpp: -100 ms mas rapido, +100 ms mas lento (entre 50 y 5000).
int ajustarVelocidad(int velMs, AccionPanel accion);

#endif
