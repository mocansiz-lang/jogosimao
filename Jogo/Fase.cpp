
#include "Fase.h"
#include "Jogador.h"
#include "Esqueleto.h"
#include "Bruxa.h"
#include "Demonio.h"
#include "Grama.h"
#include "AreiaMovedica.h"
#include "Espinho.h"

#include <string>
#include <iomanip>

Fase::Fase(Gerenciador_Colisoes* gerenciador)
    : GC(gerenciador)
{
    fonte.loadFromFile("C:/Windows/Fonts/arial.ttf");
    textoVidas.setFont(fonte);
    textoVidas.setCharacterSize(25);
    textoVidas.setFillColor(sf::Color::White);
    textoVidas.setPosition(20.f, 20.f);
}

Fase::~Fase()
{
}

void Fase::incluirInimigo(Inimigo* inimigo)
{
    if (inimigo != nullptr)
    {
        lista_ents.incluir(inimigo);

        if (GC != nullptr)
            GC->incluirInimigo(inimigo);
    }
}

void Fase::incluirObstaculo(Obstaculo* obstaculo)
{
    if (obstaculo != nullptr)
    {
        lista_ents.incluir(obstaculo);

        if (GC != nullptr)
            GC->incluirObstaculo(obstaculo);
    }
}

void Fase::mostrarVidas()
{
    if (GC == nullptr)
        return;

    Jogador* jogador1 = GC->getJogador();
    Jogador* jogador2 = GC->getJogador2();

    if (jogador1 == nullptr)
        return;

    std::string texto =
        "Jogador 1: " + std::to_string(jogador1->getNumVidas());

    if (GC->getDoisJogadores() && jogador2 != nullptr)
    {
        texto += "    Jogador 2: " +
            std::to_string(jogador2->getNumVidas());
    }

    textoVidas.setString(texto);
    pGG->desenhar(textoVidas);
}

void Fase::criarCenario()
{
    criarInimFaceis();
    criarInimigos();

    criarObstFaceis();
    criarObstaculo();
}

void Fase::executar()
{
    lista_ents.percorrer();

    if (GC != nullptr)
        GC->executar();

    lista_ents.desenhar();
    mostrarVidas();
}

void Fase::salvarEstado(std::ostream& arquivo) const
{
    Elemento<Entidade*>* atual = lista_ents.getPrimeiro();

    while (atual != nullptr)
    {
        Entidade* entidade = atual->getInfo();

        if (entidade != nullptr)
        {
            entidade->salvar();
            arquivo << entidade->getBuffer();
        }

        atual = atual->getProx();
    }

    arquivo << "FIM\n";
}

bool Fase::carregarEstado(std::istream& arquivo)
{
    std::string tipo;

    while (arquivo >> tipo)
    {
        if (tipo == "FIM")
            return true;

        if (tipo == "ESQUELETO")
        {
            float x, y, velocidadeY, velocidade;
            int vidas, direcao;
            bool noChao, colidindo;

            if (!(arquivo >> x >> y
                >> vidas >> velocidadeY
                >> noChao >> colidindo
                >> velocidade >> direcao))
                return false;

            Esqueleto* inimigo = new Esqueleto();

            inimigo->setPoint(x, y);
            inimigo->setNumVidas(vidas);
            inimigo->setVelocidadeY(velocidadeY);
            inimigo->setNoChao(noChao);
            inimigo->setColidindoJogador(colidindo);
            inimigo->setEstadoMovimento(velocidade, direcao);

            incluirInimigo(inimigo);
        }
        else if (tipo == "BRUXA")
        {
            float x, y, velocidadeY;
            float tempo, intervalo, velocidade;
            int vidas, direcao;
            bool noChao, colidindo;

            if (!(arquivo >> x >> y
                >> vidas >> velocidadeY
                >> noChao >> colidindo
                >> tempo >> intervalo
                >> velocidade >> direcao))
                return false;

            Bruxa* inimigo = new Bruxa(GC);

            inimigo->setPoint(x, y);
            inimigo->setNumVidas(vidas);
            inimigo->setVelocidadeY(velocidadeY);
            inimigo->setNoChao(noChao);
            inimigo->setColidindoJogador(colidindo);

            inimigo->setEstadoMovimento(
                tempo, intervalo, velocidade, direcao
            );

            incluirInimigo(inimigo);
        }
        else if (tipo == "DEMONIO")
        {
            float x, y, velocidadeY;
            float velocidade, alcance;
            int vidas;
            bool noChao, colidindo;

            if (!(arquivo >> x >> y
                >> vidas >> velocidadeY
                >> noChao >> colidindo
                >> velocidade >> alcance))
                return false;

            Demonio* inimigo = new Demonio(GC);

            inimigo->setPoint(x, y);
            inimigo->setNumVidas(vidas);
            inimigo->setVelocidadeY(velocidadeY);
            inimigo->setNoChao(noChao);
            inimigo->setColidindoJogador(colidindo);
            inimigo->setEstadoPerseguicao(velocidade, alcance);

            incluirInimigo(inimigo);
        }
        else if (tipo == "GRAMA")
        {
            float x, y, largura, altura;

            if (!(arquivo >> x >> y >> largura >> altura))
                return false;

            Grama* grama = new Grama(x, y, largura, altura);
            incluirObstaculo(grama);
        }
        else if (tipo == "AREIA")
        {
            float largura, x, y;

            if (!(arquivo >> largura >> x >> y))
                return false;

            AreiaMovedica* areia =
                new AreiaMovedica(largura, x, y);

            incluirObstaculo(areia);
        }
        else if (tipo == "ESPINHO")
        {
            float x, y;

            if (!(arquivo >> x >> y))
                return false;

            Espinho* espinho = new Espinho(x, y);
            incluirObstaculo(espinho);
        }
        else
        {
            return false;
        }
    }

    return false;
}
