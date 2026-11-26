#pragma once
#include "Ente.h"

class Entidade : public Ente 
{
protected:
    int x;
    int y;

    void salvarDataBuffer();
    sf::RectangleShape Retangulo;

public:
    Entidade();
    virtual ~Entidade();
    virtual sf::FloatRect getLados() = 0;
    virtual void executar() = 0;
    virtual void salvar() = 0;
    virtual void setPoint(float px, float py);
    int getX() const { return x; }
    int getY() const { return y; }


};