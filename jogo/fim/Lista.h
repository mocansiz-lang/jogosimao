#pragma once
#include "Elemento.h"

template <class TL>
class Lista
{
private:
    Elemento<TL>* pPrimeiro;
    Elemento<TL>* pUltimo;

public:
    Lista();
    ~Lista();

    void incluir(TL p);
    void limpar();
    Elemento<TL>* getPrimeiro() const;

};
#include "Lista.tpp"