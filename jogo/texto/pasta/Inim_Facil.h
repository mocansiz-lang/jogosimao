#pragma once
#include "Inimigo.h"

class Jogador;

class Inim_Facil : public Inimigo
{
private:
    float velocidadeMovimento;
    int direcao;
public:
    Inim_Facil();
    ~Inim_Facil();

    sf::FloatRect getLados();
    sf::RectangleShape& getRetangulo();
    void setPoint(float px, float py);  
    void mover();
    void executar();
    void salvar();
    void danificar(Jogador* p);
};