#include "Projetil.h"
#include "GerenciadorGrafico.h"
#include <cmath>

Projetil::Projetil(float px, float py, sf::Vector2f dir, int danoProj, float vel) :
    velocidade(vel), dano(danoProj), ativo(true)
{
    float mag = std::sqrt(dir.x * dir.x + dir.y * dir.y);
    if (mag > 0.0001f)
    {
        direcao = sf::Vector2f(dir.x / mag, dir.y / mag);
    }
    else
    {
        direcao = sf::Vector2f(1.f, 0.f);
    }

    circulo.setRadius(8.f);
    circulo.setFillColor(sf::Color(255, 220, 50));
    setPoint(px, py);
    pFig = &circulo;
}

Projetil::~Projetil()
{
}

void Projetil::setPoint(float px, float py)
{
    Entidade::setPoint(px, py);
    circulo.setPosition(sf::Vector2f(px, py));
}

void Projetil::executar()
{
    if (!ativo)
    {
        return;
    }

    sf::Vector2f pos = circulo.getPosition();
    pos.x += direcao.x * velocidade;
    pos.y += direcao.y * velocidade;
    setPoint(pos.x, pos.y);

    if (pos.x < -20.f || pos.x > W_LARGURA + 20.f ||
        pos.y < -20.f || pos.y > W_ALTURA + 20.f)
    {
        ativo = false;
    }
}

void Projetil::salvar()
{
}
