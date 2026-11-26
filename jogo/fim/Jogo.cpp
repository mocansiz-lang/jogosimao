#include "Jogo.h"
#include <string>

Jogo::Jogo()
    : GG(), jogador(), GC(&jogador),
    menu(this), menua(true), gameOver(false),
    faseAtual(1), fase(nullptr),
    pontuacao(0), tempoAcumulado(0.f)
{
    Ente::setGG(&GG);

    fonteRanking.loadFromFile("C:/Windows/Fonts/arial.ttf");

    textoRanking.setFont(fonteRanking);
    textoRanking.setCharacterSize(30);
    textoRanking.setFillColor(sf::Color::White);
    textoRanking.setPosition(20.f, 60.f);

    textoGameOver.setFont(fonteRanking);
    textoGameOver.setCharacterSize(50);
    textoGameOver.setFillColor(sf::Color::Red);
    textoGameOver.setPosition(550.f, 350.f);
}

Jogo::~Jogo()
{
    GC.limpar();

    delete fase;
    fase = nullptr;
}

void Jogo::iniciar(int fase)
{
    // Limpa as referências da fase anterior.
    GC.limpar();

    // Destrói a fase anterior e suas entidades.
    delete this->fase;
    this->fase = nullptr;

    faseAtual = fase;

    jogador.reiniciar();

    if (faseAtual == 1)
        this->fase = new Fase1(&GC);
    else if (faseAtual == 2)
        this->fase = new Fase2(&GC);

    pontuacao = 0;
    tempoAcumulado = 0.f;
    gameOver = false;

    menua = false;
}

void Jogo::menub()
{
    // Limpa o gerenciador antes de destruir as entidades.
    GC.limpar();

    delete fase;
    fase = nullptr;

    gameOver = false;
    menua = true;
}

void Jogo::executar()
{
    sf::Clock relogio;

    while (GG.getWindow()->isOpen())
    {
        if (menua)
        {
            menu.executar();
            relogio.restart();
        }
        else if (gameOver)
        {
            sf::Event event;

            while (GG.getWindow()->pollEvent(event))
            {
                if (event.type == sf::Event::Closed)
                    GG.getWindow()->close();

                if (event.type == sf::Event::KeyPressed)
                {
                    if (event.key.code == sf::Keyboard::Enter ||
                        event.key.code == sf::Keyboard::Escape)
                    {
                        menub();
                    }
                }
            }

            if (menua)
                continue;

            GG.getWindow()->clear(sf::Color::Black);

            textoGameOver.setString(
                "GAME OVER\n\nPontuacao: " + std::to_string(pontuacao) +
                "\n\nENTER ou ESC - Menu"
            );

            GG.getWindow()->draw(textoGameOver);
            GG.getWindow()->display();
        }
        else
        {
            sf::Event event;

            while (GG.getWindow()->pollEvent(event))
            {
                if (event.type == sf::Event::Closed)
                    GG.getWindow()->close();

                if (event.type == sf::Event::KeyPressed &&
                    event.key.code == sf::Keyboard::Escape)
                {
                    menub();
                }
            }

            if (menua)
                continue;

            float deltaTime = relogio.restart().asSeconds();

            if (jogador.estaVivo())
            {
                tempoAcumulado += deltaTime;

                while (tempoAcumulado >= 1.f)
                {
                    pontuacao++;
                    tempoAcumulado -= 1.f;
                }
            }

            jogador.executar();

            if (!jogador.estaVivo())
            {
                gameOver = true;
                continue;
            }

            GG.getWindow()->clear(sf::Color::Black);

            jogador.desenhar();

            if (fase != nullptr)
                fase->executar();

            textoRanking.setString(
                "Pontuacao: " + std::to_string(pontuacao)
            );

            GG.getWindow()->draw(textoRanking);

            GG.getWindow()->display();
        }
    }
}