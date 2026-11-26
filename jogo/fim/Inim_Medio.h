#pragma once
#include "Inimigo.h"

class Jogador;
class Gerenciador_Colisoes;

class Inim_Medio : public Inimigo
{
private:
    float tempoDisparo;
    float intervaloDisparo;
    Gerenciador_Colisoes* GC;

    void disparar();

public:
    Inim_Medio(Gerenciador_Colisoes* gerenciador);
    ~Inim_Medio();

    sf::FloatRect getLados();
    sf::RectangleShape& getRetangulo();

    void mover();
    void executar();
    void salvar();
    void danificar(Jogador* p);
    void setPoint(float px, float py);
};