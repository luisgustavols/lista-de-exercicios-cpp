#include <iostream>
#include <exception>
#include <string>

using namespace std;

class ExcecaoPersonalizada : public exception {
private:
    string mensagem;

public:
    explicit ExcecaoPersonalizada(const string& msg) : mensagem(msg) {}

    const char* what() const noexcept override {
        return mensagem.c_str();
    }
};

class Rastreador {
private:
    string nome;

public:
    Rastreador(string n) : nome(n) {
        cout << "Criou objeto: " << nome << endl;
    }

    ~Rastreador() {
        cout << "Destruiu objeto (stack unwinding): " << nome << endl;
    }
};

void mensagemSegura() noexcept {
    cout << "Funcao marcada como noexcept executada." << endl;
}

void etapa2() {
    Rastreador r2("Rastreador_Etapa2");
    throw ExcecaoPersonalizada("Falha critica na etapa 2!");
}

void etapa1() {
    Rastreador r1("Rastreador_Etapa1");
    etapa2();
}

int main() {
    Rastreador rMain("Rastreador_Main");
    mensagemSegura();

    try {
        etapa1();
    } catch (const ExcecaoPersonalizada& e) {
        cout << "Excecao capturada: " << e.what() << endl;
    }

    cout << "Fim do main." << endl;
    return 0;
}