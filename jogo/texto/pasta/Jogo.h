#pragma once
#include "GerenciadorGrafico.h"
#include "Jogador.h"
#include "Inim_Facil.h"
#include "Gerenciador_Colisoes.h"
#include "Menu.h"
#include "Grama.h"
#include "Fase1.h"

class Jogo
{
private:
    GerenciadorGrafico GG;
    Jogador jogador;
    Inim_Facil inimigo;
    Gerenciador_Colisoes GC;
    Menu menu;
    bool menua;
    int faseAtual;
    Fase* fase;

public:
    Jogo();
    ~Jogo();
    void executar();
    void iniciar(int fase);
    void menub();


};