
#include "Menu.h"
#include "Jogo.h"

Menu::Menu(Jogo* pJ) : pJog(pJ), selecionandoFase(false), mostrandoRanking(false)
{
    if (!fonte.loadFromFile("C:/Windows/Fonts/arial.ttf"))
    {
        std::cout << "Erro ao carregar fonte" << std::endl;
    }

    fundo.setSize(sf::Vector2f(W_LARGURA, W_ALTURA));
    fundo.setFillColor(sf::Color(25, 25, 45));

    titulo.setFont(fonte);
    titulo.setString("Jogo do Simao");
    titulo.setCharacterSize(40);
    titulo.setPosition(330, 180);

    jogar.setFont(fonte);
    jogar.setString("Jogar");
    jogar.setCharacterSize(25);
    jogar.setPosition(420, 350);

    sair.setFont(fonte);
    sair.setString("Sair");
    sair.setCharacterSize(25);
    sair.setPosition(450, 430);

    fase1.setFont(fonte);
    fase1.setString("Fase 1");
    fase1.setCharacterSize(25);
    fase1.setPosition(420, 300);

    fase2.setFont(fonte);
    fase2.setString("Fase 2");
    fase2.setCharacterSize(25);
    fase2.setPosition(420, 370);

    voltar.setFont(fonte);
    voltar.setString("Voltar");
    voltar.setCharacterSize(25);
    voltar.setPosition(420, 440);

    ranking.setFont(fonte);
    ranking.setString("Ranking");
    ranking.setCharacterSize(25);
    ranking.setPosition(420, 390);
}

Menu::~Menu()
{
}

void Menu::executar()
{
    sf::RenderWindow* window = pGG->getWindow();

    sf::Event event;

    while (window->pollEvent(event))
    {
        if (event.type == sf::Event::Closed)
            window->close();

        if (event.type == sf::Event::MouseButtonPressed)
        {
            sf::Vector2f mouse = window->mapPixelToCoords(
                sf::Mouse::getPosition(*window)
            );

            if (!selecionandoFase && !mostrandoRanking)
            {
                if (jogar.getGlobalBounds().contains(mouse))
                    selecionandoFase = true;

                if (ranking.getGlobalBounds().contains(mouse))
                    mostrandoRanking = true;

                if (sair.getGlobalBounds().contains(mouse))
                    window->close();
            }
            else if (mostrandoRanking)
            {
                if (voltar.getGlobalBounds().contains(mouse))
                    mostrandoRanking = false;
            }
            else if (selecionandoFase)
            {
                if (fase1.getGlobalBounds().contains(mouse))
                    pJog->iniciar(1);

                if (fase2.getGlobalBounds().contains(mouse))
                    pJog->iniciar(2);

                if (voltar.getGlobalBounds().contains(mouse))
                    selecionandoFase = false;
            }
        }
    }

    window->clear();
    window->draw(fundo);

    if (!selecionandoFase && !mostrandoRanking)
    {
        window->draw(titulo);
        window->draw(jogar);
        window->draw(ranking);
        window->draw(sair);
    }
    else if (mostrandoRanking)
    {
        window->draw(voltar);
    }
    else
    {
        window->draw(fase1);
        window->draw(fase2);
        window->draw(voltar);
    }

    window->display();
}
