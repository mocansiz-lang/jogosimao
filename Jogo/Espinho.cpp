
#include "Espinho.h"
#include "Jogador.h"
#include <cmath>

Espinho::Espinho(float x, float y)
    : danosidade(1)
{
    forma.setSize(sf::Vector2f(100.f, 40.f));
    forma.setPosition(x, y);
    forma.setFillColor(sf::Color::Red);

    pFig = &forma;

    danoso = true;
}

Espinho::~Espinho()
{
}

void Espinho::salvarDataBuffer()
{
    Obstaculo::salvarDataBuffer();
}

void Espinho::executar()
{
}

void Espinho::salvar()
{
    limparBuffer();
    buffer << "ESPINHO ";
    salvarDataBuffer();
    buffer << "\n";
}

sf::FloatRect Espinho::getLados()
{
    return forma.getGlobalBounds();
}

void Espinho::obstaculizar(Jogador* p)
{
    if (p == nullptr || !p->estaVivo())
        return;

    sf::FloatRect jogador = p->getLados();
    sf::FloatRect espinho = getLados();

    if (!jogador.intersects(espinho))
        return;

    p->tomarDano(danosidade);

    float dx = (jogador.left + jogador.width / 2.f)
        - (espinho.left + espinho.width / 2.f);

    float dy = (jogador.top + jogador.height / 2.f)
        - (espinho.top + espinho.height / 2.f);

    float distancia = std::sqrt(dx * dx + dy * dy);

    if (distancia > 0.f)
    {
        dx /= distancia;
        dy /= distancia;

        p->empurrar(dx * 40.f, dy * 40.f);
        p->setVelocidadeY(-14.f);
    }
}

void Espinho::obstaculizar(Inimigo* p)
{
    (void)p;
}
