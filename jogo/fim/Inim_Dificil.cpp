
#include "Inim_Dificil.h"
#include "Jogador.h"
#include <cmath>

Inim_Dificil::Inim_Dificil(Jogador* pJogador)
    : Inimigo(3, "Inimigo Dificil", 3),
    jogador(pJogador),
    velocidadePerseguicao(2.f),
    alcanceVisao(600.f)
{
    Retangulo.setSize(sf::Vector2f(70.f, 70.f));
    Retangulo.setFillColor(sf::Color::Magenta);
    Retangulo.setPosition(900.f, 400.f);

    pFig = &Retangulo;
}

Inim_Dificil::~Inim_Dificil()
{
}

sf::FloatRect Inim_Dificil::getLados()
{
    return Retangulo.getGlobalBounds();
}

sf::RectangleShape& Inim_Dificil::getRetangulo()
{
    return Retangulo;
}

void Inim_Dificil::setPoint(float px, float py)
{
    Entidade::setPoint(px, py);
    Retangulo.setPosition(sf::Vector2f(px, py));
}

void Inim_Dificil::mover()
{
    if (jogador == nullptr || !jogador->estaVivo())
        return;

    sf::Vector2f posInimigo = Retangulo.getPosition();
    sf::Vector2f posJogador = jogador->getCirculo().getPosition();

    float dx = posJogador.x - posInimigo.x;
    float dy = posJogador.y - posInimigo.y;

    // Verifica se o jogador está na mesma altura
    if (std::abs(dy) <= 70.f)
    {
        // Verifica se o jogador está dentro do alcance horizontal
        if (std::abs(dx) <= alcanceVisao)
        {
            if (dx > 0.f)
                Retangulo.move(velocidadePerseguicao, 0.f);
            else if (dx < 0.f)
                Retangulo.move(-velocidadePerseguicao, 0.f);
        }
    }
}

void Inim_Dificil::executar()
{
    mover();
    aplicarGravidade();
}

void Inim_Dificil::salvar()
{
}

void Inim_Dificil::danificar(Jogador* p)
{
    if (p != nullptr)
        p->tomarDano(2);
}
