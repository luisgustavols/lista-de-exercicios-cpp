#ifndef EXCECAO_JOGO_HPP
#define EXCECAO_JOGO_HPP

#include <exception>
#include <string>

namespace JogoQuiz {

    class EntradaInvalidaException : public std::exception {
    private:
        std::string mensagem;

    public:
        explicit EntradaInvalidaException(const std::string& msg);
        const char* what() const noexcept override;
    };

}

#endif