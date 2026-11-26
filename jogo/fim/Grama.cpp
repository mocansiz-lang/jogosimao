#include "Grama.h"
#include "Jogador.h"
#include <algorithm>

Grama::Grama(float x, float y, float largura, float altura)
{
    Chao.setSize(sf::Vector2f(largura, altura));
    Chao.setFillColor(sf::Color::Green);
    Chao.setPosition(x, y);

    pFig = &Chao;
    danoso = false;
}
Grama::~Grama()
{
}

void Grama::executar()
{
}

void Grama::salvar()
{
}
void Grama::obstaculizar(Jogador* p)
{
    sf::FloatRect LadosP = p->getLados();
    sf::FloatRect LadosO = getLados();

    sf::Vector2f pos = p->getCirculo().getPosition();

    float sobreposicaoX =
        std::min(LadosP.left + LadosP.width, LadosO.left + LadosO.width)
        - std::max(LadosP.left, LadosO.left);

    float sobreposicaoY =
        std::min(LadosP.top + LadosP.height, LadosO.top + LadosO.height)
        - std::max(LadosP.top, LadosO.top);

    if (sobreposicaoX < sobreposicaoY)
    {
        if (LadosP.left + LadosP.width / 2.f <
            LadosO.left + LadosO.width / 2.f)
        {
            pos.x = LadosO.left - LadosP.width;
        }
        else
        {
            pos.x = LadosO.left + LadosO.width;
        }
    }
    else
    {
        if (LadosP.top + LadosP.height / 2.f <
            LadosO.top + LadosO.height / 2.f)
        {
            pos.y = LadosO.top - LadosP.height;
        }
        else
        {
            pos.y = LadosO.top + LadosO.height;
        }
    }

    p->getCirculo().setPosition(pos);
}