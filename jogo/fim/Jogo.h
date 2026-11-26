
#pragma once
#include "GerenciadorGrafico.h"
#include "Jogador.h"
#include "Gerenciador_Colisoes.h"
#include "Menu.h"
#include "Grama.h"
#include "Fase1.h"
#include "Fase2.h"

class Jogo
{
private:
    GerenciadorGrafico GG;
    Jogador jogador;
    Gerenciador_Colisoes GC;
    Menu menu;

    bool menua;
    bool gameOver;
    int faseAtual;
    Fase* fase;

    sf::Font fonteRanking;
    sf::Text textoRanking;
    sf::Text textoGameOver;

    int pontuacao;
    float tempoAcumulado;

public:
    Jogo();
    ~Jogo();
    void executar();
    void iniciar(int fase);
    void menub();
};
