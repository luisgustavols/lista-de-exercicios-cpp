#ifndef ITEM_H
#define ITEM_H

#include <string>
using namespace std;

class Item {
private:
    string nome;
    string descricao;
    string categoria;
    float nota;

public:
    Item(string n, string d, string c, float nt);

    string getNome();
    string getDescricao();
    string getCategoria();
    float getNota();

    void exibir();
    void setNome(string n);
    void setDescricao(string d);
    void setCategoria(string c);
    void setNota(float nt);
};

#endif