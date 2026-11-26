#include "AreiaMovedica.h"

AreiaMovedica::AreiaMovedica(float larg, float x, float y)
    : largura(larg)
{
    forma.setSize(sf::Vector2f(largura, 50.f));
    forma.setFillColor(sf::Color(194, 178, 128));
    forma.setPosition(x, y);

    pFig = &forma;
    danoso = false;
}

AreiaMovedica::~AreiaMovedica()
{
}

void AreiaMovedica::executar()
{
}

void AreiaMovedica::salvar()
{
}

sf::FloatRect AreiaMovedica::getLados()
{
    return forma.getGlobalBounds();
}

void AreiaMovedica::obstaculizar(Jogador* p)
{
    p->setVelocidade(1.0f);
}