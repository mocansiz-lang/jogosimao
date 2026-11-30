
#include "Jogo.h"

#include <string>
#include <fstream>
#include <cstdio>
#include <algorithm>
#include <cstdlib>
#include <ctime>

Jogo::Jogo()
    : GG(),
    jogador(false),
    jogador2(true),
    GC(&jogador, &jogador2),
    menu(this),
    menua(true),
    gameOver(false),
    doisJogadores(false),
    faseAtual(1),
    fase(nullptr),
    tempoAcumulado(0.f)
{
    Ente::setGG(&GG);

    srand(static_cast<unsigned int>(time(nullptr)));

    fonteRanking.loadFromFile("C:/Windows/Fonts/arial.ttf");

    textoGameOver.setFont(fonteRanking);
    textoGameOver.setCharacterSize(50);
    textoGameOver.setFillColor(sf::Color::Red);
    textoGameOver.setPosition(550.f, 350.f);

    textoPontuacao.setFont(fonteRanking);
    textoPontuacao.setCharacterSize(30);
    textoPontuacao.setFillColor(sf::Color::White);
    textoPontuacao.setPosition(20.f, 60.f);

    carregarRanking();
}

Jogo::~Jogo()
{
    if (!menua && !gameOver)
        salvarJogo();

    GC.limpar();

    delete fase;
    fase = nullptr;
}

std::string Jogo::caminhoSave(int numeroFase, int numeroJogadores)
{
    return "save_fase" + std::to_string(numeroFase) +
        "_" + std::to_string(numeroJogadores) + "j.txt";
}

bool Jogo::existeSave(int numeroFase, int numeroJogadores)
{
    std::ifstream arquivo(caminhoSave(numeroFase, numeroJogadores));
    return arquivo.good();
}

void Jogo::salvarJogo()
{
    if (menua || gameOver || fase == nullptr)
        return;

    std::ofstream arquivo(
        caminhoSave(faseAtual, doisJogadores ? 2 : 1),
        std::ios::out | std::ios::trunc
    );

    if (!arquivo.is_open())
        return;

    arquivo << "JOGO 3\n";

    arquivo << faseAtual << '\n';
    arquivo << tempoAcumulado << '\n';
    arquivo << doisJogadores << '\n';

    jogador.salvarEstado(arquivo);
    jogador2.salvarEstado(arquivo);

    fase->salvarEstado(arquivo);

    GC.salvarProjeteis(arquivo);

    arquivo.flush();
}

bool Jogo::carregarJogo(int faseSelecionada, int numeroJogadores)
{
    std::ifstream arquivo(caminhoSave(faseSelecionada, numeroJogadores));

    if (!arquivo.is_open())
        return false;

    std::string identificador;
    int versao;
    int faseSalva;
    float tempoSalvo;
    bool doisJogadoresSalvo;

    if (!(arquivo >> identificador >> versao))
        return false;

    if (identificador != "JOGO" || versao != 3)
        return false;

    if (!(arquivo >> faseSalva
        >> tempoSalvo
        >> doisJogadoresSalvo))
        return false;

    if (faseSalva != faseSelecionada)
        return false;

    if (doisJogadoresSalvo != (numeroJogadores == 2))
        return false;

    if (faseSalva != 1 && faseSalva != 2)
        return false;

    GC.limpar();

    delete fase;
    fase = nullptr;

    faseAtual = faseSalva;
    tempoAcumulado = tempoSalvo;
    doisJogadores = doisJogadoresSalvo;

    GC.setDoisJogadores(doisJogadores);

    if (faseAtual == 1)
        fase = new Fase1(&GC, false);
    else
        fase = new Fase2(&GC, false);

    if (!jogador.carregarEstado(arquivo))
        return false;

    if (!jogador2.carregarEstado(arquivo))
        return false;

    if (!fase->carregarEstado(arquivo))
        return false;

    if (!GC.carregarProjeteis(arquivo))
        return false;

    gameOver = false;
    menua = false;

    return true;
}

void Jogo::apagarSave()
{
    std::remove(
        caminhoSave(faseAtual, doisJogadores ? 2 : 1).c_str()
    );
}

