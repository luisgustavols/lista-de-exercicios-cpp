#include <iostream>

using namespace std;

namespace {
    int calcularDobro(int x) {
        return x * 2;
    }
}

int main() {
    int valor = 10;
    cout << "Dobro: " << calcularDobro(valor) << endl;
    return 0;
}