#pragma once
#include "Lista.h"
#include "Entidade.h"

class ListaEntidades
{
private:
    Lista<Entidade*> LEs;

public:
    ListaEntidades();
    ~ListaEntidades();
    Elemento<Entidade*>* getPrimeiro() const
    {
        return LEs.getPrimeiro();
    }
    void incluir(Entidade* pE);
    void percorrer();
    void desenhar();
    void limpar();
};