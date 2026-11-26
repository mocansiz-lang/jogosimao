#include "Inim_Medio.h"
#include "Jogador.h"
#include "Gerenciador_Colisoes.h"
#include "Projetil.h"

Inim_Medio::Inim_Medio(Gerenciador_Colisoes* gerenciador)
    : Inimigo(2, "Inimigo Medio", 2),
    tempoDisparo(0.f),
    intervaloDisparo(2.f),
    GC(gerenciador)
{
    Retangulo.setSize(sf::Vector2f(60.f, 60.f));
    Retangulo.setFillColor(sf::Color(255, 140, 0));
    Retangulo.setPosition(800.f, 400.f);

    pFig = &Retangulo;
}

Inim_Medio::~Inim_Medio()
{
}

sf::FloatRect Inim_Medio::getLados()
{
    return Retangulo.getGlobalBounds();
}

sf::RectangleShape& Inim_Medio::getRetangulo()
{
    return Retangulo;
}

void Inim_Medio::mover()
{
}

void Inim_Medio::disparar()
{
    if (GC == nullptr)
        return;

    Jogador* pJogador = GC->getJogador();

    if (pJogador == nullptr || !pJogador->estaVivo())
        return;

    sf::Vector2f posInimigo = Retangulo.getPosition();
    sf::Vector2f posJogador = pJogador->getCirculo().getPosition();

    float x = posInimigo.x + 30.f;
    float y = posInimigo.y + 30.f;

    float dx = posJogador.x + 35.f - x;
    float dy = posJogador.y + 35.f - y;

    Projetil* p = new Projetil(x, y, dx, dy);

    GC->incluirProjetil(p);
}

void Inim_Medio::executar()
{
    mover();
    aplicarGravidade();

    tempoDisparo += 1.f / 60.f;

    if (tempoDisparo >= intervaloDisparo)
    {
        disparar();
        tempoDisparo = 0.f;
    }
}

void Inim_Medio::salvar()
{
}

void Inim_Medio::danificar(Jogador* p)
{
    p->tomarDano(nivel_maldade);
}

void Inim_Medio::setPoint(float px, float py)
{
    Entidade::setPoint(px, py);
    Retangulo.setPosition(sf::Vector2f(px, py));
}