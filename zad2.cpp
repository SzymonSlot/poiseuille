#include "poiseuille.h"
#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <sstream>
#include <iomanip>

void zapisz_do_pliku(const std::vector<std::vector<double>>& macierz, const std::string& nazwa) {
    std::ofstream plik(nazwa);
    for (int j = 0; j<macierz[0].size(); j++) {
        for (int i = 0; i<macierz.size(); i++) {
            plik << macierz[i][j] << " ";
        }
        plik << "\n";
    }
}

std::string q_to_string(double Q) {
    std::ostringstream ss;
    ss << std::fixed << std::setprecision(0) << Q;
    return ss.str();
}

int main() {
    std::vector<double> Qs = {-1, -10, -100, -200, -400};
    for(double Q : Qs){
        Poiseuille przeplyw(5, 10);
        przeplyw.policz_zad2(Q);

        std::string q_str = q_to_string(Q);

        zapisz_do_pliku(przeplyw.psi, "./zad2/psi_Q" + q_str + ".txt");
        zapisz_do_pliku(przeplyw.dzeta, "./zad2/dzeta_Q" + q_str + ".txt");
        zapisz_do_pliku(przeplyw.policz_u(), "./zad2/u_Q" + q_str + ".txt");
        zapisz_do_pliku(przeplyw.policz_v(), "./zad2/v_Q" + q_str + ".txt");
    }
}
