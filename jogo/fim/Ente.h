#pragma once
#include "GerenciadorGrafico.h"

class Ente //classe abstrata pura, pode ser menu, fase ou entidade
{
protected:
    int id;
    static int contId;
    static GerenciadorGrafico* pGG;
    sf::Drawable* pFig;

public:
    Ente();
    virtual ~Ente();

    virtual void executar() = 0;
    void desenhar();


    static void setGG(GerenciadorGrafico* pG) { pGG = pG; }

    sf::Drawable* getFigura() { return pFig; }

};