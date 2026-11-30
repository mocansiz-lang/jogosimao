#include "Inimigo.h"

Inimigo::Inimigo(int vidas, const std::string& nome, int maldade)
    : Personagem(vidas, nome),
    nivel_maldade(maldade),
    colidindoJogador(false)
{
}

Inimigo::~Inimigo()
{
}

int Inimigo::getNivelMaldade() const
{
    return nivel_maldade;
}

void Inimigo::setNivelMaldade(int n)
{
    nivel_maldade = n;
}

void Inimigo::salvarDataBuffer()
{
    Personagem::salvarDataBuffer();
    buffer << " " << velocidadeY
        << " " << noChao
        << " " << colidindoJogador;
}
