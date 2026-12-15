#ifndef PANEL_H
#define PANEL_H

#include <string>
#include "graficos.h"
#include "tipos.h"

// Iconos pixel-art del panel (assets/img/). Si faltan, el panel se dibuja igual, sin iconos.
struct Iconos {
    sf::Texture lleno, gato, puerta, basura;
    bool cargados = false;
};
bool cargarIconos(Iconos& iconos, const std::string& carpeta = "assets/img/");

// Lo que el panel muestra y que no vive en tipos.h. La cola RR se lee directo con rrLista().
struct DatosPanel {
    int ciclo = 0;
    int terminados = 0;
    long long sumaAtencion = 0;       // suma de ciclos de atencion de los terminados
    double ocupacionPromedio = 0.0;   // en %, ya promediada (sumaOcupacion / ciclo)

    bool hayEspera = false;           // true cuando colocarProceso devolvio false -> "LLENO!!"
    Bloque enEspera{0, 0, 0, 0};      // el proceso que no cabe

    bool hayEjecucion = false;        // proceso que atendio el turno RR de este ciclo
    Bloque enEjecucion{0, 0, 0, 0};

    bool hayEntrada = false;          // proceso que acaba de entrar a memoria
    Bloque entrada{0, 0, 0, 0};

    bool hayDescarga = false;         // proceso que acaba de terminar y se descargo
    Bloque descarga{0, 0, 0, 0};

    bool pausado = false;
    int velMs = 1000;                 // ms que dura un ciclo
};

// Dibuja todo el panel dentro de "area" (recomendado: 945 x 767 px o mas).
void dibujarPanel(sf::RenderTarget& t, const Fuentes& f, const Iconos& iconos,
                  const DatosPanel& d, sf::FloatRect area);

// ---- Teclado ----
// Espacio = pausa, + / flecha arriba = mas rapido, - / flecha abajo = mas lento, Esc o Enter = terminar.
// Llamar con cada evento de pollEvent. Conviene ventana.setKeyRepeatEnabled(false) para que
// mantener Espacio no alterne la pausa muchas veces.
enum class AccionPanel { Ninguna, Pausa, MasRapido, MasLento, Terminar };
AccionPanel accionDeEvento(const sf::Event& evento);

// Misma regla que mainRR.cpp: -100 ms mas rapido, +100 ms mas lento (entre 50 y 5000).
int ajustarVelocidad(int velMs, AccionPanel accion);

#endif
