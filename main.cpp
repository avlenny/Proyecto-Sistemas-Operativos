#include <SFML/Graphics.hpp>
#include <iostream>
#include <optional>
#include <string>
#include "tipos.h"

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

void dibujarMemoria(sf::RenderWindow& ventana,sf::Font& fuente, int totalKB){  //dibuja el rectangulo de la memoria y hace una regla de tres para buscar el balor de b.tam.
    float x = 30, y = 150, ancho = 940, alto = 120;
    for (const Bloque& b : memoriaBloques()){
        float w = ancho * b.tam / totalKB;

        sf::RectangleShape r({w, alto});
        r.setPosition({x, y});
        //r.setFillColor(sf::Color(234, 84, 85));
        sf::Color color(232, 224, 204);                    // hueco para beige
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

    Config cfg;
    int ciclo = 0, siguienteId = 1;
    int pregunta = 0;
    Bloque pendiente{};
    sf::Clock reloj;   
    std::wstring escrito;  
    std::wstring error;
    bool terminado = false;
    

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
        ventana.clear(sf::Color::White);
        if (terminado) {
            if (reloj.getElapsedTime().asMilliseconds() >= cfg.velMs) {
                reloj.restart();
                ciclo++;

                if (colocarProceso(pendiente, cfg.algoritmo)) {
                    pendiente.cicloEntrada = ciclo;
                    rrAgregar(pendiente);
                    pendiente = genProceso(cfg, siguienteId++, ciclo);
                }

                int tiempo = 0;
                rrAtender(cfg.quantum, ciclo, tiempo);
            }

            dibujarTexto(ventana, fuente, L"Memoria", 28, sf::Color::Black, 500, 80);
            dibujarMemoria(ventana, fuente, cfg.memoriaKB);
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