#pragma once
#include "Ente.h"
#include <sstream>
#include <string>

class Entidade : public Ente
{
protected:
    int x;
    int y;

    std::ostringstream buffer;


    virtual void salvarDataBuffer();
    void limparBuffer();

    void atualizarPosicao();

public:
    Entidade();
    virtual ~Entidade();
    virtual sf::FloatRect getLados() = 0;
    virtual void executar() = 0;
    virtual void salvar() = 0;
    virtual void setPoint(float px, float py);
    int getX() { atualizarPosicao(); return x; }
    int getY() { atualizarPosicao(); return y; }

    virtual bool estaAtivo() const { return true; }

    std::string getBuffer() const { return buffer.str(); }
};
