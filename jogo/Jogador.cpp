
#include "Jogador.h"
#include <iomanip>

Jogador::Jogador(bool jogador2)
    : Personagem(10, jogador2 ? "Jogador 2" : "Jogador 1"),
    velocidade(8.0f),
    velocidadeY(0.f),
    gravidade(0.5f),
    forcaPulo(16.f),
    noChao(false),
    espacoAnterior(false),
    segundoJogador(jogador2),
    olhandoDireita(true),
    ataqueAnterior(false),
    ataqueSolicitado(false)
{
    circulo.setRadius(35.f);

    if (segundoJogador)
    {
        circulo.setFillColor(sf::Color::Red);
        circulo.setPosition(500.f, 620.f);
    }
    else
    {
        circulo.setFillColor(sf::Color::Blue);
        circulo.setPosition(375.f, 620.f);
    }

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

    // Ataque: F para o jogador 1 e L para o jogador 2.
    bool teclaAtaque;

    if (!segundoJogador)
        teclaAtaque = sf::Keyboard::isKeyPressed(sf::Keyboard::F);
    else
        teclaAtaque = sf::Keyboard::isKeyPressed(sf::Keyboard::L);

    // Só solicita um ataque quando a tecla é pressionada.
    if (teclaAtaque && !ataqueAnterior)
        ataqueSolicitado = true;

    ataqueAnterior = teclaAtaque;

    velocidadeY += gravidade;
    circulo.move(0.f, velocidadeY);
}

void Jogador::aterrissar(float y)
{
    circulo.setPosition(circulo.getPosition().x, y);

    velocidadeY = 0.f;
    noChao = true;
}

void Jogador::executar()
{
    if (estaVivo())
        mover();
}

void Jogador::salvar()
{
}

void Jogador::reiniciar()
{
    num_vidas = 10;

    if (segundoJogador)
        circulo.setPosition(500.f, 620.f);
    else
        circulo.setPosition(375.f, 620.f);

    velocidadeY = 0.f;
    velocidade = 8.f;

    noChao = false;
    espacoAnterior = false;

    olhandoDireita = true;
    ataqueAnterior = false;
    ataqueSolicitado = false;
}

void Jogador::salvarEstado(std::ostream& arquivo) const
{
    sf::Vector2f pos = circulo.getPosition();

    arquivo << std::setprecision(9)
        << pos.x << " "
        << pos.y << " "
        << num_vidas << " "
        << velocidade << " "
        << velocidadeY << " "
        << gravidade << " "
        << forcaPulo << " "
        << noChao << " "
        << espacoAnterior << "\n";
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

    if (!(arquivo >> x >> y
        >> vidas
        >> velocidadeSalva
        >> velocidadeYSalva
        >> gravidadeSalva
        >> forcaPuloSalva
        >> noChaoSalvo
        >> espacoAnteriorSalvo))
    {
        return false;
    }

    circulo.setPosition(x, y);

    num_vidas = vidas;
    velocidade = velocidadeSalva;
    velocidadeY = velocidadeYSalva;
    gravidade = gravidadeSalva;
    forcaPulo = forcaPuloSalva;
    noChao = noChaoSalvo;
    espacoAnterior = espacoAnteriorSalvo;

    // O ataque não é restaurado ao carregar uma partida.
    ataqueAnterior = false;
    ataqueSolicitado = false;

    return true;
}
