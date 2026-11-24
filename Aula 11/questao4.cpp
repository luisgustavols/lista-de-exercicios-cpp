#include <iostream>
#include <stdexcept>

using namespace std;

double dividir(double a, double b) {
    if (b == 0) {
        throw runtime_error("Erro: divisao por zero nao e permitida.");
    }
    return a / b;
}

int main() {
    try {
        cout << "10 / 2 = " << dividir(10, 2) << endl;
        cout << "8 / 0 = " << dividir(8, 0) << endl;
    } catch (const runtime_error& e) {
        cout << e.what() << endl;
    }

    return 0;
}