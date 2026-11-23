#include "Jogo.h"
Jogo::Jogo()
    : GG(), jogador(), inimigo(), GC(&jogador),
    menu(this), menua(true), faseAtual(1), fase(nullptr)
{
    Ente::setGG(&GG);
}
Jogo::~Jogo()
{
    delete fase;
}
void Jogo::iniciar(int fase)
{
    faseAtual = fase;

    delete this->fase;
    this->fase = nullptr;

    if (faseAtual == 1)
        this->fase = new Fase1(&GC);

    menua = false;
}
void Jogo::menub()
{

    menua = true;

}

void Jogo::executar()
{
    while (GG.getWindow()->isOpen())
    {
        if (menua)
        {
            menu.executar();
        }
        else
        {
            sf::Event event;

            while (GG.getWindow()->pollEvent(event))
            {
                if (event.type == sf::Event::Closed)
                    GG.getWindow()->close();
            }

            jogador.executar();

            GG.getWindow()->clear(sf::Color::Black);

            jogador.desenhar();

            if (fase != nullptr)
                fase->executar();

            GG.getWindow()->display();
        }
    }
}