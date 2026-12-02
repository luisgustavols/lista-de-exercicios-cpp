#include "tier.h"
#include <iostream>

Tier::Tier(string n, string c, string d) {
    nome = n;
    cor = c;
    descricao = d;
}

void Tier::adicionar(Item item) {
    itens.push_back(item);
}

void Tier::exibir() {
    cout << "\nTier " << nome << " - " << descricao << endl;

    for (int i = 0; i < itens.size(); i++) {
        itens[i].exibir();
    }
}
string Tier::getNome() {
    return nome;
}

string Tier::getCor() {
    return cor;
}

string Tier::getDescricao() {
    return descricao;
}

int Tier::quantidadeItens() {
    return itens.size();
}

Item Tier::getItem(int indice) {
    return itens.at(indice);
}

void Tier::remover(int indice) {
    if (indice >= 0 && indice < itens.size()) {
        itens.erase(itens.begin() + indice);
    }
}
void Tier::editar(int indice, Item item) {
    if (indice >= 0 && indice < itens.size()) {
        itens[indice] = item;
    }
}
void Tier::setNome(string n) {
    nome = n;
}

void Tier::setCor(string c) {
    cor = c;
}

void Tier::setDescricao(string d) {
    descricao = d;
}