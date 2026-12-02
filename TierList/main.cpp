#include "tierlist.h"
#include <iostream>
#include "gerarpdf.h"

int main() {
    TierList lista("Jogos de Tabuleiro");
    GeradorPDF gerador;

    int opcao;

    do {
        cout << "\n Tierlist - Jogos de Tabuleiro" << endl;
        cout << "1 - Visualizar TierList" << endl;
        cout << "2 - Adicionar jogo" << endl;
        cout << "3 - Remover jogo" << endl;
        cout << "4 - Mover jogo" << endl;
        cout << "5 - Editar jogo" << endl;
        cout << "6 - Editar Tier" << endl;
        cout << "7 - Gerar PDF" << endl;
        cout << "0 - Sair" << endl;

        cout << "\nEscolha uma opcao: ";

if (!(cin >> opcao)) {
    cin >> opcao;

if (cin.fail()) {
    if (cin.eof())
        break;

    cin.clear();
    
    cin.ignore(10000, '\n');

    cout << "Opcao invalida, tente novamente." << endl;
    opcao = -1;
    continue;
}
}

        switch (opcao) {
            case 1:
                lista.exibir();
                break;

            case 2:
                lista.adicionarJogo();
                break;

            case 3:
                lista.removerJogo();
                break;
            
            case 4:
                lista.moverJogo();
                break;

            case 5:
                lista.editarJogo();
                break;

             case 6:
                lista.editarTier();
                break;
            
            case 7:
                if (gerador.gerarPDF(lista)) {
                    cout << "PDF gerado com sucesso." << endl;
                    } else {
                        cout << "Erro ao gerar PDF." << endl;}
                    break;
            
            case 0:
                cout << "Programa encerrado." << endl;
                break;

            default:
                cout << "Opcao invalida." << endl;
        }

    } while (opcao != 0);

    return 0;
}