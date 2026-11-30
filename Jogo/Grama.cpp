
#include "Grama.h"
#include "Jogador.h"
#include <algorithm>

Grama::Grama(float x, float y, float largura, float altura)
{
    Chao.setSize(sf::Vector2f(largura, altura));
    Chao.setPosition(x, y);
    Chao.setFillColor(sf::Color(50, 180, 70));

    pFig = &Chao;

    danoso = false;
}

Grama::~Grama()
{
}

void Grama::executar()
{
}

void Grama::salvarDataBuffer()
{
    Obstaculo::salvarDataBuffer();

    sf::Vector2f tamanho = Chao.getSize();

    buffer << " " << tamanho.x << " " << tamanho.y;
}

void Grama::salvar()
{
    limparBuffer();
    buffer << "GRAMA ";
    salvarDataBuffer();
    buffer << "\n";
}

void Grama::obstaculizar(Jogador* p)
{
    if (p == nullptr)
        return;

    tratarPlataforma(p, true);
}
