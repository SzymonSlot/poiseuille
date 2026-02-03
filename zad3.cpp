#include "poiseuille.h"
#include <iostream>
#include <fstream>

void zapisz_do_pliku(const std::vector<std::vector<double>>& macierz, const std::string& nazwa) {
    std::ofstream plik(nazwa);
    for (int j = 0; j<macierz[0].size(); j++) {
        for (int i = 0; i<macierz.size(); i++) {
            plik << macierz[i][j] << " ";
        }
        plik << "\n";
    }
}

int main() {
    Poiseuille przepływ(5,10);
    przepływ.policz_zad3();
    zapisz_do_pliku(przepływ.psi, "./zad3/psi.txt");
    zapisz_do_pliku(przepływ.dzeta, "./zad3/dzeta.txt");
    zapisz_do_pliku(przepływ.policz_u(), "./zad3/u.txt");
}
