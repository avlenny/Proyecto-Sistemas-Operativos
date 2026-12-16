#include <SFML/Graphics.hpp>
#include <iostream>
#include <optional>
#include <string>
#include <algorithm>
#include <cmath>
#include <sstream>
#include <iomanip>
#include "tipos.h"

namespace Paleta {
    const sf::Color Crema(249, 245, 234);
    const sf::Color CremaOscuro(247, 221, 212);
    const sf::Color Hueco(247, 196, 188);
    const sf::Color Coral(234, 84, 85);
    const sf::Color Naranja(239, 123, 62);
    const sf::Color Pizarra(44, 64, 89);
    const sf::Color Marino(1, 43, 91);
}

void dibujarTexto(sf::RenderWindow& ventana, sf::Font& fuente, std::wstring texto, int tam, sf::Color color, float x, float y) {
    sf::Text t(fuente, texto, tam);
    t.setFillColor(color);
    sf::FloatRect medidas = t.getLocalBounds();
    t.setOrigin({medidas.size.x / 2, tam / 2.f});
    t.setPosition({x, y});
    ventana.draw(t);
}


void dibujarBoton(sf::RenderWindow& ventana, sf::Font& fuente, sf::FloatRect zona, std::wstring texto) { //dibuja el rectangulo con texto en medio
    sf::RectangleShape boton(zona.size);
    boton.setPosition(zona.position);
    boton.setFillColor(sf::Color(1, 43, 91));
    ventana.draw(boton);
    dibujarTexto(ventana, fuente, texto, 24, sf::Color(249,245,235),zona.position.x + zona.size.x / 2, zona.position.y + zona.size.y / 2);
}

// Recuadro con borde y título. Lo usan los 5 paneles de la simulación.
void dibujarPanel(sf::RenderWindow& ventana, sf::Font& fuente, sf::FloatRect zona,
                  std::wstring titulo, sf::Color relleno, bool centrado = false) {
    sf::RectangleShape caja(zona.size);
    caja.setPosition(zona.position);
    caja.setFillColor(relleno);
    caja.setOutlineThickness(-4);
    caja.setOutlineColor(Paleta::Marino);
    ventana.draw(caja);

    sf::Text t(fuente, titulo, 24);
    t.setFillColor(Paleta::Marino);
    if (centrado) {
        t.setOrigin({t.getLocalBounds().size.x / 2.f, 0.f});
        t.setPosition({zona.position.x + zona.size.x / 2.f, zona.position.y + 8});
    } else {
        t.setPosition({zona.position.x + 16, zona.position.y + 8});
    }
    ventana.draw(t);
}

void dibujarMemoria(sf::RenderWindow& ventana,sf::Font& fuente, int totalKB){  //dibuja el rectangulo de la memoria y hace una regla de tres para buscar el balor de b.tam.
    float x = 30, y = 80, ancho = 940, alto = 110;
    for (const Bloque& b : memoriaBloques()){
        float w = ancho * b.tam / totalKB;

        sf::RectangleShape r({w, alto});
        r.setPosition({x, y});
        //r.setFillColor(sf::Color(234, 84, 85));
        sf::Color color = Paleta::Hueco;                   // hueco rosado
        if (b.id != 0) {
            if (b.id % 2 == 0) color = sf::Color(1, 43, 91);   // id par para azul
            else color = sf::Color(234, 84, 85);             // id impar para rojo
        }
        r.setFillColor(color);
        r.setOutlineThickness(-2);
        r.setOutlineColor(sf::Color::Black);
        ventana.draw(r);
        if (w >= 70) {
            std::string nombre = "Libre";
            if (b.id != 0) nombre = "P" + std::to_string(b.id);

            sf::Text t(fuente, nombre + "\n" + std::to_string(b.tam) + " KB", 18);
            t.setPosition({x + 8, y + 35});
            t.setFillColor(b.id == 0 ? sf::Color::Black : sf::Color::White);
            ventana.draw(t);
        }

        x += w;
    }

}

