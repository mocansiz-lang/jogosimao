#include "Esqueleto.h"
#include "Jogador.h"

Esqueleto::Esqueleto()
    : Inimigo(1, "Esqueleto", 1),
    velocidadeMovimento(2.0f),
    direcao(-1)
{
    Retangulo.setSize(sf::Vector2f(50.f, 50.f));
    Retangulo.setFillColor(sf::Color::Red);
    Retangulo.setPosition(600.f, 400.f);

    pFig = &Retangulo;
}

Esqueleto::~Esqueleto()
{
}

sf::FloatRect Esqueleto::getLados()
{
    return Retangulo.getGlobalBounds();
}

sf::RectangleShape& Esqueleto::getRetangulo()
{
    return Retangulo;
}

void Esqueleto::mover()
{
    Retangulo.move(velocidadeMovimento * direcao, 0.f);

    sf::FloatRect limites = Retangulo.getGlobalBounds();

    if (limites.left <= 0.f)
    {
        direcao = 1;
    }

    if (limites.left + limites.width >= 1920.f)
    {
        direcao = -1;
    }
}

void Esqueleto::setPoint(float px, float py)
{
    Entidade::setPoint(px, py);
    Retangulo.setPosition(px, py);
}

void Esqueleto::executar()
{
    mover();
    aplicarGravidade();
}

void Esqueleto::salvarDataBuffer()
{
    Inimigo::salvarDataBuffer();

    buffer << " " << velocidadeMovimento
        << " " << direcao;
}

void Esqueleto::salvar()
{
    limparBuffer();
    buffer << "ESQUELETO ";
    salvarDataBuffer();
    buffer << "\n";
}

void Esqueleto::danificar(Jogador* p)
{
    if (p != nullptr)
        p->tomarDano(nivel_maldade);
}