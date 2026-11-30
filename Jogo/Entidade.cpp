#include "Entidade.h"
#include <iomanip>

Entidade::Entidade()
    : x(0), y(0)
{
    buffer << std::setprecision(9);
}

Entidade::~Entidade()
{
}

void Entidade::setPoint(float px, float py)
{
    x = px;
    y = py;
}

void Entidade::atualizarPosicao()
{
    sf::FloatRect lados = getLados();

    x = static_cast<int>(lados.left);
    y = static_cast<int>(lados.top);
}

void Entidade::limparBuffer()
{
    buffer.str("");
    buffer.clear();
}

void Entidade::salvarDataBuffer()
{
    sf::FloatRect lados = getLados();

    buffer << lados.left << " " << lados.top;
}
