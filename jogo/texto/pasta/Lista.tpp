template <class TL>
Lista<TL>::Lista() : pPrimeiro(nullptr), pUltimo(nullptr)
{
}

template <class TL>
Lista<TL>::~Lista()
{
    limpar();
}

template <class TL>
void Lista<TL>::incluir(TL p)
{
    Elemento<TL>* novo = new Elemento<TL>();
    novo->incluir(p);

    if (pPrimeiro == nullptr)
    {
        pPrimeiro = novo;
        pUltimo = novo;
    }
    else
    {
        pUltimo->setProx(novo);
        pUltimo = novo;
    }
}

template <class TL>
void Lista<TL>::limpar()
{
    Elemento<TL>* atual = pPrimeiro;

    while (atual != nullptr)
    {
        Elemento<TL>* proximo = atual->getProx();
        delete atual;
        atual = proximo;
    }

    pPrimeiro = nullptr;
    pUltimo = nullptr;
}

template <class TL>
Elemento<TL>* Lista<TL>::getPrimeiro() const
{
    return pPrimeiro;
}