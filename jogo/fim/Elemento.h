#pragma once

template <class TE>
class Elemento
{
private:
    TE pinfo;
    Elemento<TE>* pProx;

public:
    Elemento();
    ~Elemento();

    void incluir(TE p);
    void setProx(Elemento<TE>* pE);
    Elemento<TE>* getProx() const;
    TE getInfo() const;

};
#include "Elemento.tpp"