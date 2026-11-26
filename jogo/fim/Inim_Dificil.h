
#pragma once
#include "Inimigo.h"

class Jogador;

class Inim_Dificil : public Inimigo
{
private:
    Jogador* jogador;
    float velocidadePerseguicao;
    float alcanceVisao;

public:
    Inim_Dificil(Jogador* pJogador);
    ~Inim_Dificil();

    sf::FloatRect getLados();
    sf::RectangleShape& getRetangulo();

    void setPoint(float px, float py);
    void mover();
    void executar();
    void salvar();
    void danificar(Jogador* p);
};
