#include<bits/stdc++.h>
using namespace std;

int main()
{
    vector<double> x = {15,10,8,10,15,5,15,0,2,20};
    vector<double> y = {3,12,5,10,8,7,10,5,10,25};

    // for(int i = 0; i < x.size(); i++)
    //     x[i] = 0.95*x[i];
    // for(int i = 0; i < y.size(); i++)
    //     y[i]++;

    double meX = 0, meY = 0;
    for(double val : x)
        meX += val/x.size();
    for(double val : y)
        meY += val/y.size();

    double dpX = 0, dpY = 0;

    for(double val : x)
        dpX += ((val - meX)*(val - meX))/x.size();
    dpX = sqrt(dpX);
    for(double val : y)
        dpY += ((val - meY)*(val - meY))/y.size();
    dpY = sqrt(dpY);

    vector<double> zx;
    vector<double> zy;

    for(double val : x)
        zx.push_back((val - meX)/dpX);
    for(double val : y)
        zy.push_back((val - meX)/dpY);

    cout << "Medias: " << meX << " " << meY << "\n";
    cout << "Desvio Padrão: " << dpX << " " << dpY << "\n";
    
    for(double val : zx)
        cout << val << " ";
    cout << "\n";
    for(double val : zy)
        cout << val << " ";
    cout << "\n";    

    double Coef = 0;

    for(int i = 0; i < zx.size(); i++)
    {
        Coef += zx[i]*zy[i]/zx.size();
    }

    cout << "Coeficiente Linear: " << Coef << "\n";

    vector<int> casal;
    double mediaCasal = 0;
    for(int i = 0; i < x.size(); i++)
    {
        mediaCasal += (x[i] + y[i])/(x.size());
        casal.push_back(x[i] + y[i]);
    }

    double varCasal = 0;

    for(int i = 0; i < x.size(); i++)
    {
        varCasal += ((x[i] + y[i]) - mediaCasal)*((x[i] + y[i]) - mediaCasal)/(x.size());
    } 

    cout << "A variancia do Casal é: " << varCasal << "\n"; 
}