#include "Obstaculo.h"
#include "Personagem.h"
#include "Inimigo.h"
#include <algorithm>

Obstaculo::Obstaculo()
    : danoso(false)
{
}

Obstaculo::~Obstaculo()
{
}

void Obstaculo::executar()
{
}

void Obstaculo::salvar()
{
}

void Obstaculo::salvarDataBuffer()
{
    Entidade::salvarDataBuffer();
}

void Obstaculo::obstaculizar(Inimigo* p)
{
    if (p != nullptr)
        tratarPlataforma(p, false);
}

bool Obstaculo::tratarPlataforma(Personagem* p, bool bloqueioLateral)
{
    if (p == nullptr)
        return false;

    const float tolerancia = 1.f;

    sf::FloatRect corpo = p->getLados();
    sf::FloatRect plataforma = getLados();

    if (!corpo.intersects(plataforma))
        return false;

    float vy = p->getVelocidadeY();

    float baseAtual = corpo.top + corpo.height;
    float baseAnterior = baseAtual - vy;
    float topoAnterior = corpo.top - vy;
    float baseObstaculo = plataforma.top + plataforma.height;

    if (vy >= 0.f && baseAnterior <= plataforma.top + tolerancia)
    {
        p->aterrissar(plataforma.top - corpo.height);
        return true;
    }

    if (vy < 0.f && topoAnterior >= baseObstaculo - tolerancia)
    {
        p->setPoint(corpo.left, baseObstaculo);
        p->setVelocidadeY(0.f);
        return false;
    }

    if (bloqueioLateral)
    {
        float sobreposicaoX =
            std::min(corpo.left + corpo.width, plataforma.left + plataforma.width)
            - std::max(corpo.left, plataforma.left);

        float sobreposicaoY =
            std::min(baseAtual, baseObstaculo)
            - std::max(corpo.top, plataforma.top);

        float centroCorpoX = corpo.left + corpo.width / 2.f;
        float centroObstaculoX = plataforma.left + plataforma.width / 2.f;
        float centroCorpoY = corpo.top + corpo.height / 2.f;
        float centroObstaculoY = plataforma.top + plataforma.height / 2.f;

        if (sobreposicaoX < sobreposicaoY)
        {
            if (centroCorpoX < centroObstaculoX)
                p->setPoint(corpo.left - sobreposicaoX, corpo.top);
            else
                p->setPoint(corpo.left + sobreposicaoX, corpo.top);
        }
        else if (centroCorpoY < centroObstaculoY)
        {
            p->aterrissar(plataforma.top - corpo.height);
            return true;
        }
        else
        {
            p->setPoint(corpo.left, baseObstaculo);

            if (vy < 0.f)
                p->setVelocidadeY(0.f);
        }
    }

    return false;
}
