#include "Demonio.h"
#include "Jogador.h"
#include "Gerenciador_Colisoes.h"
#include <cmath>

Demonio::Demonio(Gerenciador_Colisoes* pGC)
    : Inimigo(3, "Demonio", 2),
    GC(pGC),
    velocidadePerseguicao(2.f),
    alcanceVisao(600.f)
{
    Retangulo.setSize(sf::Vector2f(70.f, 70.f));
    Retangulo.setFillColor(sf::Color::Magenta);
    Retangulo.setPosition(900.f, 400.f);

    pFig = &Retangulo;
}

Demonio::~Demonio()
{
}

sf::FloatRect Demonio::getLados()
{
    return Retangulo.getGlobalBounds();
}

sf::RectangleShape& Demonio::getRetangulo()
{
    return Retangulo;
}

void Demonio::setPoint(float px, float py)
{
    Entidade::setPoint(px, py);
    Retangulo.setPosition(sf::Vector2f(px, py));
}

void Demonio::mover()
{
    if (GC == nullptr)
        return;

    sf::Vector2f posInimigo = Retangulo.getPosition();

    float centroX = posInimigo.x + Retangulo.getSize().x / 2.f;
    float centroY = posInimigo.y + Retangulo.getSize().y / 2.f;

    Jogador* jogador = GC->getJogadorAlvo(centroX, centroY);

    if (jogador == nullptr)
        return;

    sf::Vector2f posJogador = jogador->getCirculo().getPosition();

    float dx = posJogador.x - posInimigo.x;
    float dy = posJogador.y - posInimigo.y;

    if (std::abs(dy) <= 70.f)
    {
        if (std::abs(dx) <= alcanceVisao)
        {
            if (dx > 0.f)
                Retangulo.move(velocidadePerseguicao, 0.f);
            else if (dx < 0.f)
                Retangulo.move(-velocidadePerseguicao, 0.f);
        }
    }
}

void Demonio::executar()
{
    mover();
    aplicarGravidade();
}

void Demonio::salvarDataBuffer()
{
    Inimigo::salvarDataBuffer();
    buffer << " " << velocidadePerseguicao
        << " " << alcanceVisao;
}

void Demonio::salvar()
{
    limparBuffer();
    buffer << "DEMONIO ";
    salvarDataBuffer();
    buffer << "\n";
}

void Demonio::danificar(Jogador* p)
{
    if (p != nullptr)
        p->tomarDano(nivel_maldade);
}