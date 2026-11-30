#pragma once
#include "Inimigo.h"

class Jogador;

class Inim_Facil : public Inimigo
{
private:
    float velocidadeMovimento;
    int direcao;
public:
    Inim_Facil();
    ~Inim_Facil();
    float getVelocidadeMovimento() const { return velocidadeMovimento; }
    int getDirecao() const { return direcao; }

    void setEstadoMovimento(float velocidade, int dir)
    {
        velocidadeMovimento = velocidade;
        direcao = dir;
    }
    sf::FloatRect getLados();
    sf::RectangleShape& getRetangulo();
    void setPoint(float px, float py);  
    void mover();
    void executar();
    void salvar();
    void danificar(Jogador* p);
    bool getNoChao() const { return noChao; }
};