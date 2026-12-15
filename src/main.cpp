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

int main() {
    sf::RenderWindow ventana(sf::VideoMode({1000, 520}), L"Simulador S.O. - Configuración");
    ventana.setFramerateLimit(60);

    sf::Font fuente;
    if (!fuente.openFromFile("C:/Windows/Fonts/arial.ttf")) {
        std::cout << "Error al cargar la fuente \n";
        return 1;
    }
    
   
}