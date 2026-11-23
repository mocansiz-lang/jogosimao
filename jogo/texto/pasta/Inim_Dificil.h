#pragma once
#include "Inimigo.h"

class Inim_Dificil : public Inimigo
{
private:

public:
    Inim_Dificil();
    ~Inim_Dificil();

    sf::FloatRect getLados();
    sf::RectangleShape& getRetangulo();

    void setPoint(float px, float py);
    void mover();
    void executar();
    void salvar();
    void danificar(Jogador* p);
};