// Banner "LLENO!!" con el gatito. Se muestra cuando el proceso pendiente no cabe en memoria.
// (Basado en bannerLleno.cpp, que nos pasaron; lo integramos en main.cpp)
void dibujarLleno(sf::RenderTarget& t, const sf::Font& fuente, const sf::Texture& gato,
                  sf::FloatRect r, const std::wstring& detalle = L"") {
    // barra coral con borde azul hacia adentro
    sf::RectangleShape barra(r.size);
    barra.setPosition(r.position);
    barra.setFillColor(Paleta::Coral);
    barra.setOutlineColor(Paleta::Marino);
    barra.setOutlineThickness(-4.f);
    t.draw(barra);

    // el título va centrado, o un poco arriba si hay texto de detalle debajo
    const float yTitulo = r.position.y + r.size.y * (detalle.empty() ? 0.5f : 0.40f);
    const unsigned tam = static_cast<unsigned>(r.size.y * 0.41f);

    sf::Text titulo(fuente, L"LLENO!!", tam);
    titulo.setFillColor(Paleta::Marino);
    const sf::FloatRect caja = titulo.getLocalBounds();

    // el gato se agranda con números enteros para que los píxeles se vean nítidos
    const sf::Vector2u n = gato.getSize();
    const float escala = n.y ? std::max(1.f, std::round(r.size.y * 0.52f / n.y)) : 0.f;
    const float anchoGato = n.x * escala, separacion = anchoGato > 0.f ? 14.f : 0.f;

    // texto y gato se centran juntos en la barra
    const float x = r.position.x + r.size.x / 2.f - (caja.size.x + separacion + anchoGato) / 2.f;
    titulo.setOrigin({caja.position.x, tam * 0.66f});
    titulo.setPosition({x, yTitulo});
    t.draw(titulo);

    if (anchoGato > 0.f) {
        sf::Sprite sprite(gato);
        sprite.setScale({escala, escala});
        sprite.setPosition({x + caja.size.x + separacion, yTitulo - n.y * escala / 2.f});
        t.draw(sprite);
    }

    if (!detalle.empty()) {
        const unsigned tamDetalle = static_cast<unsigned>(r.size.y * 0.16f);
        sf::Text sub(fuente, detalle, tamDetalle);
        sub.setFillColor(Paleta::Marino);
        const sf::FloatRect b = sub.getLocalBounds();
        sub.setOrigin({b.position.x + b.size.x / 2.f, tamDetalle * 0.66f});
        sub.setPosition({r.position.x + r.size.x / 2.f, r.position.y + r.size.y * 0.79f});
        t.draw(sub);
    }
}

// escribe texto con su esquina de arriba a la izquierda en (x, y)
void escribir(sf::RenderWindow& ventana, sf::Font& fuente, std::wstring texto, int tam, sf::Color color, float x, float y) {
    sf::Text t(fuente, texto, tam);
    t.setFillColor(color);
    t.setPosition({x, y});
    ventana.draw(t);
}

// 63.4 en vez de 63.400000
std::wstring decimal(double v) {
    std::wostringstream s;
    s << std::fixed << std::setprecision(1) << v;
    return s.str();
}

// Panel "Cola Round Robin": una tarjeta por proceso, la primera (la siguiente en atenderse) en naranja
void dibujarCola(sf::RenderWindow& ventana, sf::Font& fuente, sf::FloatRect zona) {
    const auto& cola = rrLista();
    const float ancho = 140, alto = 80, hueco = 12;
    for (std::size_t i = 0; i < cola.size() && i < 6; i++) {
        const Bloque& p = cola[i];
        const float x = zona.position.x + 16 + i * (ancho + hueco);
        const float y = zona.position.y + 50;

        sf::RectangleShape carta({ancho, alto});
        carta.setPosition({x, y});
        carta.setFillColor(i == 0 ? Paleta::Hueco : Paleta::Crema);
        carta.setOutlineThickness(-3);
        carta.setOutlineColor(Paleta::Marino);
        ventana.draw(carta);

        escribir(ventana, fuente, L"P" + std::to_wstring(p.id) + L" - " + std::to_wstring(p.tam) + L" KB",
                 16, Paleta::Marino, x + 10, y + 8);

        // una marquita por cada unidad de cuanto que le queda (máximo 10)
        for (int k = 0; k < std::min(p.cuanto, 10); k++) {
            sf::RectangleShape marca({4, 16});
            marca.setPosition({x + 12 + k * 12, y + 44});
            marca.setFillColor(Paleta::Coral);
            ventana.draw(marca);
        }
    }
}

