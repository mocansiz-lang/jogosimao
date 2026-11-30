#include "Personagem.h"

Personagem::Personagem(int vidas, const std::string& nomePers) :
    num_vidas(vidas), max_vidas(vidas), nome(nomePers),
    velocidadeY(0.f), gravidade(0.5f), noChao(false)
{
}

Personagem::~Personagem()
{
}

int Personagem::getNumVidas() const
{
    return num_vidas;
}

int Personagem::getMaxVidas() const
{
    return max_vidas;
}

void Personagem::setNumVidas(int v)
{
    num_vidas = v;
    if (v > max_vidas)
    {
        max_vidas = v;
    }
}

const std::string& Personagem::getNome() const
{
    return nome;
}

void Personagem::setNome(const std::string& n)
{
    nome = n;
}

void Personagem::tomarDano(int dano)
{
    num_vidas -= dano;
    if (num_vidas < 0)
    {
        num_vidas = 0;
    }
}

bool Personagem::estaVivo() const
{
    return num_vidas > 0;
}

void Personagem::salvarDataBuffer()
{
    Entidade::salvarDataBuffer();
    buffer << " " << num_vidas;
}

void Personagem::aplicarGravidade()
{
    velocidadeY += gravidade;

    sf::FloatRect lados = getLados();
    setPoint(lados.left, lados.top + velocidadeY);
}

void Personagem::aterrissar(float y)
{
    sf::FloatRect lados = getLados();
    setPoint(lados.left, y);

    velocidadeY = 0.f;
    noChao = true;
}

void Personagem::empurrar(float dx, float dy)
{
    sf::FloatRect lados = getLados();
    setPoint(lados.left + dx, lados.top + dy);
}
