#include "ListaEntidades.h"

ListaEntidades::ListaEntidades()
{
}

ListaEntidades::~ListaEntidades()
{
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