// Panel "En ejecución", parte de arriba: el proceso atendido y su cuanto antes -> después
void dibujarEjecucion(sf::RenderWindow& ventana, sf::Font& fuente, sf::FloatRect zona,
                      bool hayEjec, const Bloque& p, int antes, int despues) {
    sf::RectangleShape carta({zona.size.x - 40, 120});
    carta.setPosition({zona.position.x + 20, zona.position.y + 50});
    carta.setFillColor(Paleta::Crema);
    carta.setOutlineThickness(-3);
    carta.setOutlineColor(Paleta::Marino);
    ventana.draw(carta);

    const float x = zona.position.x + 40, y = zona.position.y + 50;
    if (!hayEjec) {
        escribir(ventana, fuente, L"Esperando procesos...", 20, Paleta::Pizarra, x, y + 45);
        return;
    }
    escribir(ventana, fuente, L"Proceso " + std::to_wstring(p.id) + L" - " + std::to_wstring(p.tam) + L" KB",
             26, Paleta::Marino, x, y + 18);
    escribir(ventana, fuente, L"Cuanto: " + std::to_wstring(antes) + L" -> " + std::to_wstring(despues),
             24, Paleta::Coral, x, y + 65);
}

// Panel "En ejecución", parte de abajo: 4 estadísticas, nombre a la izquierda y valor a la derecha
void dibujarEstadisticas(sf::RenderWindow& ventana, sf::Font& fuente, sf::FloatRect zona,
                         int ciclo, int terminados, double ocupacion, double atencion) {
    const std::wstring filas[4][2] = {
        {L"Ciclo", std::to_wstring(ciclo)},
        {L"Procesos terminados", std::to_wstring(terminados)},
        {L"Ocupación promedio", decimal(ocupacion) + L" %"},
        {L"Atención media", decimal(atencion) + L" ciclos"}};
    for (int i = 0; i < 4; i++) {
        const float y = zona.position.y + 60 + i * 30;
        escribir(ventana, fuente, filas[i][0], 18, Paleta::Pizarra, zona.position.x + 24, y);

        sf::Text valor(fuente, filas[i][1], 18);
        valor.setFillColor(Paleta::Marino);
        valor.setPosition({zona.position.x + zona.size.x - 24 - valor.getLocalBounds().size.x, y});
        ventana.draw(valor);
    }
}

// Texto fijo que ocupa el lugar de las estadísticas mientras la simulación corre
void dibujarInstrucciones(sf::RenderWindow& ventana, sf::Font& fuente, sf::FloatRect zona) {
    const float x = zona.position.x + 24, y = zona.position.y + 200;
    escribir(ventana, fuente, L"Con Esc se para la simulación", 20, Paleta::Marino, x, y);
    escribir(ventana, fuente, L"y para ir más rápido o lento", 20, Paleta::Marino, x, y + 32);
    escribir(ventana, fuente, L"se usa + o -", 20, Paleta::Marino, x, y + 64);
}

// Cuadro con las estadísticas finales, aparte. Solo se dibuja cuando la simulación está detenida
void dibujarResumen(sf::RenderWindow& ventana, sf::Font& fuente,
                    int ciclo, int terminados, double ocupacion, double atencion) {
    sf::RectangleShape velo({1000, 760});              // capa azul semitransparente sobre todo
    velo.setFillColor(sf::Color(1, 43, 91, 110));
    ventana.draw(velo);

    sf::FloatRect zona({250, 250}, {500, 250});
    dibujarPanel(ventana, fuente, zona, L"Simulación detenida", Paleta::Crema, true);
    dibujarEstadisticas(ventana, fuente, zona, ciclo, terminados, ocupacion, atencion);
    escribir(ventana, fuente, L"Cierra la ventana para salir", 16, Paleta::Pizarra,
             zona.position.x + 24, zona.position.y + 205);
}

// Paneles "Entra" y "Descarga": la misma tarjeta con datos distintos
void dibujarTarjeta(sf::RenderWindow& ventana, sf::Font& fuente, sf::FloatRect zona,
                    bool hay, const Bloque& p, std::wstring detalle) {
    sf::RectangleShape carta({220, 80});
    carta.setPosition({zona.position.x + 130, zona.position.y + 55});
    carta.setFillColor(Paleta::CremaOscuro);
    carta.setOutlineThickness(-3);
    carta.setOutlineColor(Paleta::Marino);
    ventana.draw(carta);

    const float x = zona.position.x + 145, y = zona.position.y + 55;
    if (!hay) {
        escribir(ventana, fuente, L"Nada en este ciclo", 16, Paleta::Pizarra, x, y + 28);
        return;
    }
    escribir(ventana, fuente, L"P" + std::to_wstring(p.id) + L" - " + std::to_wstring(p.tam) + L" KB",
             22, Paleta::Marino, x, y + 10);
    escribir(ventana, fuente, detalle, 16, Paleta::Pizarra, x, y + 46);
}

