#ifndef TIER_H
#define TIER_H

#include <string>
#include <vector>
#include "item.h"

using namespace std;

class Tier {
private:
    string nome;
    string cor;
    string descricao;
    vector<Item> itens;

public:
    Tier(string n, string c, string d);

    string getNome();
    string getCor();
    string getDescricao();

    int quantidadeItens();
    Item getItem(int indice);

    void adicionar(Item item);
    void remover(int indice);
    void exibir();
    void editar(int indice, Item item);
    void setNome(string n);
    void setCor(string c);
    void setDescricao(string d);
};

#endif