#pragma once
#include "Inimigo.h"

class Jogador;
class Gerenciador_Colisoes;

class Bruxa : public Inimigo
{
private:
    float tempoDisparo;
    float intervaloDisparo;
    Gerenciador_Colisoes* GC;

    float velocidade;
    int direcao;

    void disparar();

public:
    Bruxa(Gerenciador_Colisoes* gerenciador);
    ~Bruxa();

    float getTempoDisparo() const { return tempoDisparo; }
    float getIntervaloDisparo() const { return intervaloDisparo; }
    float getVelocidade() const { return velocidade; }
    int getDirecao() const { return direcao; }

    void setEstadoMovimento(float tempo, float intervalo,
        float vel, int dir)
    {
        tempoDisparo = tempo;
        intervaloDisparo = intervalo;
        velocidade = vel;
        direcao = dir;
    }

    sf::FloatRect getLados();
    sf::RectangleShape& getRetangulo();

    void mover();
    void executar();
    void salvar();
    void salvarDataBuffer();

    int getPontos() const { return 50; }

    void danificar(Jogador* p);
    void setPoint(float px, float py);
};