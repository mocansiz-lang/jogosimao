#include "Menu.h"
#include "Jogo.h"
#include <iostream>
#include <string>
#include <vector>

Menu::Menu(Jogo* pJ)
    : pJog(pJ),
    mostrandoRanking(false),
    selecionandoJogadores(false),
    selecionandoFase(false),
    numeroJogadores(1)
{
    if (!fonte.loadFromFile("C:/Windows/Fonts/arial.ttf"))
        std::cout << "Erro ao carregar fonte" << std::endl;
    fundo.setSize(sf::Vector2f(W_LARGURA, W_ALTURA));
    fundo.setFillColor(sf::Color(25, 25, 45));

    titulo.setFont(fonte);
    titulo.setString("Jogo da Bolinha");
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

    umJogador.setFont(fonte);
    umJogador.setString("1 Jogador");
    umJogador.setCharacterSize(25);
    umJogador.setPosition(420, 300);

    doisJogadores.setFont(fonte);
    doisJogadores.setString("2 Jogadores");
    doisJogadores.setCharacterSize(25);
    doisJogadores.setPosition(420, 370);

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

            if (!selecionandoJogadores &&
                !selecionandoFase &&
                !mostrandoRanking)
            {
                if (jogar.getGlobalBounds().contains(mouse))
                    selecionandoJogadores = true;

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
            else if (selecionandoJogadores)
            {
                if (umJogador.getGlobalBounds().contains(mouse))
                {
                    numeroJogadores = 1;
                    selecionandoJogadores = false;
                    selecionandoFase = true;
                }

                if (doisJogadores.getGlobalBounds().contains(mouse))
                {
                    numeroJogadores = 2;
                    selecionandoJogadores = false;
                    selecionandoFase = true;
                }

                if (voltar.getGlobalBounds().contains(mouse))
                    selecionandoJogadores = false;
            }
            else if (selecionandoFase)
            {
                if (fase1.getGlobalBounds().contains(mouse))
                    pJog->iniciar(1, numeroJogadores);

                if (fase2.getGlobalBounds().contains(mouse))
                    pJog->iniciar(2, numeroJogadores);

                if (voltar.getGlobalBounds().contains(mouse))
                {
                    selecionandoFase = false;
                    selecionandoJogadores = true;
                }
            }
        }
    }

    window->clear();
    pGG->desenhar(fundo);

    if (!selecionandoJogadores &&
        !selecionandoFase &&
        !mostrandoRanking)
    {
        pGG->desenhar(titulo);
        pGG->desenhar(jogar);
        pGG->desenhar(ranking);
        pGG->desenhar(sair);
    }
    else if (mostrandoRanking)
    {
        sf::Text tituloRanking;
        tituloRanking.setFont(fonte);
        tituloRanking.setString("Ranking");
        tituloRanking.setCharacterSize(40);
        tituloRanking.setFillColor(sf::Color::White);
        tituloRanking.setPosition(420.f, 180.f);

        pGG->desenhar(tituloRanking);

        const std::vector<int>& pontuacoes = pJog->getRanking();

        if (pontuacoes.empty())
        {
            sf::Text vazio;
            vazio.setFont(fonte);
            vazio.setString("Nenhuma pontuacao registrada.");
            vazio.setCharacterSize(25);
            vazio.setFillColor(sf::Color::White);
            vazio.setPosition(420.f, 280.f);

            pGG->desenhar(vazio);
        }
        else
        {
            for (int i = 0; i < pontuacoes.size(); i++)
            {
                sf::Text texto;
                texto.setFont(fonte);
                texto.setCharacterSize(25);
                texto.setFillColor(sf::Color::White);

                texto.setString(
                    std::to_string(i + 1) + " - " +
                    std::to_string(pontuacoes[i]) + " pontos"
                );

                texto.setPosition(
                    420.f,
                    260.f + i * 40.f
                );

                pGG->desenhar(texto);
            }
        }

        pGG->desenhar(voltar);
    }
    else if (selecionandoJogadores)
    {
        pGG->desenhar(umJogador);
        pGG->desenhar(doisJogadores);
        pGG->desenhar(voltar);
    }
    else if (selecionandoFase)
    {
        pGG->desenhar(fase1);
        pGG->desenhar(fase2);
        pGG->desenhar(voltar);
    }

    window->display();
}

void Menu::resetar()
{
    mostrandoRanking = false;
    selecionandoJogadores = false;
    selecionandoFase = false;
    numeroJogadores = 1;
}
