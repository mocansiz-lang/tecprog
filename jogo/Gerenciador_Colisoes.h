#pragma once

#include "Jogador.h"
#include "Inimigo.h"
#include "Obstaculo.h"
#include "Projetil.h"

#include <list>
#include <iostream>

class Gerenciador_Colisoes
{
private:
    Jogador* player1;
    Jogador* player2;

    bool doisJogadores;

    int* pontuacao;

    std::list<Inimigo*> LIs;
    std::list<Obstaculo*> LOs;
    std::list<Projetil*> LPs;

    void tratarAtaquesJogadores();
    void tratarColisoesJogsObstacs(Jogador* jogador);
    void tratarColisoesJogsParedes(Jogador* jogador);
    void tratarColisoesJogsInimgs(Jogador* jogador);
    void tratarColisoesJogsProjeteis();

public:
    Gerenciador_Colisoes(Jogador* p1, Jogador* p2);
    ~Gerenciador_Colisoes();

    void salvarProjeteis(std::ostream& arquivo) const;
    bool carregarProjeteis(std::istream& arquivo);

    void incluirInimigo(Inimigo* pi);
    void incluirObstaculo(Obstaculo* po);
    void incluirProjetil(Projetil* pp);

    void limpar();

    void tratarColisoesInimgsObstacs();
    bool temPlataformaAbaixo(float x, float y) const;
    bool verificarColisao(Entidade* pe1, Entidade* pe2) const;
    bool todosInimigosDerrotados() const;
    Jogador* getJogador() const { return player1; }
    Jogador* getJogador2() const { return player2; }

    void setDoisJogadores(bool estado)
    {
        doisJogadores = estado;
    }

    bool getDoisJogadores() const
    {
        return doisJogadores;
    }

    void setPontuacao(int* p)
    {
        pontuacao = p;
    }

    Jogador* getJogadorAlvo(float x, float y) const;

    void executar();
};