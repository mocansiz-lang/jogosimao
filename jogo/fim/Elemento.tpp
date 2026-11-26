#include "Elemento.h"

template <class TE>
Elemento<TE>::Elemento()
    : pinfo{}, pProx(nullptr)
{
}

template <class TE>
Elemento<TE>::~Elemento()
{
}

template <class TE>
void Elemento<TE>::incluir(TE p)
{
    this->pinfo = p;
}

template <class TE>
void Elemento<TE>::setProx(Elemento<TE>* pE)
{
    pProx = pE;
}

template <class TE>
Elemento<TE>* Elemento<TE>::getProx() const
{
    return pProx;
}
template <class TE>
TE Elemento<TE>::getInfo() const
{
    return pinfo;
}