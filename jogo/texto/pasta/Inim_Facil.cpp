#include "Inim_Facil.h"
#include "Jogador.h"

Inim_Facil::Inim_Facil()
    : Inimigo(1, "Inimigo Facil", 1),
    velocidadeMovimento(2.0f),
    direcao(-1)
{
    Retangulo.setSize(sf::Vector2f(50.f, 50.f));
    Retangulo.setFillColor(sf::Color::Red);
    Retangulo.setPosition(600.f, 400.f);

    pFig = &Retangulo;
}

Inim_Facil::~Inim_Facil()
{
}

sf::FloatRect Inim_Facil::getLados()
{
    return Retangulo.getGlobalBounds();
}

sf::RectangleShape& Inim_Facil::getRetangulo()
{
    return Retangulo;
}

void Inim_Facil::mover()
{
    Retangulo.move(velocidadeMovimento * direcao, 0.f);

    sf::FloatRect limites = Retangulo.getGlobalBounds();

    // Bateu na parede esquerda
    if (limites.left <= 0.f)
    {
        direcao = 1;
    }

    // Bateu na parede direita
    if (limites.left + limites.width >= 1920.f)
    {
        direcao = -1;
    }
}
void Inim_Facil::setPoint(float px, float py)
{
    Entidade::setPoint(px, py);
    Retangulo.setPosition(px, py);
}
void Inim_Facil::executar()
{
    mover();
    aplicarGravidade();
}

void Inim_Facil::salvar()
{
}

void Inim_Facil::danificar(Jogador* p)
{
    p->tomarDano(nivel_maldade);
}