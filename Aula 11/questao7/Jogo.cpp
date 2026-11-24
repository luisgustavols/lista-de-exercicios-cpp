#include "Jogo.hpp"
#include "ExcecaoJogo.hpp"
#include <iostream>
#include <limits>

using namespace std;

namespace JogoQuiz {

    EntradaInvalidaException::EntradaInvalidaException(const string& msg)
        : mensagem(msg) {}

    const char* EntradaInvalidaException::what() const noexcept {
        return mensagem.c_str();
    }

    Quiz::Quiz() : pontuacao(0) {
        perguntas.push_back({
            "Qual palavra-chave cria um espaco de nomes em C++?",
            {"1) scope", "2) namespace", "3) module"},
            2
        });

        perguntas.push_back({
            "Qual bloco captura uma excecao lancada por 'throw'?",
            {"1) catch", "2) handle", "3) rescue"},
            1
        });

        perguntas.push_back({
            "Para que serve o 'friend' em uma classe?",
            {"1) Herdar metodos privados", "2) Permitir acesso a membros privados a uma funcao/classe especifica", "3) Apagar objetos automaticamente"},
            2
        });
    }

    int Quiz::lerOpcaoUsuario() const {
        int escolha;
        if (!(cin >> escolha)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            throw EntradaInvalidaException("Digite apenas um numero (1, 2 ou 3).");
        }

        if (escolha < 1 || escolha > 3) {
            throw EntradaInvalidaException("Opcao fora do intervalo! Escolha 1, 2 ou 3.");
        }

        return escolha;
    }

    void Quiz::iniciar() {
        cout << "=== I WANT TO PLAY A GAME ===" << endl;
        cout << "Responda as perguntas digitando 1, 2 ou 3.\n" << endl;

        for (size_t i = 0; i < perguntas.size(); i++) {
            cout << "Pergunta " << (i + 1) << ": " << perguntas[i].enunciado << endl;
            for (int j = 0; j < 3; j++) {
                cout << "  " << perguntas[i].opcoes[j] << endl;
            }

            bool respondeu = false;
            while (!respondeu) {
                try {
                    cout << "Sua resposta: ";
                    int escolha = lerOpcaoUsuario();

                    if (escolha == perguntas[i].respostaCorreta) {
                        cout << "Acertou!\n" << endl;
                        pontuacao++;
                    } else {
                        cout << "Errou! A resposta correta era a opcao "
                             << perguntas[i].respostaCorreta << ".\n" << endl;
                    }
                    respondeu = true;
                } catch (const EntradaInvalidaException& e) {
                    cout << "[Entrada invalida] " << e.what() << " Tente novamente." << endl;
                }
            }
        }

        cout << "Fim de jogo! Sua pontuacao final: "
             << pontuacao << "/" << perguntas.size() << endl;
    }

}