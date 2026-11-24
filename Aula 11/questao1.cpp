#include <iostream>

using namespace std;

namespace Cadastro {
    void processar() {
        cout << "Processando dados no Cadastro..." << endl;
    }
}

namespace Relatorios {
    void processar() {
        cout << "Gerando dados nos Relatorios..." << endl;
    }
}

int main() {
    Cadastro::processar();
    Relatorios::processar();

    using Cadastro::processar;

    using namespace Relatorios;
    Relatorios::processar(); 

    return 0;
}