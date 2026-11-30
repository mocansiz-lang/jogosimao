#include "Bruxa.h"
#include "Jogador.h"
#include "Gerenciador_Colisoes.h"
#include "Projetil.h"

Bruxa::Bruxa(Gerenciador_Colisoes* gerenciador)
    : Inimigo(2, "Bruxa", 2),
    tempoDisparo(0.f),
    intervaloDisparo(2.f),
    GC(gerenciador),
    velocidade(2.f),
    direcao(1)
{
    Retangulo.setSize(sf::Vector2f(60.f, 60.f));
    Retangulo.setFillColor(sf::Color(255, 140, 0));
    Retangulo.setPosition(800.f, 400.f);

    pFig = &Retangulo;
}

Bruxa::~Bruxa()
{
}

sf::FloatRect Bruxa::getLados()
{
    return Retangulo.getGlobalBounds();
}

sf::RectangleShape& Bruxa::getRetangulo()
{
    return Retangulo;
}

void Bruxa::mover()
{
    if (GC == nullptr)
        return;

    sf::FloatRect inimigo = getLados();

    float centroX = inimigo.left + inimigo.width / 2.f;
    float abaixo = inimigo.top + inimigo.height + 3.f;

    if (!GC->temPlataformaAbaixo(centroX, abaixo))
        return;

    float frenteDireita = inimigo.left + inimigo.width + velocidade;
    float frenteEsquerda = inimigo.left - velocidade;

    bool direita = GC->temPlataformaAbaixo(frenteDireita, abaixo);
    bool esquerda = GC->temPlataformaAbaixo(frenteEsquerda, abaixo);

    if (direcao == 1 && !direita)
    {
        if (esquerda)
            direcao = -1;
        else
            return;
    }
    else if (direcao == -1 && !esquerda)
    {
        if (direita)
            direcao = 1;
        else
            return;
    }

    Retangulo.move(velocidade * direcao, 0.f);
}

void Bruxa::disparar()
{
    if (GC == nullptr)
        return;

    float x = Retangulo.getPosition().x + 30.f;
    float y = Retangulo.getPosition().y + 30.f;

    Jogador* pJogador = GC->getJogadorAlvo(x, y);

    if (pJogador == nullptr)
        return;

    sf::Vector2f posJogador = pJogador->getCirculo().getPosition();

    float dx = posJogador.x + 35.f - x;
    float dy = posJogador.y + 35.f - y;

    Projetil* p = new Projetil(x, y, dx, dy);

    GC->incluirProjetil(p);
}

void Bruxa::executar()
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

void Bruxa::salvarDataBuffer()
{
    Inimigo::salvarDataBuffer();
    buffer << " " << tempoDisparo
        << " " << intervaloDisparo
        << " " << velocidade
        << " " << direcao;
}

void Bruxa::salvar()
{
    limparBuffer();
    buffer << "BRUXA ";
    salvarDataBuffer();
    buffer << "\n";
}

void Bruxa::danificar(Jogador* p)
{
    if (p != nullptr)
        p->tomarDano(nivel_maldade);
}

void Bruxa::setPoint(float px, float py)
{
    Entidade::setPoint(px, py);
    Retangulo.setPosition(sf::Vector2f(px, py));
}