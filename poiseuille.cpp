#include "poiseuille.h"
#include <cmath>
#include <iostream>

Poiseuille::Poiseuille(int ik, int jk): ik(ik), jk(jk)
{
    siatka.resize(x, std::vector<double>(y, 0.0));
    psi.resize(x, std::vector<double>(y, 0.0));
    dzeta.resize(x, std::vector<double>(y, 0.0));
}

void Poiseuille::policz_zad1(double Q){
    double y1 = -0.4;
    double y2 = 0.4;
    double psi_pom1 = Q/(2*mu)*(std::pow(y1,3)/3. 
        - std::pow(y1,2)/2.*(y1+y2) + y1*y2*y1);
    double psi_pom2 = Q/(2*mu)*(std::pow(y2,3)/3. 
        - std::pow(y2,2)/2.*(y1+y2) + y1*y2*y2);
    // warunki brzegowe
    for(int i=0; i<x; i++){
        // górny brzeg
        psi[i][y-1] = psi_pom2;

        dzeta[i][y-1] = Q/(2*mu)*(y2-y1);

        // dolny brzeg
        psi[i][0] = psi_pom1;

        dzeta[i][0] = Q/(2*mu)*(y1-y2);
    }

    for(int j=0; j<y; j++){
        double ypom = (j-40)*dz;
        // lewy brzeg
        psi[0][j] = Q/(2*mu)*(std::pow(ypom,3)/3. 
        - std::pow(ypom,2)/2.*(y1+y2) + y1*y2*ypom);

        dzeta[0][j] = Q/(2*mu)*(2*ypom - y2-y1);

        // prawy brzeg
        psi[x-1][j] = Q/(2*mu)*(std::pow(ypom,3)/3. 
        - std::pow(ypom,2)/2.*(y1+y2) + y1*y2*ypom);

        dzeta[x-1][j] = Q/(2*mu)*(2*ypom - y1-y2);
    }

    double dpsi = 1;
    double ddzeta = 1;
    double poppsi = 0;
    double popdzeta = 0;
    int k = 0;
    while(!(k>1500 & dpsi<tol && ddzeta<tol)){
        k++;
        popdzeta = dzeta[150][40];
        poppsi = psi[150][40];
        for(int i=1; i<x-1; i++){
            for(int j=1; j<y-1; j++){
                psi[i][j] = 0.25*(psi[i+1][j]+psi[i-1][j]+psi[i][j-1]+psi[i][j+1]-dzeta[i][j]*dz*dz);
                dzeta[i][j] = 0.25*(dzeta[i+1][j] + dzeta[i-1][j]+ dzeta[i][j-1]
                    + dzeta[i][j+1]) - 1./16*((psi[i][j+1]-psi[i][j-1])*(dzeta[i+1][j]-dzeta[i-1][j])
                    -(psi[i+1][j]-psi[i-1][j])*(dzeta[i][j+1]-dzeta[i][j-1]));
            }
        }
        dpsi = psi[150][40] - poppsi;
        ddzeta = dzeta[150][40] - popdzeta;
    }
    std::cout<<k<<std::endl;
}

