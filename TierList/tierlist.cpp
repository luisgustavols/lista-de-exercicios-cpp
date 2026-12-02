#include "tierlist.h"
#include <iostream>
#include <limits>

TierList::TierList(string t) {
    tema = t;

    adicionarTier(Tier("S", "#FF7777", "Excelentes"));
    adicionarTier(Tier("A", "#FFB975", "Muito bons"));
    adicionarTier(Tier("B", "#FFE078", "Bons"));
    adicionarTier(Tier("C", "#D1EB83", "Regulares"));
    adicionarTier(Tier("D", "#93DBA0", "Basicos"));

    carregarJogos();
}

void TierList::adicionarTier(Tier tier) {
    if (tiers.size() < 5) {
        tiers.push_back(tier);
    }
}

// Limpa erros e descarta caracteres pendentes.
void TierList::limparEntrada() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

// Retorna o indice do Tier ou -1 se for invalido.
int TierList::escolherTier() {
    int escolha;

    for (int i = 0; i < tiers.size(); i++) {
        cout << i + 1 << " - " << tiers[i].getNome() << endl;
    }

    cin >> escolha;

    if (!cin || escolha < 1 || escolha > tiers.size()) {
        limparEntrada();
        cout << "Tier invalido." << endl;
        return -1;
    }

    return escolha - 1;
}

// Retorna o indice do jogo ou -1 se for invalido.
int TierList::escolherJogo(Tier &tier) {
    int jogo;

    if (tier.quantidadeItens() == 0) {
        cout << "Este Tier esta vazio." << endl;
        return -1;
    }

    cout << "\nEscolha o jogo:" << endl;

    for (int i = 0; i < tier.quantidadeItens(); i++) {
        cout << i + 1 << " - " << tier.getItem(i).getNome() << endl;
    }

    cin >> jogo;

    if (!cin || jogo < 1 || jogo > tier.quantidadeItens()) {
        limparEntrada();
        cout << "Jogo invalido" << endl;
        return -1;
    }

    return jogo - 1;
}

// Compartilhada pelas funcoes de adicionar e editar jogos.
bool TierList::lerDadosJogo(Item &item) {
    string nome, descricao, categoria;
    float nota;

    limparEntrada();

    cout << "Nome: ";
    getline(cin, nome);

    cout << "Descricao: ";
    getline(cin, descricao);

    cout << "Categoria: ";
    getline(cin, categoria);

    if (nome.empty() || descricao.empty() || categoria.empty()) {
        cout << "Os campos nao podem estar vazios." << endl;
        return false;
    }

    cout << "Nota: ";
    cin >> nota;

    if (!cin || nota < 0 || nota > 10) {
        limparEntrada();
        cout << "Nota invalida." << endl;
        return false;
    }

    item.setNome(nome);
    item.setDescricao(descricao);
    item.setCategoria(categoria);
    item.setNota(nota);

    return true;
}

void TierList::exibir() {
    cout << "\n" << tema << endl;

    for (int i = 0; i < tiers.size(); i++) {
        tiers[i].exibir();
    }
}

void TierList::adicionarJogo() {
    Item item("", "", "", 0);

    if (!lerDadosJogo(item))
        return;

    cout << "\nEscolha o Tier:" << endl;
    int escolha = escolherTier();

    if (escolha == -1)
        return;

    tiers[escolha].adicionar(item);
    cout << "Jogo adicionado." << endl;
}

void TierList::removerJogo() {
    cout << "\nEscolha o Tier:" << endl;
    int escolha = escolherTier();

    if (escolha == -1)
        return;

    int jogo = escolherJogo(tiers[escolha]);

    if (jogo == -1)
        return;

    tiers[escolha].remover(jogo);
    cout << "Jogo removido." << endl;
}

void TierList::moverJogo() {
    cout << "\nEscolha o Tier de origem:" << endl;
    int origem = escolherTier();

    if (origem == -1)
        return;

    int jogo = escolherJogo(tiers[origem]);

    if (jogo == -1)
        return;

    cout << "\nEscolha o Tier de destino:" << endl;
    int destino = escolherTier();

    if (destino == -1)
        return;

    if (origem == destino) {
        cout << "O jogo ja esta neste Tier." << endl;
        return;
    }

//Adiciona ao destino antes de remover da origem.
    tiers[destino].adicionar(tiers[origem].getItem(jogo));
    tiers[origem].remover(jogo);

    cout << "Jogo movido." << endl;
}

