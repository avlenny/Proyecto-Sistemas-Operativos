#include "graficos.h"
#include <algorithm>
#include <cmath>
#include <sstream>

namespace {
class RectRedondeado : public sf::Shape {
public:
    RectRedondeado(sf::Vector2f tam, float radio) : m_tam(tam), m_radio(radio) { update(); }
    std::size_t getPointCount() const override { return 4 * (SEG + 1); }
    sf::Vector2f getPoint(std::size_t i) const override {
        const std::size_t esquina = i / (SEG + 1);   // 0 arriba-izq, sigue en sentido horario
        const float r = std::min({m_radio, m_tam.x / 2.f, m_tam.y / 2.f});
        const float rad = (180.f + 90.f * esquina + 90.f * (i % (SEG + 1)) / SEG) * 3.14159265f / 180.f;
        const float x = (esquina == 1 || esquina == 2) ? m_tam.x - r : r;
        const float y = (esquina >= 2) ? m_tam.y - r : r;
        return {x + r * std::cos(rad), y + r * std::sin(rad)};
    }
private:
    static constexpr std::size_t SEG = 8;   // segmentos por esquina
    sf::Vector2f m_tam;
    float m_radio;
};
}

void dibujarRect(sf::RenderTarget& t, sf::Vector2f pos, sf::Vector2f tam, float radio,
                 sf::Color relleno, sf::Color borde, float grosor) {
    RectRedondeado r(tam, radio);
    r.setPosition(pos);
    r.setFillColor(relleno);
    r.setOutlineColor(borde);
    r.setOutlineThickness(grosor);
    t.draw(r);
}

void dibujarTexto(sf::RenderTarget& t, const sf::Font& fuente, const std::wstring& s,
                  unsigned tam, sf::Color color, sf::Vector2f pos, Alin alin) {
    sf::Text txt(fuente, s, tam);
    txt.setFillColor(color);
    const sf::FloatRect b = txt.getLocalBounds();
    float ox = 0.f;
    if (alin == Alin::Centro) ox = b.position.x + b.size.x / 2.f;
    if (alin == Alin::Derecha) ox = b.position.x + b.size.x;
    txt.setOrigin({ox, tam * 0.66f});
    txt.setPosition(pos);
    t.draw(txt);
}

void dibujarLineas(sf::RenderTarget& t, const sf::Font& fuente, const std::wstring& s, unsigned tam,
                   sf::Color color, float x, float yCentro, float interlineado) {
    float y = yCentro - interlineado * std::count(s.begin(), s.end(), L'\n') / 2.f;
    std::wistringstream texto(s);
    for (std::wstring linea; std::getline(texto, linea); y += interlineado)
        dibujarTexto(t, fuente, linea, tam, color, {x, y});
}
