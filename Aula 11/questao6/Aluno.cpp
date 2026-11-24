#include "Aluno.hpp"
#include <iostream>

using namespace std;

Aluno::Aluno(string nome, double nota) : nome(nome), nota(nota) {}

void Aluno::exibirDados() const {
    cout << "Aluno: " << nome << " | Nota: " << nota << endl;
}