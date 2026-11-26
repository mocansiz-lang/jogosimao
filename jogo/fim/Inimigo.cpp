#include "Inimigo.h"

Inimigo::Inimigo(int vidas, const std::string& nome, int maldade)
    : Personagem(vidas, nome),
    nivel_maldade(maldade),
    velocidadeY(0.f),
    gravidade(0.5f),
    noChao(false),
    colidindoJogador(false)
{
}

Inimigo::~Inimigo()
{
}
void Inimigo::aplicarGravidade()
{
    velocidadeY += gravidade;
    setPoint(getLados().left, getLados().top + velocidadeY);
}
int Inimigo::getNivelMaldade() const
{
    return nivel_maldade;
}

void Inimigo::setNivelMaldade(int n)
{
    nivel_maldade = n;
}