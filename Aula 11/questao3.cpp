#include <iostream>
#include <string>

using namespace std;

class Produto {
private:
    string nome;
    double preco;

public:
    Produto(string nome, double preco) : nome(nome), preco(preco) {}

    friend void exibirProduto(const Produto& p);
};

void exibirProduto(const Produto& p) {
    cout << "Produto: " << p.nome << " | Preco: R$ " << p.preco << endl;
}

int main() {
    Produto p1("Teclado Mecanico", 250.0);
    exibirProduto(p1);
    return 0;
}