void Poiseuille::policz_zad2(double Q){
    int jprzesz = jk+40;
    int iminus = 100-ik;
    int iplus = 100+ik;

    double y1 = -0.4;
    double y2 = 0.4;

    double psi_pom1 = Q/(2*mu)*(std::pow(y1,3)/3. 
        - std::pow(y1,2)/2.*(y1+y2) + y1*y2*y1);
    double psi_pom2 = Q/(2*mu)*(std::pow(y2,3)/3. 
        - std::pow(y2,2)/2.*(y1+y2) + y1*y2*y2);

    double dpsi = 1;
    double ddzeta = 1;
    double poppsi = 0;
    double popdzeta = 0;
    int k = 0;
    while(!(k>1500 & dpsi<tol && ddzeta<tol)){
        k++;
        popdzeta = dzeta[150][40];
        poppsi = psi[150][40];
        // warunki brzegowe
        for(int i=0; i<x; i++){
            // górny brzeg
            psi[i][y-1] = psi_pom2;

            // dolny brzeg
            psi[i][0] = psi_pom1;
        }

        for(int j=0; j<y; j++){
            double ypom = (j-40)*dz;
            // lewy brzeg
            psi[0][j] = Q/(2*mu)*(std::pow(ypom,3)/3. 
            - std::pow(ypom,2)/2.*(y1+y2) + y1*y2*ypom);

            // prawy brzeg
            psi[x-1][j] = Q/(2*mu)*(std::pow(ypom,3)/3. 
            - std::pow(ypom,2)/2.*(y1+y2) + y1*y2*ypom);
        }

        // góra zastawki
        for(int i=iminus; i<=iplus; i++){
            psi[i][jprzesz] = psi_pom1;
        }

        // boki zastawki
        for(int j=0; j<=jprzesz; j++){
            psi[iminus][j] = psi_pom1;
            psi[iplus][j] = psi_pom1;
        }
        for(int i=0; i<x; i++){
            // górny brzeg
            dzeta[i][y-1] = 2.*(psi[i][y-2]-psi[i][y-1])/std::pow(dz,2);

            dzeta[i][0] = 2.*(psi[i][1]-psi[i][0])/std::pow(dz,2);
        }

        for(int j=0; j<y; j++){
            // lewy brzeg
            dzeta[0][j] = 2.*(psi[1][j]-psi[0][j])/std::pow(dz,2);

            // prawy brzeg
            dzeta[x-1][j] = 2.*(psi[x-2][j]-psi[x-1][j])/std::pow(dz,2);
        }

        // góra zastwaki
        for(int i=iminus; i<=iplus; i++){
            dzeta[i][jprzesz] = 2.*(psi[i][jprzesz+1]-psi[i][jprzesz])/std::pow(dz,2);
        }

        // boki zastawki
        for(int j=0; j<=jprzesz; j++){
            dzeta[iminus][j] = 2.*(psi[iminus-1][j]-psi[iminus][j])/std::pow(dz,2);
            dzeta[iplus][j] = 2.*(psi[iplus+1][j]-psi[iplus][j])/std::pow(dz,2);
        }

        dzeta[iminus][jprzesz] = (2.*(psi[iminus-1][jprzesz]-psi[iminus][jprzesz])/std::pow(dz,2) 
            + 2.*(psi[iminus][jprzesz+1]-psi[iminus][jprzesz])/std::pow(dz,2))/2.;

        dzeta[iplus][jprzesz] = (2.*(psi[iplus-1][jprzesz]-psi[iplus][jprzesz])/std::pow(dz,2) 
            + 2.*(psi[iplus][jprzesz+1]-psi[iplus][jprzesz])/std::pow(dz,2))/2.;
    
        for(int i=1; i<x-1; i++){
            for(int j=1; j<y-1; j++){
                psi[i][j] = 0.25*(psi[i+1][j]+psi[i-1][j]+psi[i][j-1]+psi[i][j+1]-dzeta[i][j]*dz*dz);
                dzeta[i][j] = 0.25*(dzeta[i+1][j] + dzeta[i-1][j]+ dzeta[i][j-1]
                    + dzeta[i][j+1]) - 1./16*((psi[i][j+1]-psi[i][j-1])*(dzeta[i+1][j]-dzeta[i-1][j])
                    -(psi[i+1][j]-psi[i-1][j])*(dzeta[i][j+1]-dzeta[i][j-1]));
            }
        }
        dpsi = psi[150][40] - poppsi;
        ddzeta = dzeta[150][40] - popdzeta;
    }
    std::cout<<k<<std::endl;
}


void Poiseuille::policz_zad3(){
    mu = 0;
    double y1 = -0.4;
    double y2 = 0.4;
    int jprzesz = jk+40;
    int iminus = 100-ik;
    int iplus = 100+ik;


    double dpsi = 1;
    double ddzeta = 1;
    double poppsi = 0;
    double popdzeta = 0;
    int k = 0;
    while(!(k>1500 & dpsi<tol && ddzeta<tol)){
        k++;
        popdzeta = dzeta[150][40];
        poppsi = psi[150][40];
        for(int i=0; i<x; i++){
            // górny brzeg
            psi[i][y-1] = y2;

            // dolny brzeg
            psi[i][0] = y1;
        }

        for(int j=0; j<y; j++){
            double ypom = (j-40)*dz;
            // lewy brzeg
            psi[0][j] = ypom;

            // prawy brzeg
            psi[x-1][j] = ypom;
        }

        for(int i=iminus; i<=iplus; i++){
            psi[i][jprzesz] =  y1;
        }

        for(int j=0; j<=jprzesz; j++){
            psi[iminus][j] = y1;
            psi[iplus][j] = y1;
        }

        for(int i=1; i<x-1; i++){
            for(int j=1; j<y-1; j++){
                psi[i][j] = 0.25*(psi[i+1][j]+psi[i-1][j]+psi[i][j-1]+psi[i][j+1]);
            }
        }
        dpsi = psi[150][40] - poppsi;
        ddzeta = dzeta[150][40] - popdzeta;
    }
    std::cout<<k<<std::endl;
}


std::vector<std::vector<double>> Poiseuille::policz_u(){
    std::vector<std::vector<double>> u;
    int iminus = 100-ik;
    int iplus = 100+ik;
    int jprzesz = jk+40;
    u.resize(x, std::vector<double>(y, 0.0));

    for(int i=1; i<x-1; i++){
        for(int j=1; j<y-1; j++){
            u[i][j] = (psi[i][j+1] - psi[i][j-1])/(2*dz);
        }
    }

    return u;
}

std::vector<std::vector<double>> Poiseuille::policz_v(){
    std::vector<std::vector<double>> u;
    int iminus = 100-ik;
    int iplus = 100+ik;
    int jprzesz = jk+40;
    u.resize(x, std::vector<double>(y, 0.0));

    for(int i=1; i<x-1; i++){
        for(int j=1; j<y-1; j++){
            u[i][j] = -(psi[i+1][j] - psi[i-1][j])/(2*dz);
        }
    }

    return u;
}