#include "Espinho.h"
#include <cmath>

Espinho::Espinho(float x, float y) : danosidade(1)
{
    forma.setSize(sf::Vector2f(100.f, 40.f));
    forma.setFillColor(sf::Color::Red);
    forma.setPosition(x, y);

    pFig = &forma;
    danoso = true;
}

Espinho::~Espinho()
{
}

void Espinho::salvarDataBuffer()
{
}

void Espinho::executar()
{
}

void Espinho::salvar()
{
}

sf::FloatRect Espinho::getLados()
{
    return forma.getGlobalBounds();
}

void Espinho::obstaculizar(Jogador* p)
{
    sf::FloatRect jogador = p->getLados();
    sf::FloatRect espinho = getLados();

    float dx = (jogador.left + jogador.width / 2.f)
        - (espinho.left + espinho.width / 2.f);

    float dy = (jogador.top + jogador.height / 2.f)
        - (espinho.top + espinho.height / 2.f);

    float distancia = std::sqrt(dx * dx + dy * dy);

    if (distancia == 0.f)
        return;

    dx /= distancia;
    dy /= distancia;

    float forca = 8.f * danosidade;

    p->getCirculo().move(dx * forca, dy * forca);
}