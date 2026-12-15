#ifndef GRAFICOS_H
#define GRAFICOS_H

// Utilidades de dibujo compartidas por main.cpp, dibujarMemoria y dibujarPanel.
// Son las mismas funciones de main.cpp, sin "static", para poder usarlas desde varios .cpp.

#include <SFML/Graphics.hpp>
#include <string>

namespace Paleta {
    inline const sf::Color Crema(249, 245, 234), Coral(234, 84, 85), Naranja(239, 123, 62),
                           Pizarra(44, 64, 89), Marino(1, 43, 91), Blanco(255, 253, 248),
                           CremaOscuro(232, 224, 204), PizarraClaro(98, 115, 136), Sombra(44, 64, 89, 45);
}

enum class Alin { Izquierda, Centro, Derecha };
struct Fuentes { sf::Font normal, negrita; };

// grosor negativo = el borde va hacia adentro
void dibujarRect(sf::RenderTarget& t, sf::Vector2f pos, sf::Vector2f tam, float radio,
                 sf::Color relleno, sf::Color borde = sf::Color::Transparent, float grosor = 0.f);

// pos es el borde izquierdo, el centro o el borde derecho segun alin
void dibujarTexto(sf::RenderTarget& t, const sf::Font& fuente, const std::wstring& s,
                  unsigned tam, sf::Color color, sf::Vector2f pos, Alin alin = Alin::Centro);

// texto de varias lineas, cada una centrada en x
void dibujarLineas(sf::RenderTarget& t, const sf::Font& fuente, const std::wstring& s, unsigned tam,
                   sf::Color color, float x, float yCentro, float interlineado);

#endif
