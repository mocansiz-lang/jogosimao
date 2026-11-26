#include "Fase.h"
#include "Jogador.h"
#include <string>

Fase::Fase(Gerenciador_Colisoes* gerenciador)
    : GC(gerenciador)
{
    fonte.loadFromFile("C:/Windows/Fonts/arial.ttf");

    textoVidas.setFont(fonte);
    textoVidas.setCharacterSize(30);
    textoVidas.setFillColor(sf::Color::White);
    textoVidas.setPosition(20.f, 20.f);
}

Fase::~Fase()
{
}

void Fase::incluirInimigo(Inimigo* inimigo)
{
    if (inimigo != nullptr)
    {
        lista_ents.incluir(inimigo);

        if (GC != nullptr)
            GC->incluirInimigo(inimigo);
    }
}

void Fase::mostrarVidas()
{
    if (GC != nullptr)
    {
        Jogador* jogador = GC->getJogador();

        if (jogador != nullptr)
        {
            textoVidas.setString(
                "Vidas restantes: " + std::to_string(jogador->getNumVidas())
            );

            pGG->getWindow()->draw(textoVidas);
        }
    }
}

void Fase::incluirObstaculo(Obstaculo* obstaculo)
{
    if (obstaculo != nullptr)
    {
        lista_ents.incluir(obstaculo);

        if (GC != nullptr)
            GC->incluirObstaculo(obstaculo);
    }
}

void Fase::criarCenario()
{
    criarInimFaceis();
    criarInimigos();

    criarObstFaceis();
    criarObstaculo();
}

void Fase::executar()
{
    lista_ents.percorrer();

    if (GC != nullptr)
        GC->executar();

    lista_ents.desenhar();

    mostrarVidas();
}