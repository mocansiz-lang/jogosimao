#pragma once

#include "Ente.h"

class Jogo;

class Menu : public Ente
{
private:
    Jogo* pJog;

    sf::Font fonte;
    sf::Text titulo;
    sf::Text jogar;
    sf::Text sair;

    sf::Text umJogador;
    sf::Text doisJogadores;

    sf::Text fase1;
    sf::Text fase2;
    sf::Text ranking;
    sf::Text voltar;

    sf::RectangleShape fundo;

    bool mostrandoRanking;
    bool selecionandoJogadores;
    bool selecionandoFase;

    int numeroJogadores;

public:
    Menu(Jogo* pJ);
    ~Menu();

    void executar();

    void resetar();
};