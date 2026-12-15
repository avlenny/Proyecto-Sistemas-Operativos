#include "panel.h"
#include <algorithm>
#include <cmath>
#include <iomanip>
#include <sstream>

namespace {

const float BORDE = 4.f;


struct Diseno {
    sf::FloatRect superior;   // caja grande de arriba
    sf::FloatRect banner;     // barra "LLENO!!"
    sf::FloatRect cola;       // franja inferior de la caja grande
    sf::FloatRect ejecucion;  // abajo a la izquierda
    sf::FloatRect entrada;    // abajo a la derecha, arriba
    sf::FloatRect descarga;   // abajo a la derecha, abajo
};

Diseno disenar(sf::FloatRect a) {
    Diseno d;
    const float W = a.size.x, H = a.size.y, x = a.position.x, y = a.position.y;
    const float hSup = H * 0.504f, sepV = H * 0.028f;
    const float yInf = y + hSup + sepV, hInf = H - hSup - sepV;

    d.superior = {{x, y}, {W, hSup}};
    d.banner = {{x + W * 0.0515f, y + hSup * 0.2017f}, {W * 0.894f, hSup * 0.29f}};
    const float yDiv = y + hSup * 0.607f;
    d.cola = {{x, yDiv}, {W, y + hSup - yDiv}};

    const float wIzq = W * 0.4834f, hueco = W * 0.0127f, sepH = H * 0.0157f;
    d.ejecucion = {{x, yInf}, {wIzq, hInf}};
    const float xr = x + wIzq + hueco, wr = W - wIzq - hueco, hr = (hInf - sepH) / 2.f;
    d.entrada = {{xr, yInf}, {wr, hr}};
    d.descarga = {{xr, yInf + hr + sepH}, {wr, hr}};
    return d;
}


void caja(sf::RenderTarget& t, sf::FloatRect r, sf::Color relleno) {
    dibujarRect(t, r.position, r.size, 3.f, relleno, Paleta::Marino, -BORDE);
}

float anchoTexto(const sf::Font& f, const std::wstring& s, unsigned tam) {
    return sf::Text(f, s, tam).getLocalBounds().size.x;
}

std::wstring decimales(double v, int n) {
    std::wostringstream s;
    s << std::fixed << std::setprecision(n) << v;
    return s.str();
}


sf::Vector2f icono(sf::RenderTarget& t, const sf::Texture& tex, sf::Vector2f pos, float altoDeseado) {
    const sf::Vector2u n = tex.getSize();
    if (n.x == 0 || n.y == 0) return {0.f, 0.f};
    const float escala = std::max(1.f, std::round(altoDeseado / n.y));
    sf::Sprite s(tex);
    s.setPosition(pos);
    s.setScale({escala, escala});
    t.draw(s);
    return {n.x * escala, n.y * escala};
}

float anchoIcono(const sf::Texture& tex, float altoDeseado) {
    const sf::Vector2u n = tex.getSize();
    if (n.y == 0) return 0.f;
    return n.x * std::max(1.f, std::round(altoDeseado / n.y));
}

std::wstring datosProceso(const Bloque& p) {
    return L"P" + std::to_wstring(p.id) + L"  ·  " + std::to_wstring(p.tam) + L" KB";
}

//Partes
void dibujarBanner(sf::RenderTarget& t, const Fuentes& f, const Iconos& ic, const DatosPanel& d, sf::FloatRect r) {
    caja(t, r, d.hayEspera ? Paleta::Coral : Paleta::Crema);
    const float cx = r.position.x + r.size.x / 2.f;
    const float yTitulo = r.position.y + r.size.y * 0.40f, ySub = r.position.y + r.size.y * 0.79f;

    if (d.hayEspera) {
        const unsigned tam = 46;
        const float alto = r.size.y * 0.52f, wTexto = anchoTexto(f.negrita, L"LLENO!!", tam);
        const float wIcono = anchoIcono(ic.lleno, alto), sep = wIcono > 0 ? 14.f : 0.f;
        float x = cx - (wTexto + sep + wIcono) / 2.f;
        dibujarTexto(t, f.negrita, L"LLENO!!", tam, Paleta::Marino, {x, yTitulo}, Alin::Izquierda);
        icono(t, ic.lleno, {x + wTexto + sep, yTitulo - alto / 2.f}, alto);
        dibujarTexto(t, f.normal, datosProceso(d.enEspera) + L"  ·  no cabe en memoria", 18,
                     Paleta::Marino, {cx, ySub});
    } else {
        dibujarTexto(t, f.negrita, L"Hay espacio", 40, Paleta::Marino, {cx, yTitulo});
        dibujarTexto(t, f.normal, L"Ningún proceso en espera", 18, Paleta::Pizarra, {cx, ySub});
    }
}

void dibujarCola(sf::RenderTarget& t, const Fuentes& f, sf::FloatRect r) {
    const auto& cola = rrLista();
    const float x0 = r.position.x + 18.f;
    dibujarTexto(t, f.negrita, L"Cola Round Robin (" + std::to_wstring(cola.size()) + L")", 20,
                 Paleta::Marino, {x0, r.position.y + 28.f}, Alin::Izquierda);
    if (cola.empty()) {
        dibujarTexto(t, f.normal, L"Cola vacía", 18, Paleta::PizarraClaro,
                     {r.position.x + r.size.x / 2.f, r.position.y + r.size.y * 0.62f});
        return;
    }

    const float y0 = r.position.y + 50.f, hueco = 10.f;
    const float ch = std::min(90.f, r.size.y - 50.f - 14.f), cw = ch * 0.9f;
    const int cols = std::max(1, static_cast<int>((r.size.x - 36.f + hueco) / (cw + hueco)));
    const int total = static_cast<int>(cola.size());
    const int visibles = total > cols ? cols - 1 : total;

    for (int i = 0; i < visibles; i++) {
        const Bloque& p = cola[i];
        const sf::Vector2f pos(x0 + i * (cw + hueco), y0);
        const bool siguiente = (i == 0);   // el que atiende el proximo turno
        dibujarRect(t, pos, {cw, ch}, 6.f, siguiente ? Paleta::Naranja : Paleta::Crema, Paleta::Marino, -3.f);
        dibujarTexto(t, f.negrita, L"P" + std::to_wstring(p.id), static_cast<unsigned>(ch * 0.34f),
                     Paleta::Marino, {pos.x + cw / 2.f, pos.y + ch * 0.38f});
        dibujarTexto(t, f.normal, L"cuanto " + std::to_wstring(p.cuanto), static_cast<unsigned>(ch * 0.17f),
                     Paleta::Pizarra, {pos.x + cw / 2.f, pos.y + ch * 0.68f});
        if (siguiente)
            dibujarTexto(t, f.negrita, L"siguiente", static_cast<unsigned>(ch * 0.13f), Paleta::Marino,
                         {pos.x + cw / 2.f, pos.y + ch * 0.86f});
    }
    if (visibles < total) {   // no caben todas: ultima tarjeta con el resto
        const sf::Vector2f pos(x0 + visibles * (cw + hueco), y0);
        dibujarRect(t, pos, {cw, ch}, 6.f, Paleta::CremaOscuro, Paleta::Marino, -3.f);
        dibujarTexto(t, f.negrita, L"+" + std::to_wstring(total - visibles), static_cast<unsigned>(ch * 0.34f),
                     Paleta::Marino, {pos.x + cw / 2.f, pos.y + ch / 2.f});
    }
}

void dibujarEjecucion(sf::RenderTarget& t, const Fuentes& f, const DatosPanel& d, sf::FloatRect r) {
    caja(t, r, Paleta::CremaOscuro);
    const float x = r.position.x, y = r.position.y, cx = x + r.size.x / 2.f;
    dibujarTexto(t, f.negrita, L"En ejecución", 24, Paleta::Marino, {x + 16.f, y + 26.f}, Alin::Izquierda);

    if (d.hayEjecucion) {
        dibujarTexto(t, f.negrita, L"P" + std::to_wstring(d.enEjecucion.id), 56, Paleta::Marino, {cx, y + 88.f});
        dibujarTexto(t, f.normal, L"cuanto restante: " + std::to_wstring(d.enEjecucion.cuanto), 20,
                     Paleta::Marino, {cx, y + 130.f});
        dibujarTexto(t, f.normal, L"tamaño: " + std::to_wstring(d.enEjecucion.tam) + L" KB", 17,
                     Paleta::Pizarra, {cx, y + 154.f});
    } else {
        dibujarTexto(t, f.negrita, L"Ninguno", 30, Paleta::Pizarra, {cx, y + 112.f});
    }

    const std::wstring etiquetas[4] = {L"Ciclo", L"Procesos terminados", L"Ocupación promedio", L"Atención media"};
    const std::wstring valores[4] = {
        std::to_wstring(d.ciclo), std::to_wstring(d.terminados),
        decimales(d.ocupacionPromedio, 1) + L" %",
        d.terminados > 0 ? decimales(static_cast<double>(d.sumaAtencion) / d.terminados, 1) + L" ciclos" : L"—"};
    const float y0 = y + 182.f, fila = 28.f;
    for (int i = 0; i < 4; i++) {
        const float yf = y0 + i * fila;
        dibujarRect(t, {x + 16.f, yf - fila / 2.f}, {r.size.x - 32.f, 2.f}, 0.f, Paleta::PizarraClaro);
        dibujarTexto(t, f.normal, etiquetas[i], 18, Paleta::Pizarra, {x + 20.f, yf + 2.f}, Alin::Izquierda);
        dibujarTexto(t, f.negrita, valores[i], 20, Paleta::Marino, {x + r.size.x - 20.f, yf + 2.f}, Alin::Derecha);
    }

    dibujarTexto(t, f.negrita, d.pausado ? L"PAUSADO" : L"Velocidad: " + std::to_wstring(d.velMs) + L" ms por ciclo",
                 16, d.pausado ? Paleta::Coral : Paleta::Marino, {cx, y + r.size.y - 48.f});
    dibujarTexto(t, f.normal, L"Espacio: pausa   ·   + / −: velocidad   ·   Esc: terminar", 13,
                 Paleta::Pizarra, {cx, y + r.size.y - 24.f});
}

void dibujarEntrada(sf::RenderTarget& t, const Fuentes& f, const Iconos& ic, const DatosPanel& d, sf::FloatRect r) {
    caja(t, r, Paleta::Crema);
    const float x = r.position.x, y = r.position.y, w = r.size.x, h = r.size.y;
    dibujarTexto(t, f.negrita, L"Entrada", 22, Paleta::Marino, {x + 16.f, y + 26.f}, Alin::Izquierda);

    const float altoGato = h * 0.42f, altoPuerta = h * 0.72f;
    const float wGato = anchoIcono(ic.gato, altoGato), wPuerta = anchoIcono(ic.puerta, altoPuerta);
    const float altoGatoReal = ic.gato.getSize().y ? ic.gato.getSize().y * (wGato / ic.gato.getSize().x) : 0.f;
    icono(t, ic.gato, {x + 34.f, y + h - 18.f - altoGatoReal}, altoGato);
    icono(t, ic.puerta, {x + w - 30.f - wPuerta, y + h * 0.5f - altoPuerta * 0.45f}, altoPuerta);

    const float xTexto = ((x + 34.f + wGato) + (x + w - 30.f - wPuerta)) / 2.f;
    if (d.hayEntrada)
        dibujarTexto(t, f.negrita, datosProceso(d.entrada), 20, Paleta::Marino, {xTexto, y + h * 0.5f});
    else
        dibujarTexto(t, f.normal, L"—", 22, Paleta::Pizarra, {xTexto, y + h * 0.5f});
}

void dibujarDescarga(sf::RenderTarget& t, const Fuentes& f, const Iconos& ic, const DatosPanel& d, sf::FloatRect r) {
    caja(t, r, Paleta::Naranja);
    const float x = r.position.x, y = r.position.y, w = r.size.x, h = r.size.y;
    const float altoBasura = h * 0.48f, wBasura = anchoIcono(ic.basura, altoBasura);
    const float xb = x + w - 26.f - wBasura;
    icono(t, ic.basura, {xb, y + 14.f}, altoBasura);
    dibujarTexto(t, f.negrita, L"Descarga", 20, Paleta::Marino, {xb + wBasura / 2.f, y + h - 24.f});

    const float xTexto = x + (xb - x) / 2.f;
    if (d.hayDescarga) {
        dibujarTexto(t, f.negrita, datosProceso(d.descarga), 20, Paleta::Marino, {xTexto, y + h * 0.45f});
        dibujarTexto(t, f.normal, L"memoria liberada", 15, Paleta::Marino, {xTexto, y + h * 0.45f + 26.f});
    } else {
        dibujarTexto(t, f.normal, L"—", 22, Paleta::Marino, {xTexto, y + h * 0.5f});
    }
}

}  // namespace

