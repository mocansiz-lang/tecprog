#pragma once
#include "Inimigo.h"

class Gerenciador_Colisoes;
class Jogador;

class Inim_Dificil : public Inimigo
{
private:
    Gerenciador_Colisoes* GC;
    float velocidadePerseguicao;
    float alcanceVisao;

public:
    Inim_Dificil(Gerenciador_Colisoes* pGC);
    ~Inim_Dificil();

    sf::FloatRect getLados();
    sf::RectangleShape& getRetangulo();
    float getVelocidadePerseguicao() const { return velocidadePerseguicao; }
    float getAlcanceVisao() const { return alcanceVisao; }

    void setEstadoPerseguicao(float velocidade, float alcance)
    {
        velocidadePerseguicao = velocidade;
        alcanceVisao = alcance;
    }
    void setPoint(float px, float py);
    void mover();
    void executar();
    void salvar();
    void danificar(Jogador* p);
};