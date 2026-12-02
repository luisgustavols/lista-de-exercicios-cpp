#include "item.h"
#include <iostream>

Item::Item(string n, string d, string c, float nt) {
    nome = n;
    descricao = d;
    categoria = c;
    nota = nt;
}

void Item::exibir() {
    cout << nome << " | "
         << descricao << " | "
         << categoria << " | "
         << nota << endl;
}
string Item::getNome() {
    return nome;
}

string Item::getDescricao() {
    return descricao;
}

string Item::getCategoria() {
    return categoria;
}

float Item::getNota() {
    return nota;
}
void Item::setNome(string n) {
    nome = n;
}

void Item::setDescricao(string d) {
    descricao = d;
}

void Item::setCategoria(string c) {
    categoria = c;
}

void Item::setNota(float nt) {
    if (nt >= 0 && nt <= 10) {
        nota = nt;
    }
}