void TierList::editarJogo() {
    cout << "\nEscolha o Tier:" << endl;
    int escolha = escolherTier();

    if (escolha == -1)
        return;
    //Seleciona o jogo dentro do Tier escolhido.
    int jogo = escolherJogo(tiers[escolha]);

    if (jogo == -1)
        return;

    // Edita uma copia antes de atualizar o jogo original.
    Item item = tiers[escolha].getItem(jogo);

    if (!lerDadosJogo(item))
        return;
//Substitui o jogo original pela copia atualizada.
    tiers[escolha].editar(jogo, item);
    cout << "Jogo editado." << endl;
}

void TierList::editarTier() {
    cout << "\nEscolha o Tier para editar:" << endl;
    int escolha = escolherTier();

    //encerra a função se a escolha for invalida (-1).
    if (escolha == -1)
        return;

    string nome, cor, descricao;
    limparEntrada();

    cout << "Novo nome: ";
    getline(cin, nome);

    cout << "Nova cor (exemplo: #FF0000): ";
    getline(cin, cor);

    cout << "Nova descricao: ";
    getline(cin, descricao);

    if (nome.empty() || descricao.empty()) {
        cout << "Os campos nao podem estar vazios." << endl;
        return;
    }

    // Valida a cor no formato hexadecimal
    if (cor.size() != 7 || cor[0] != '#' ||
        cor.find_first_not_of("0123456789ABCDEFabcdef", 1) != string::npos) {
        cout << "Cor invalida" << endl;
        return;
    }

    tiers[escolha].setNome(nome);
    tiers[escolha].setCor(cor);
    tiers[escolha].setDescricao(descricao);

    cout << "Tier editado." << endl;
}

void TierList::carregarJogos() {
    //S
    tiers[0].adicionar(Item("Xadrez", "Jogo de estrategia", "Estrategia", 9.8));
    tiers[0].adicionar(Item("Catan", "Comercio de recursos", "Estrategia", 9.6));
    tiers[0].adicionar(Item("Ticket to Ride", "Rotas ferroviarias", "Estrategia", 9.5));
    tiers[0].adicionar(Item("Carcassonne", "Construcao de territorios", "Estrategia", 9.4));
    //A
    tiers[1].adicionar(Item("Azul", "Montagem de mosaicos", "Logica", 8.9));
    tiers[1].adicionar(Item("Pandemic", "Combate a pandemias", "Cooperativo", 8.8));
    tiers[1].adicionar(Item("Dixit", "Interpretacao de imagens", "Criatividade", 8.7));
    tiers[1].adicionar(Item("7 Wonders", "Construir civilizacoes", "Estrategia", 8.5));
    //B
    tiers[2].adicionar(Item("War", "Conquista de territorios", "Estrategia", 7.9));
    tiers[2].adicionar(Item("Detetive", "Investigacao de crimes", "Deducao", 7.8));
    tiers[2].adicionar(Item("Banco Imobiliario", "Compra de propriedades", "Economia", 7.5));
    tiers[2].adicionar(Item("Damas", "Captura de pecas", "Estrategia", 7.3));
    //C
    tiers[3].adicionar(Item("Gamao", "Movimentacao de pecas", "Estrategia", 6.9));
    tiers[3].adicionar(Item("Jogo da Vida", "Simulacao da vida", "Simulacao", 6.7));
    tiers[3].adicionar(Item("Batalha Naval", "Localizar embarcacoes", "Deducao", 6.5));
    tiers[3].adicionar(Item("Perfil", "Adivinhar respostas", "Conhecimento", 6.3));
    //D
    tiers[4].adicionar(Item("Ludo", "Corrida de pecas", "Sorte", 5.9));
    tiers[4].adicionar(Item("Cara a Cara", "Identificar personagens", "Deducao", 5.7));
    tiers[4].adicionar(Item("Trilha", "Alinhamento de pecas", "Estrategia", 5.5));
    tiers[4].adicionar(Item("Jogo da Velha", "Alinhar simbolos", "Logica", 5.0));
}
//Retorna o tema da TierList.
string TierList::getTema() {
    return tema;
}
//Retorna a quantidade de tiers existentes
int TierList::quantidadeTiers() {
    return tiers.size();
}
//Retorna uma copia do Tier na posicao informada, e verifica se o indice e valido.
Tier TierList::getTier(int indice) {
    return tiers.at(indice);
}