#include "Projetil.h"
#include <cmath>
#include <ostream>
#include <iomanip>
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

void Projetil::salvarDataBuffer()
{
    sf::Vector2f pos = forma.getPosition();
    buffer << pos.x << " " << pos.y;

    buffer << " " << velocidadeX
        << " " << velocidadeY
        << " " << dano
        << " " << ativo;
}

void Projetil::salvar()
{
    limparBuffer();
    buffer << "PROJETIL ";
    salvarDataBuffer();
    buffer << "\n";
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
void Projetil::salvarEstado(std::ostream& arquivo)
{
    salvar();
    arquivo << getBuffer();
}

void Projetil::carregarEstado(
    float x,
    float y,
    float vx,
    float vy,
    int danoSalvo,
    bool estadoAtivo)
{
    forma.setPosition(x, y);

    velocidadeX = vx;
    velocidadeY = vy;
    dano = danoSalvo;
    ativo = estadoAtivo;
}