bool cargarIconos(Iconos& iconos, const std::string& carpeta) {
    iconos.cargados = iconos.lleno.loadFromFile(carpeta + "lleno.png") &&
                      iconos.gato.loadFromFile(carpeta + "gato.png") &&
                      iconos.puerta.loadFromFile(carpeta + "puerta.png") &&
                      iconos.basura.loadFromFile(carpeta + "basura.png");
    return iconos.cargados;
}

void dibujarPanel(sf::RenderTarget& t, const Fuentes& f, const Iconos& ic,
                  const DatosPanel& d, sf::FloatRect area) {
    const Diseno dis = disenar(area);

    caja(t, dis.superior, Paleta::Blanco);
    dibujarRect(t, {dis.cola.position.x + BORDE / 2.f, dis.cola.position.y - BORDE / 2.f},
                {dis.cola.size.x - BORDE, BORDE}, 0.f, Paleta::Marino);   // linea divisoria
    dibujarBanner(t, f, ic, d, dis.banner);
    dibujarCola(t, f, dis.cola);

    dibujarEjecucion(t, f, d, dis.ejecucion);
    dibujarEntrada(t, f, ic, d, dis.entrada);
    dibujarDescarga(t, f, ic, d, dis.descarga);
}

AccionPanel accionDeEvento(const sf::Event& evento) {
    if (const auto* tecla = evento.getIf<sf::Event::KeyPressed>()) {
        using Tecla = sf::Keyboard::Scancode;
        switch (tecla->scancode) {
        case Tecla::Space:  return AccionPanel::Pausa;
        case Tecla::Up:     return AccionPanel::MasRapido;
        case Tecla::Down:   return AccionPanel::MasLento;
        case Tecla::Escape:
        case Tecla::Enter:
        case Tecla::NumpadEnter: return AccionPanel::Terminar;
        default: break;
        }
    } else if (const auto* texto = evento.getIf<sf::Event::TextEntered>()) {
        if (texto->unicode == U'+') return AccionPanel::MasRapido;   // tambien cubre el + del teclado numerico
        if (texto->unicode == U'-') return AccionPanel::MasLento;
    }
    return AccionPanel::Ninguna;
}

int ajustarVelocidad(int velMs, AccionPanel accion) {
    if (accion == AccionPanel::MasRapido) return std::max(50, velMs - 100);
    if (accion == AccionPanel::MasLento) return std::min(5000, velMs + 100);
    return velMs;
}
