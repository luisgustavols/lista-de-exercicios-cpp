#ifndef TIERLIST_H
#define TIERLIST_H

#include "tier.h"

class TierList {
private:
    string tema;
    vector<Tier> tiers;

    void adicionarTier(Tier tier);
    void carregarJogos();

    void limparEntrada();
    int escolherTier();
    int escolherJogo(Tier &tier);
    bool lerDadosJogo(Item &item);

public:
    TierList(string t);

    void exibir();
    void adicionarJogo();
    void removerJogo();
    void moverJogo();
    void editarJogo();
    void editarTier();

    string getTema();
    int quantidadeTiers();
    Tier getTier(int indice);
};

#endif