int main() {
    sf::RenderWindow ventana(sf::VideoMode({1000, 520}), L"Simulador S.O. - Configuración");
    ventana.setFramerateLimit(60);

    sf::Font fuente;
    if (!fuente.openFromFile("C:/Windows/Fonts/arial.ttf")) {
        std::cout << "Error al cargar la fuente \n";
        return 1;
    }
    
   std::wstring titulos[5] = {
        L"¿Qué algoritmo de colocación quieres usar?", L"Tamaño de la memoria", L"Cuanto del sistema", L"Tamaño de un proceso (KB)", L"¿Cuánto cuanto puede necesitar un proceso?"};

    sf::FloatRect botonPrimer({240, 220}, {240, 100});
    sf::FloatRect botonPeor({520, 220}, {240, 100});
    sf::FloatRect boton1MB({110, 220}, {220, 100});
    sf::FloatRect boton4MB({390, 220}, {220, 100});
    sf::FloatRect boton8MB({670, 220}, {220, 100});
    sf::FloatRect botonContinuar({400, 340}, {200, 50});
    sf::FloatRect botonAtras({40, 440}, {140, 45});
    sf::FloatRect panelMemoria({20, 20},   {960, 220});
    sf::FloatRect panelRR     ({20, 250},  {960, 150});
    sf::FloatRect panelEjec   ({20, 410},  {470, 330});
    sf::FloatRect panelEntra  ({500, 410}, {480, 160});
    sf::FloatRect panelDesc   ({500, 580}, {480, 160});

    Config cfg;
    int ciclo = 0, siguienteId = 1;
    int pregunta = 0;
    Bloque pendiente{};
    sf::Clock reloj;   
    std::wstring escrito;  
    std::wstring error;
    bool terminado = false;
    bool detenida = false;     // NUEVO: true cuando se paró con Esc
    bool noCupo = false;
    sf::Clock relojLleno;
    sf::Texture gato;
    if (!gato.loadFromFile("assets/img/lleno.png")) {
        std::cout << "No se encontro assets/img/lleno.png\n";
    }

    // datos para los paneles de la simulación
    int terminados = 0;                // procesos que ya acabaron
    long long sumaAtencion = 0;        // suma de los ciclos que tardó cada terminado
    double sumaOcupacion = 0;          // suma del % de memoria ocupada de cada ciclo
    bool hayEjec = false;              // ¿ya se atendió alguno?
    Bloque enEjec{};                   // el proceso que se atendió en este ciclo
    int cuantoAntes = 0, cuantoDespues = 0;   // para mostrar "cuanto: 6 -> 3"
    bool hayEntra = false;
    Bloque entro{};                    // el último que entró a la memoria
    bool hayDesc = false;
    Bloque salio{};                    // el último que terminó y se descargó

    while (ventana.isOpen()) {
        bool confirmar = false;   
        bool regresar = false;    

        while (const std::optional evento = ventana.pollEvent()) {
            if (evento->is<sf::Event::Closed>()) {
                ventana.close();
            }

            // Numeros del teclado
            if (const auto* letra = evento->getIf<sf::Event::TextEntered>()) {
                if (pregunta >= 2 && letra->unicode >= '0' && letra->unicode <= '9' && escrito.size() < 5) {
                    escrito += static_cast<wchar_t>(letra->unicode);
                }
                if (terminado && !detenida) {                          // NUEVO
                    if (letra->unicode == '+')
                        cfg.velMs = std::max(100, cfg.velMs - 100);    // menos ms por ciclo = más rápido
                    if (letra->unicode == '-')
                        cfg.velMs = std::min(5000, cfg.velMs + 100);   // más ms por ciclo = más lento
                }
            }

            // Teclas especiales
            if (const auto* tecla = evento->getIf<sf::Event::KeyPressed>()) {
                if (tecla->scancode == sf::Keyboard::Scancode::Backspace && !escrito.empty()) {
                    escrito.pop_back();
                }
                if (tecla->scancode == sf::Keyboard::Scancode::Enter ||
                    tecla->scancode == sf::Keyboard::Scancode::NumpadEnter) {
                    confirmar = true;
                }
                if (tecla->scancode == sf::Keyboard::Scancode::Escape) {
                    regresar = true;
                    if (terminado) detenida = true;
                }
            }

            // Clics del mouse
            if (const auto* clic = evento->getIf<sf::Event::MouseButtonPressed>()) {
                if (clic->button != sf::Mouse::Button::Left) {
                    continue;
                }
                sf::Vector2f mouse(clic->position);

                if (botonAtras.contains(mouse)) {
                    regresar = true;
                } else if (pregunta == 0) {
                    if (botonPrimer.contains(mouse)) {
                        cfg.algoritmo = PRIMER_AJUSTE;
                        pregunta = 1;
                    } else if (botonPeor.contains(mouse)) {
                        cfg.algoritmo = PEOR_AJUSTE;
                        pregunta = 1;
                    }
                } else if (pregunta == 1) {
                    if (boton1MB.contains(mouse)) {
                        cfg.memoriaKB = 1024;
                        pregunta = 2;
                    } else if (boton4MB.contains(mouse)) {
                        cfg.memoriaKB = 4096;
                        pregunta = 2;
                    } else if (boton8MB.contains(mouse)) {
                        cfg.memoriaKB = 8192;
                        pregunta = 2;
                    }
                } else if (botonContinuar.contains(mouse)) {
                    confirmar = true;
                }
            }
        }

        //if (regresar && pregunta > 0) { esto lo cambio para que el programa no detecte clicks despues de ya haber contestado
        if (regresar && pregunta > 0 && !terminado) {
            pregunta--;
            escrito = L"";
            error = L"";
        }

        int maximo = 100;
        if (pregunta == 3) {
            maximo = cfg.memoriaKB;
        }

        //if (confirmar && pregunta >= 2) { //guardo el número que se escribe
        if (confirmar && pregunta >= 2 && !terminado) {
            int valor = 0;
            if (!escrito.empty()) {
                valor = std::stoi(escrito);
            }

            if (valor < 1 || valor > maximo) {
                error = L"Valor no válido";
            } else {
                if (pregunta == 2) {
                    cfg.quantum = valor;
                } else if (pregunta == 3) {
                    cfg.maxTam = valor;
                } else {
                    cfg.maxCuanto = valor;
                    terminado = true;
                    ventana.create(sf::VideoMode({1000, 760}), L"Simulador S.O.");
                    ventana.setFramerateLimit(60);
                    //ventana.close();
                    //cambie este para que la bentana no se cerrara y la sigamos usando para mostrar la memoria
                    iniciarMemoria(cfg.memoriaKB); //esto es la memoria vacia del tamano que puse
                    rrLimpiar();
                    pendiente = genProceso(cfg, siguienteId++, 0);
                    reloj.restart();
                    //prepara la simulacion
                }
                pregunta++;
                escrito = L"";
                error = L"";
            }
        }

        if (!ventana.isOpen()) {
            break;
        }

        // Dibujar la pantalla
        ventana.clear(terminado ? Paleta::Crema : sf::Color::White);
        if (terminado) {
                if (!detenida && reloj.getElapsedTime().asMilliseconds() >= cfg.velMs) {
                reloj.restart();
                ciclo++;
                hayEntra = false;  hayDesc = false;   // los paneles muestran solo lo de ESTE ciclo

                if (colocarProceso(pendiente, cfg.algoritmo)) {
                    noCupo = false;
                    pendiente.cicloEntrada = ciclo;
                    rrAgregar(pendiente);
                    entro = pendiente;               // NUEVO: recordar quién entró
                    hayEntra = true;                 // NUEVO
                    pendiente = genProceso(cfg, siguienteId++, ciclo);
                } else {
                    if (!noCupo) relojLleno.restart();
                    noCupo = true;
                }

                // NUEVO: guardar quién se va a atender ANTES de llamar a rrAtender,
                // porque rrAtender lo saca del frente de la cola
                if (!rrLista().empty()) {
                    enEjec = rrLista().front();
                    hayEjec = true;
                    cuantoAntes = enEjec.cuanto;
                    cuantoDespues = cuantoAntes - std::min(cfg.quantum, cuantoAntes);
                } else {
                    hayEjec = false;
                }

                int tiempo = 0;
                if (rrAtender(cfg.quantum, ciclo, tiempo)) {   // CAMBIADO: ahora sí usamos el resultado
                    terminados++;                              // true = el proceso terminó
                    sumaAtencion += tiempo;
                    salio = enEjec;
                    hayDesc = true;
                }
                sumaOcupacion += memoriaOcupadaKB() * 100.0 / cfg.memoriaKB;   // NUEVO
                }

            dibujarPanel(ventana, fuente, panelMemoria, L"Memoria (" + std::to_wstring(cfg.memoriaKB) + L" KB)", Paleta::CremaOscuro, true);
            dibujarPanel(ventana, fuente, panelRR,      L"Cola Round Robin (" + std::to_wstring(rrLista().size()) + L")", Paleta::CremaOscuro);
            dibujarPanel(ventana, fuente, panelEjec,    L"En ejecución",      Paleta::CremaOscuro);
            dibujarPanel(ventana, fuente, panelEntra,   L"Entra",             Paleta::Hueco);
            dibujarPanel(ventana, fuente, panelDesc,    L"Descarga",          Paleta::Hueco);

            if (noCupo && relojLleno.getElapsedTime().asSeconds() < 3.f) {
                dibujarLleno(ventana, fuente, gato, sf::FloatRect({30, 80}, {940, 110}),
                 L"P" + std::to_wstring(pendiente.id) + L" - " +
                 std::to_wstring(pendiente.tam) + L" KB - no cabe en memoria");
            } else {
                dibujarMemoria(ventana, fuente, cfg.memoriaKB);
            }

            dibujarTexto(ventana, fuente, L"0", 18, Paleta::Marino, 36, 205);
            dibujarTexto(ventana, fuente, std::to_wstring(cfg.memoriaKB), 18, Paleta::Marino, 955, 205);

            dibujarCola(ventana, fuente, panelRR);
            dibujarEjecucion(ventana, fuente, panelEjec, hayEjec, enEjec, cuantoAntes, cuantoDespues);
            dibujarInstrucciones(ventana, fuente, panelEjec);                 
            dibujarTarjeta(ventana, fuente, panelEntra, hayEntra, entro, L"Cuanto: " + std::to_wstring(entro.cuanto));
            dibujarTarjeta(ventana, fuente, panelDesc, hayDesc, salio, L"memoria liberada");
            if (detenida){
                dibujarResumen(ventana, fuente, ciclo, terminados, ciclo > 0 ? sumaOcupacion / ciclo : 0.0, terminados > 0 ? (double)sumaAtencion / terminados : 0.0);
            }
            ventana.display();
            continue;
        }

        dibujarTexto(ventana, fuente, L"Pregunta " + std::to_wstring(pregunta + 1) + L" de 5",
                     20, sf::Color::Black, 500, 60);
        dibujarTexto(ventana, fuente, titulos[pregunta], 32, sf::Color::Black, 500, 130);

        if (pregunta == 0) {
            dibujarBoton(ventana, fuente, botonPrimer, L"Primer ajuste");
            dibujarBoton(ventana, fuente, botonPeor, L"Peor ajuste");
        } else if (pregunta == 1) {
            dibujarBoton(ventana, fuente, boton1MB, L"1 MB");
            dibujarBoton(ventana, fuente, boton4MB, L"4 MB");
            dibujarBoton(ventana, fuente, boton8MB, L"8 MB");
        } else {
            int limite = (pregunta == 3) ? cfg.memoriaKB : 100;
            dibujarTexto(ventana, fuente, L"Escribe un número del 1 al " + std::to_wstring(limite),
                         18, sf::Color::Black, 500, 185);

            sf::RectangleShape cuadro({260, 60});
            cuadro.setPosition({370, 220});
            cuadro.setOutlineColor(sf::Color::Black);
            cuadro.setOutlineThickness(2);
            ventana.draw(cuadro);

            dibujarTexto(ventana, fuente, escrito, 30, sf::Color::Black, 500, 250);
            dibujarTexto(ventana, fuente, error, 18, sf::Color::Red, 500, 310);
            dibujarBoton(ventana, fuente, botonContinuar, L"Continuar");
        }

        if (pregunta > 0) {
            dibujarBoton(ventana, fuente, botonAtras, L"Atrás");
        }

        ventana.display();

        
    }

}
