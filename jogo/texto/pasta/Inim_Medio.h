#pragma once
#include "Inimigo.h"

class Inim_Medio : public Inimigo
{
private:

public:
    Inim_Medio();
    ~Inim_Medio();

    sf::FloatRect getLados();
    sf::RectangleShape& getRetangulo();

    void mover();
    void executar();
    void salvar();
    void danificar(Jogador* p);
    void setPoint(float px, float py);
};