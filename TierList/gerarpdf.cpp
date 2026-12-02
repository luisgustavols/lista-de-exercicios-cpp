#include "gerarpdf.h"
#include <fstream>
#include <iostream>
#include <cstdlib>
#include <filesystem>

string escaparHTML(string texto) {
    string resultado;

    for (char c : texto) {
        if (c == '&')
            resultado += "&amp;";
        else if (c == '<')
            resultado += "&lt;";
        else if (c == '>')
            resultado += "&gt;";
        else
            resultado += c;
    }

    return resultado;
}

bool GeradorPDF::gerarHTML(TierList &lista) {
    ofstream arquivo("tierlist.html");

    if (!arquivo.is_open()) {
        return false;
    }

    arquivo << R"(
<!DOCTYPE html>
<html lang="pt-BR">
<head>
    <meta charset="UTF-8">
    <title>TierList</title>

    <style>
        body {
            font-family: Arial;
            background: #f5f5f5;
            padding: 20px;
            print-color-adjust: exact;
            -webkit-print-color-adjust: exact;
        }

        .cabecalho img {
            width: 100%;
        }

        h2 {
            padding: 10px;
        }

        table {
            width: 100%;
            border-collapse: collapse;
            margin-bottom: 20px;
        }

        th, td {
            border: 1px solid #ccc;
            padding: 10px;
            text-align: left;
        }

        th {
            background: #333;
            color: white;
        }

        tr {
            break-inside: avoid;
        }
    </style>
</head>
<body>
)";

    arquivo << "<div class='cabecalho'>"
            << "<img src='banner.png' alt='Banner Jogos de Tabuleiro'>"
            << "</div>";

    for (int i = 0; i < lista.quantidadeTiers(); i++) {
        Tier tier = lista.getTier(i);

        arquivo << "<h2 style='background:"
                << tier.getCor() << "'>"
                << escaparHTML(tier.getNome()) << " - "
                << escaparHTML(tier.getDescricao())
                << "</h2>";

        arquivo << "<table>";
        arquivo << "<tr><th>Nome</th><th>Descricao</th>"
                << "<th>Categoria</th><th>Nota</th></tr>";

        for (int j = 0; j < tier.quantidadeItens(); j++) {
            Item item = tier.getItem(j);

            arquivo << "<tr>"
                    << "<td>" << escaparHTML(item.getNome()) << "</td>"
                    << "<td>" << escaparHTML(item.getDescricao()) << "</td>"
                    << "<td>" << escaparHTML(item.getCategoria()) << "</td>"
                    << "<td>" << item.getNota() << "</td>"
                    << "</tr>";
        }

        arquivo << "</table>";
    }

    arquivo << "</body></html>";

    arquivo.close();

    return !arquivo.fail();
}

bool GeradorPDF::gerarPDF(TierList &lista) {
    if (!gerarHTML(lista)) {
        return false;
    }

    namespace fs = std::filesystem;

    string navegador =
        "C:\\Program Files (x86)\\Microsoft\\Edge\\Application\\msedge.exe";

    if (!fs::exists(navegador)) {
        navegador =
            "C:\\Program Files\\Microsoft\\Edge\\Application\\msedge.exe";
    }

    if (!fs::exists(navegador)) {
        cout << "Microsoft Edge nao encontrado." << endl;
        return false;
    }

    string html = fs::absolute("tierlist.html").generic_string();
    string pdf = fs::absolute("tierlist.pdf").generic_string();
    string perfil = (fs::temp_directory_path() / "TierListPDF").generic_string();

    std::error_code erro;
    fs::remove(pdf, erro);

    if (erro) {
        return false;
    }

    string comando = "\"\"" + navegador +
        "\" --headless --disable-gpu --no-pdf-header-footer"
        " --user-data-dir=\"" + perfil +
        "\" --print-to-pdf=\"" + pdf +
        "\" \"file:///" + html + "\"\"";

    int resultado = system(comando.c_str());

    if (resultado == 0 && fs::exists(pdf)) {
        string abrir = "start \"\" \"" + navegador + "\" \"" + pdf + "\"";
        system(abrir.c_str());

        return true;
    }

    return false;
}