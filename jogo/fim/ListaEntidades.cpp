#include "ListaEntidades.h"

ListaEntidades::ListaEntidades()
{
}

ListaEntidades::~ListaEntidades()
{
    limpar();
}

void ListaEntidades::incluir(Entidade* pE)
{
    if (pE != nullptr)
        LEs.incluir(pE);
}

void ListaEntidades::percorrer()
{
    Elemento<Entidade*>* atual = LEs.getPrimeiro();

    while (atual != nullptr)
    {
        atual->getInfo()->executar();
        atual = atual->getProx();
    }
}

void ListaEntidades::desenhar()
{
    Elemento<Entidade*>* atual = LEs.getPrimeiro();

    while (atual != nullptr)
    {
        atual->getInfo()->desenhar();
        atual = atual->getProx();
    }
}

void ListaEntidades::limpar()
{
    Elemento<Entidade*>* atual = LEs.getPrimeiro();

    while (atual != nullptr)
    {
        delete atual->getInfo();
        atual = atual->getProx();
    }

    LEs.limpar();
}