void Jogo::carregarRanking()
{
    ranking.clear();

    std::ifstream arquivo("ranking.txt");

    if (!arquivo.is_open())
        return;

    int valor;

    while (arquivo >> valor)
        ranking.push_back(valor);

    std::sort(ranking.begin(), ranking.end(),
        [](int a, int b)
        {
            return a > b;
        });

    if (ranking.size() > 10)
        ranking.resize(10);
}

void Jogo::salvarRanking()
{
    std::ofstream arquivo("ranking.txt");

    if (!arquivo.is_open())
        return;

    for (int valor : ranking)
        arquivo << valor << '\n';
}

void Jogo::registrarPontuacao()
{
    ranking.push_back(getPontuacaoTotal());

    std::sort(ranking.begin(), ranking.end(),
        [](int a, int b)
        {
            return a > b;
        });

    if (ranking.size() > 10)
        ranking.resize(10);

    salvarRanking();
}

int Jogo::getPontuacaoTotal() const
{
    int total = jogador.getPontos();

    if (doisJogadores)
        total += jogador2.getPontos();

    return total;
}

const std::vector<int>& Jogo::getRanking() const
{
    return ranking;
}

void Jogo::iniciar(int faseSelecionada, int numeroJogadores)
{
    menu.resetar();

    if (existeSave(faseSelecionada, numeroJogadores) &&
        carregarJogo(faseSelecionada, numeroJogadores))
    {
        return;
    }

    // Se o carregamento falhar, descarta qualquer estado parcial.
    GC.limpar();

    delete fase;
    fase = nullptr;

    faseAtual = faseSelecionada;
    doisJogadores = (numeroJogadores == 2);

    GC.setDoisJogadores(doisJogadores);

    jogador.reiniciar();
    jogador2.reiniciar();

    if (faseAtual == 1)
        fase = new Fase1(&GC);
    else if (faseAtual == 2)
        fase = new Fase2(&GC);
    else
        return;

    tempoAcumulado = 0.f;

    gameOver = false;
    menua = false;

    apagarSave();
}

void Jogo::menub()
{
    // Salva o estado antes de destruir a fase.
    salvarJogo();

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
                "GAME OVER\n\nPontuacao: " +
                std::to_string(getPontuacaoTotal()) +
                "\n\nENTER ou ESC - Menu"
            );

            GG.desenhar(textoGameOver);
            GG.getWindow()->display();
        }
        else
        {
            sf::Event event;

            while (GG.getWindow()->pollEvent(event))
            {
                if (event.type == sf::Event::Closed)
                {
                    salvarJogo();
                    GG.getWindow()->close();
                }

                if (event.type == sf::Event::KeyPressed &&
                    event.key.code == sf::Keyboard::Escape)
                {
                    menub();
                }
            }

            if (menua)
                continue;

            float deltaTime = relogio.restart().asSeconds();

            bool jogadorVivo = jogador.estaVivo();

            bool jogador2Vivo =
                doisJogadores && jogador2.estaVivo();

            if (jogadorVivo || jogador2Vivo)
            {
                tempoAcumulado += deltaTime;

                while (tempoAcumulado >= 1.f)
                {
                    if (jogadorVivo)
                        jogador.adicionarPontos(1);

                    if (jogador2Vivo)
                        jogador2.adicionarPontos(1);

                    tempoAcumulado -= 1.f;
                }
            }

            jogador.executar();

            if (doisJogadores)
                jogador2.executar();

            if (!jogador.estaVivo() &&
                (!doisJogadores || !jogador2.estaVivo()))
            {
                registrarPontuacao();
                apagarSave();

                gameOver = true;
                continue;
            }

            GG.getWindow()->clear(sf::Color::Black);

            if (fase != nullptr)
                fase->executar();

            if (jogador.estaVivo())
                jogador.desenhar();

            if (doisJogadores && jogador2.estaVivo())
                jogador2.desenhar();

            if (GC.todosInimigosDerrotados())
            {
                registrarPontuacao();
                apagarSave();

                GC.limpar();

                delete fase;
                fase = nullptr;

                gameOver = false;
                menua = true;

                continue;
            }

            textoPontuacao.setString(
                "Pontuacao: " + std::to_string(getPontuacaoTotal())
            );

            GG.desenhar(textoPontuacao);

            GG.getWindow()->display();
        }
    }
}
