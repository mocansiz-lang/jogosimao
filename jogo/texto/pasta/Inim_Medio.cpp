#include "Inim_Medio.h"
#include "Jogador.h"

Inim_Medio::Inim_Medio() : Inimigo(2, "Inimigo Medio", 2)
{
    Retangulo.setSize(sf::Vector2f(60.f, 60.f));
    Retangulo.setFillColor(sf::Color(255, 140, 0));
    Retangulo.setPosition(800.f, 400.f);

    pFig = &Retangulo;
}

Inim_Medio::~Inim_Medio()
{
}

sf::FloatRect Inim_Medio::getLados()
{
    return Retangulo.getGlobalBounds();
}

sf::RectangleShape& Inim_Medio::getRetangulo()
{
    return Retangulo;
}

void Inim_Medio::mover()
{
}

void Inim_Medio::executar()
{
    mover();
    aplicarGravidade();
}

void Inim_Medio::salvar()
{
}

void Inim_Medio::danificar(Jogador* p)
{
    p->tomarDano(nivel_maldade);
}
void Inim_Medio::setPoint(float px, float py)
{
    Entidade::setPoint(px, py);
    Retangulo.setPosition(sf::Vector2f(px, py));
}