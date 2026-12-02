#ifndef GERARPDF_H
#define GERARPDF_H

#include "tierlist.h"

class GeradorPDF {
public:
    bool gerarHTML(TierList &lista);
    bool gerarPDF(TierList &lista);
};

#endif