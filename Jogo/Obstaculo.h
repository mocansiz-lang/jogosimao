#pragma once
#include "Entidade.h"

class Jogador;
class Inimigo;
class Personagem;

class Obstaculo : public Entidade
{
protected:
    bool danoso;


    bool tratarPlataforma(Personagem* p, bool bloqueioLateral);

public:
    Obstaculo();
    virtual ~Obstaculo();
    virtual void salvarDataBuffer();
    virtual void executar() = 0;
    virtual void salvar() = 0;

    virtual void obstaculizar(Jogador* p) = 0;

    virtual void obstaculizar(Inimigo* p);

    bool getDanoso() const { return danoso; }
};
