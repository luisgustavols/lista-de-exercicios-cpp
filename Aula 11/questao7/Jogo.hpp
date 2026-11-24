#ifndef JOGO_HPP
#define JOGO_HPP

#include <string>
#include <vector>

namespace JogoQuiz {

    struct Pergunta {
        std::string enunciado;
        std::string opcoes[3];
        int respostaCorreta; 
    };

    class Quiz {
    private:
        std::vector<Pergunta> perguntas;
        int pontuacao;
        int lerOpcaoUsuario() const;

    public:
        Quiz();
        void iniciar();
    };

}

#endif