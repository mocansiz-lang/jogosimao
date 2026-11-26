#include "Projetil.h"
#include <cmath>

Projetil::Projetil(float x, float y, float dx, float dy)
    : ativo(true), velocidadeX(0.f), velocidadeY(0.f), dano(1)
{
    forma.setRadius(8.f);
    forma.setFillColor(sf::Color::Red);
    forma.setPosition(x, y);

    float distancia = std::sqrt(dx * dx + dy * dy);

    if (distancia != 0.f)
    {
        velocidadeX = (dx / distancia) * 5.f;
        velocidadeY = (dy / distancia) * 5.f;
    }

    pFig = &forma;
}

Projetil::~Projetil()
{
}

void Projetil::executar()
{
    if (!ativo)
        return;

    forma.move(velocidadeX, velocidadeY);
}

void Projetil::salvar()
{
}

sf::FloatRect Projetil::getLados()
{
    return forma.getGlobalBounds();
}

bool Projetil::saiuDaTela()
{
    sf::Vector2f pos = forma.getPosition();

    return pos.x < 0.f || pos.x > W_LARGURA ||
        pos.y < 0.f || pos.y > W_ALTURA;
}

int Projetil::getDano() const
{
    return dano;
}