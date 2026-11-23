#include "Inim_Dificil.h"
#include "Jogador.h"

Inim_Dificil::Inim_Dificil() : Inimigo(3, "Inimigo Dificil", 3)
{
    Retangulo.setSize(sf::Vector2f(70.f, 70.f));
    Retangulo.setFillColor(sf::Color::Magenta);
    Retangulo.setPosition(900.f, 400.f);

    pFig = &Retangulo;
}

Inim_Dificil::~Inim_Dificil()
{
}

sf::FloatRect Inim_Dificil::getLados()
{
    return Retangulo.getGlobalBounds();
}

sf::RectangleShape& Inim_Dificil::getRetangulo()
{
    return Retangulo;
}

void Inim_Dificil::setPoint(float px, float py)
{
    Entidade::setPoint(px, py);
    Retangulo.setPosition(sf::Vector2f(px, py));
}

void Inim_Dificil::mover()
{
}

void Inim_Dificil::executar()
{
    mover();
}

void Inim_Dificil::salvar()
{
}

void Inim_Dificil::danificar(Jogador* p)
{
    p->tomarDano(nivel_maldade);
}