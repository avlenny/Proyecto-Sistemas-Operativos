// Simulacion con interfaz grafica. Es el ciclo de mainRR.cpp, paso por paso, pero dibujando
// con SFML en vez de usar conio/Sleep. Usa tal cual memoria.cpp, planificador.cpp, interfaz.cpp
// y generadorPro.cpp; lo unico nuevo es llenar DatosPanel con lo que ocurre en cada ciclo.
#include <algorithm>
#include <iostream>
#include <optional>
#include <string>
#include <vector>
#include "graficos.h"
#include "panel.h"
#include "tipos.h"

// Un ciclo de la simulacion. Mismo orden que mainRR.cpp:
// 1) intenta colocar el proceso pendiente  2) turno de Round Robin  3) estadisticas.
struct Simulacion {
    Config cfg;
    int ciclo = 0, siguienteId = 1, terminados = 0;
    long long sumaAtencion = 0;
    double sumaOcupacion = 0;
    Bloque pendiente{0, 0, 0, 0};
    DatosPanel datos;

    explicit Simulacion(const Config& c) : cfg(c) {
        iniciarMemoria(cfg.memoriaKB);
        rrLimpiar();
        pendiente = genProceso(cfg, siguienteId++, ciclo);
        datos.velMs = cfg.velMs;
    }

    void paso() {
        ciclo++;
        // El panel muestra solo lo que pasa en ESTE ciclo; asi nunca contradice a la cola.
        datos.hayEntrada = datos.hayEspera = datos.hayEjecucion = datos.hayDescarga = false;

        if (colocarProceso(pendiente, cfg.algoritmo)) {
            pendiente.cicloEntrada = ciclo;
            rrAgregar(pendiente);
            mostrarEntrada(pendiente);
            mostrarMemoria();
            datos.hayEntrada = true;
            datos.entrada = pendiente;
            pendiente = genProceso(cfg, siguienteId++, ciclo);
        } else {
            mostrarEspera(pendiente);
            datos.hayEspera = true;        // memoria sin hueco para este proceso: LLENO!!
            datos.enEspera = pendiente;
        }

        // rrAtender saca al primero de la cola, asi que se copia antes del turno
        const bool hayAtendido = !rrLista().empty();
        Bloque atendido{0, 0, 0, 0};
        if (hayAtendido) atendido = rrLista().front();

        int tiempoAtencion = 0;
        const bool termino = rrAtender(cfg.quantum, ciclo, tiempoAtencion);
        if (termino) {
            terminados++;
            sumaAtencion += tiempoAtencion;
        }

        if (hayAtendido) {
            datos.hayEjecucion = true;
            datos.enEjecucion = atendido;
            datos.enEjecucion.cuanto -= std::min(cfg.quantum, atendido.cuanto);   // restante tras el turno
            datos.hayDescarga = termino;   // si termino, rrAtender ya lo saco de la cola y de la memoria
            if (termino) datos.descarga = atendido;
        }

        mostrarMemoria();
        sumaOcupacion += memoriaOcupadaKB() * 100.0 / cfg.memoriaKB;

        datos.ciclo = ciclo;
        datos.terminados = terminados;
        datos.sumaAtencion = sumaAtencion;
        datos.ocupacionPromedio = sumaOcupacion / ciclo;
    }
};

static bool cargarFuente(sf::Font& fuente, const std::vector<std::string>& rutas) {
    for (const std::string& ruta : rutas)
        if (fuente.openFromFile(ruta)) return true;
    return false;
}

int main() {
    Fuentes fuentes;
    if (!cargarFuente(fuentes.normal, {"assets/fonts/Nunito-Regular.ttf", "C:/Windows/Fonts/segoeui.ttf",
                      "C:/Windows/Fonts/arial.ttf", "/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf"}) ||
        !cargarFuente(fuentes.negrita, {"assets/fonts/Nunito-Bold.ttf", "C:/Windows/Fonts/segoeuib.ttf",
                      "C:/Windows/Fonts/arialbd.ttf", "/usr/share/fonts/truetype/dejavu/DejaVuSans-Bold.ttf"})) {
        std::cout << "No se pudieron cargar las fuentes. Ejecuta el programa desde la carpeta del proyecto.\n";
        return 1;
    }
    Iconos iconos;
    if (!cargarIconos(iconos)) std::cout << "Faltan iconos en assets/img/ (se dibuja sin ellos).\n";

    // Aqui se conecta la pantalla de configuracion (main.cpp) cuando pedirConfig() exista.
    // Mientras tanto se usan los valores por defecto de tipos.h.
    Config cfg;
    cfg.velMs = 1000;
    Simulacion sim(cfg);

    const float ANCHO = 1000.f, ALTO = 1000.f;
    const sf::FloatRect AREA_PANEL({30.f, 183.f}, {945.f, 767.f});

    sf::ContextSettings ajustes;
    ajustes.antiAliasingLevel = 4;
    sf::RenderWindow ventana(sf::VideoMode({static_cast<unsigned>(ANCHO), static_cast<unsigned>(ALTO)}),
                             L"Simulador S.O.", sf::Style::Titlebar | sf::Style::Close,
                             sf::State::Windowed, ajustes);
    ventana.setFramerateLimit(60);
    ventana.setKeyRepeatEnabled(false);

    sf::Clock reloj;
    float acumulado = static_cast<float>(sim.datos.velMs);   // el primer ciclo corre de inmediato
    while (ventana.isOpen()) {
        while (const std::optional evento = ventana.pollEvent()) {
            if (evento->is<sf::Event::Closed>()) {
                ventana.close();
                continue;
            }
            const AccionPanel a = accionDeEvento(*evento);
            if (a == AccionPanel::Pausa) sim.datos.pausado = !sim.datos.pausado;
            else if (a == AccionPanel::Terminar) ventana.close();
            else sim.datos.velMs = ajustarVelocidad(sim.datos.velMs, a);
        }
        if (!ventana.isOpen()) break;

        const float dt = reloj.restart().asSeconds() * 1000.f;
        if (!sim.datos.pausado) acumulado += dt;
        if (acumulado >= sim.datos.velMs) {
            sim.paso();
            acumulado = 0.f;
        }

        ventana.clear(Paleta::Crema);
        // Franja de arriba (y = 0 a 183): aqui se llama dibujarMemoria(...) de quien dibuja la memoria.
        dibujarPanel(ventana, fuentes, iconos, sim.datos, AREA_PANEL);
        ventana.display();
    }

    if (sim.ciclo > 0)
        mostrarEstadisticas(sim.ciclo, sim.terminados, sim.sumaAtencion, sim.sumaOcupacion / sim.ciclo);
    return 0;
}
