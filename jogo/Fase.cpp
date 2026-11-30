
#include "Fase.h"
#include "Jogador.h"
#include "Inim_Facil.h"
#include "Inim_Medio.h"
#include "Inim_Dificil.h"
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
    pGG->getWindow()->draw(textoVidas);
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

// --------------------------------------------------
// SALVAR ESTADO DA FASE
// --------------------------------------------------

void Fase::salvarEstado(std::ostream& arquivo) const
{
    arquivo << std::setprecision(9);

    Elemento<Entidade*>* atual = lista_ents.getPrimeiro();

    while (atual != nullptr)
    {
        Entidade* entidade = atual->getInfo();

        if (entidade != nullptr)
        {
            // Inimigo fácil
            if (Inim_Facil* inimigo =
                dynamic_cast<Inim_Facil*>(entidade))
            {
                sf::FloatRect pos = inimigo->getLados();

                arquivo << "FACIL "
                    << pos.left << " " << pos.top << " "
                    << inimigo->getNumVidas() << " "
                    << inimigo->getVelocidadeY() << " "
                    << inimigo->getNoChao() << " "
                    << inimigo->getColidindoJogador() << " "
                    << inimigo->getVelocidadeMovimento() << " "
                    << inimigo->getDirecao() << "\n";
            }

            // Inimigo médio
            else if (Inim_Medio* inimigo =
                dynamic_cast<Inim_Medio*>(entidade))
            {
                sf::FloatRect pos = inimigo->getLados();

                arquivo << "MEDIO "
                    << pos.left << " " << pos.top << " "
                    << inimigo->getNumVidas() << " "
                    << inimigo->getVelocidadeY() << " "
                    << inimigo->getNoChao() << " "
                    << inimigo->getColidindoJogador() << " "
                    << inimigo->getTempoDisparo() << " "
                    << inimigo->getIntervaloDisparo() << " "
                    << inimigo->getVelocidade() << " "
                    << inimigo->getDirecao() << "\n";
            }

            // Inimigo difícil
            else if (Inim_Dificil* inimigo =
                dynamic_cast<Inim_Dificil*>(entidade))
            {
                sf::FloatRect pos = inimigo->getLados();

                arquivo << "DIFICIL "
                    << pos.left << " " << pos.top << " "
                    << inimigo->getNumVidas() << " "
                    << inimigo->getVelocidadeY() << " "
                    << inimigo->getNoChao() << " "
                    << inimigo->getColidindoJogador() << " "
                    << inimigo->getVelocidadePerseguicao() << " "
                    << inimigo->getAlcanceVisao() << "\n";
            }

            // Grama
            else if (Grama* grama =
                dynamic_cast<Grama*>(entidade))
            {
                sf::RectangleShape& forma = grama->getRetangulo();

                sf::Vector2f pos = forma.getPosition();
                sf::Vector2f tamanho = forma.getSize();

                arquivo << "GRAMA "
                    << pos.x << " " << pos.y << " "
                    << tamanho.x << " " << tamanho.y << "\n";
            }

            // Areia movediça
            else if (AreiaMovedica* areia =
                dynamic_cast<AreiaMovedica*>(entidade))
            {
                sf::FloatRect pos = areia->getLados();

                arquivo << "AREIA "
                    << areia->getLargura() << " "
                    << pos.left << " " << pos.top << "\n";
            }

            // Espinho
            else if (Espinho* espinho =
                dynamic_cast<Espinho*>(entidade))
            {
                sf::FloatRect pos = espinho->getLados();

                arquivo << "ESPINHO "
                    << pos.left << " " << pos.top << "\n";
            }
        }

        atual = atual->getProx();
    }

    arquivo << "FIM\n";
}

// --------------------------------------------------
// RESTAURAR ESTADO DA FASE
// --------------------------------------------------

bool Fase::carregarEstado(std::istream& arquivo)
{
    std::string tipo;

    while (arquivo >> tipo)
    {
        if (tipo == "FIM")
            return true;

        if (tipo == "FACIL")
        {
            float x, y, velocidadeY, velocidade;
            int vidas, direcao;
            bool noChao, colidindo;

            if (!(arquivo >> x >> y
                >> vidas >> velocidadeY
                >> noChao >> colidindo
                >> velocidade >> direcao))
                return false;

            Inim_Facil* inimigo = new Inim_Facil();

            inimigo->setPoint(x, y);
            inimigo->setNumVidas(vidas);
            inimigo->setVelocidadeY(velocidadeY);
            inimigo->setNoChao(noChao);
            inimigo->setColidindoJogador(colidindo);
            inimigo->setEstadoMovimento(velocidade, direcao);

            incluirInimigo(inimigo);
        }
        else if (tipo == "MEDIO")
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

            Inim_Medio* inimigo = new Inim_Medio(GC);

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
        else if (tipo == "DIFICIL")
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

            Inim_Dificil* inimigo = new Inim_Dificil(GC);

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
