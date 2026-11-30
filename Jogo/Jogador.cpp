
#include "Jogador.h"
#include "Inimigo.h"

Jogador::Jogador(bool jogador2)
    : Personagem(10, jogador2 ? "Jogador 2" : "Jogador 1"),
    pontos(0),
    velocidade(5.f),
    velocidadeBase(5.f),
    forcaPulo(20.f),
    espacoAnterior(false),
    segundoJogador(jogador2),
    olhandoDireita(true),
    ataqueAnterior(false),
    ataqueSolicitado(false),
    quadrosInvulneravel(0)
{
    circulo.setRadius(35.f);

    if (segundoJogador)
    {
        corBase = sf::Color::Red;
        circulo.setPosition(500.f, 620.f);
    }
    else
    {
        corBase = sf::Color::Blue;
        circulo.setPosition(375.f, 620.f);
    }

    circulo.setFillColor(corBase);
    pFig = &circulo;
}

void Jogador::mover()
{
    if (!segundoJogador)
    {
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::D))
        {
            circulo.move(velocidade, 0.f);
            olhandoDireita = true;
        }

        if (sf::Keyboard::isKeyPressed(sf::Keyboard::A))
        {
            circulo.move(-velocidade, 0.f);
            olhandoDireita = false;
        }
    }
    else
    {
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Right))
        {
            circulo.move(velocidade, 0.f);
            olhandoDireita = true;
        }

        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Left))
        {
            circulo.move(-velocidade, 0.f);
            olhandoDireita = false;
        }
    }

    bool teclaPulo;

    if (!segundoJogador)
        teclaPulo = sf::Keyboard::isKeyPressed(sf::Keyboard::Space);
    else
        teclaPulo = sf::Keyboard::isKeyPressed(sf::Keyboard::M);

    if (teclaPulo && !espacoAnterior && noChao)
    {
        velocidadeY = -forcaPulo;
        noChao = false;
    }

    espacoAnterior = teclaPulo;

    bool teclaAtaque;

    if (!segundoJogador)
        teclaAtaque = sf::Keyboard::isKeyPressed(sf::Keyboard::F);
    else
        teclaAtaque = sf::Keyboard::isKeyPressed(sf::Keyboard::L);

    if (teclaAtaque && !ataqueAnterior)
        ataqueSolicitado = true;

    ataqueAnterior = teclaAtaque;

    aplicarGravidade();
}

void Jogador::executar()
{
    if (!estaVivo())
        return;

    atualizarInvulnerabilidade();
    mover();
}

void Jogador::atualizarInvulnerabilidade()
{
    if (quadrosInvulneravel > 0)
    {
        quadrosInvulneravel--;

        sf::Color cor = corBase;

        if ((quadrosInvulneravel / 5) % 2 == 0)
            cor.a = 110;

        circulo.setFillColor(cor);
    }
    else
    {
        circulo.setFillColor(corBase);
    }
}

void Jogador::tomarDano(int dano)
{
    if (quadrosInvulneravel > 0)
        return;

    Personagem::tomarDano(dano);
    quadrosInvulneravel = 60;
}

void Jogador::colidir(Inimigo* pIn)
{
    if (pIn == nullptr || !pIn->estaVivo() || !estaVivo())
        return;

    pIn->danificar(this);

    sf::FloatRect eu = getLados();
    sf::FloatRect inimigo = pIn->getLados();

    float centroEu = eu.left + eu.width / 2.f;
    float centroInimigo = inimigo.left + inimigo.width / 2.f;

    if (centroEu < centroInimigo)
        empurrar(-20.f, 0.f);
    else
        empurrar(20.f, 0.f);
}

sf::FloatRect Jogador::getAreaAtaque()
{
    const float alcance = 100.f;
    const float alturaAtaque = 100.f;

    sf::FloatRect corpo = getLados();
    sf::FloatRect area;

    area.top = corpo.top - 15.f;
    area.width = alcance;
    area.height = alturaAtaque;

    if (olhandoDireita)
        area.left = corpo.left + corpo.width;
    else
        area.left = corpo.left - alcance;

    return area;
}

void Jogador::salvarDataBuffer()
{
    Personagem::salvarDataBuffer();

    buffer << " " << velocidade
        << " " << velocidadeY
        << " " << gravidade
        << " " << forcaPulo
        << " " << noChao
        << " " << espacoAnterior
        << " " << pontos
        << " " << olhandoDireita
        << " " << ataqueAnterior
        << " " << ataqueSolicitado
        << " " << quadrosInvulneravel;
}

void Jogador::salvar()
{
    limparBuffer();
    salvarDataBuffer();
    buffer << "\n";
}

void Jogador::reiniciar()
{
    num_vidas = 10;
    pontos = 0;

    if (segundoJogador)
        circulo.setPosition(500.f, 620.f);
    else
        circulo.setPosition(375.f, 620.f);

    velocidadeY = 0.f;
    velocidade = velocidadeBase;

    noChao = false;
    espacoAnterior = false;

    olhandoDireita = true;
    ataqueAnterior = false;
    ataqueSolicitado = false;

    quadrosInvulneravel = 0;
    circulo.setFillColor(corBase);
}

void Jogador::salvarEstado(std::ostream& arquivo)
{
    salvar();
    arquivo << getBuffer();
}

bool Jogador::carregarEstado(std::istream& arquivo)
{
    float x, y;
    int vidas;

    float velocidadeSalva;
    float velocidadeYSalva;
    float gravidadeSalva;
    float forcaPuloSalva;

    bool noChaoSalvo;
    bool espacoAnteriorSalvo;
    int pontosSalvos;

    bool olhandoDireitaSalvo;
    bool ataqueAnteriorSalvo;
    bool ataqueSolicitadoSalvo;
    int quadrosInvulneravelSalvos;

    if (!(arquivo >> x >> y
        >> vidas
        >> velocidadeSalva
        >> velocidadeYSalva
        >> gravidadeSalva
        >> forcaPuloSalva
        >> noChaoSalvo
        >> espacoAnteriorSalvo
        >> pontosSalvos
        >> olhandoDireitaSalvo
        >> ataqueAnteriorSalvo
        >> ataqueSolicitadoSalvo
        >> quadrosInvulneravelSalvos))
    {
        return false;
    }

    setPoint(x, y);

    num_vidas = vidas;
    velocidade = velocidadeSalva;
    velocidadeY = velocidadeYSalva;
    gravidade = gravidadeSalva;
    forcaPulo = forcaPuloSalva;
    noChao = noChaoSalvo;
    espacoAnterior = espacoAnteriorSalvo;
    pontos = pontosSalvos;

    olhandoDireita = olhandoDireitaSalvo;
    ataqueAnterior = ataqueAnteriorSalvo;
    ataqueSolicitado = ataqueSolicitadoSalvo;
    quadrosInvulneravel = quadrosInvulneravelSalvos;

    sf::Color cor = corBase;

    if (quadrosInvulneravel > 0 &&
        (quadrosInvulneravel / 5) % 2 == 0)
    {
        cor.a = 110;
    }

    circulo.setFillColor(cor);

    return true;
}
