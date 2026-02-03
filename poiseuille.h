#ifndef POISEUILLE_H
#define POISEUILLE_H

#include <vector>

class Poiseuille {
public:
    std::vector<std::vector<double>> siatka;
    std::vector<std::vector<double>> psi;
    std::vector<std::vector<double>> dzeta;
    double mu = 1.0;
    double rho = 1.0;
    double tol = 1e-10;
    Poiseuille(int ik=0, int jk=0);
    void policz_zad1(double Q=-1);
    void policz_zad2(double Q);
    void policz_zad3();
    std::vector<std::vector<double>> policz_u();
    std::vector<std::vector<double>> policz_v();
private:
    double dz = 0.01;
    int x = 251;
    int y = 81;
    int ik;
    int jk;
};

#endif // POISEUILLE_H
