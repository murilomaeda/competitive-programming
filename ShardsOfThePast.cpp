#include<bits/stdc++.h>
int LOG = 15;
using namespace std;

int comeco;
int walk(int x, int first)
{
    vector<int> ini(x + 1);
    vector<int> fim(x + 1);

    ini[0] = first;
    int aux;
    for(int i = 1; i <= x; i++)
    {
        cout << "L\n";
        cin >> ini[i];
    }

    cout << "L\n";
    cin >> aux;

    for(int i = 1; i <= x; i++)
    {
        cout << "L\n";
        cin >> aux;
    }
    cout << "S\n";

    for(int i = 1; i <= x; i++)
    {
        cout << "R\n";
        cin >> aux;
    }
    cout << "R\n";
    cin >> fim[0];

    for(int i = 1; i <= x; i++)
    {
        cout << "R\n";
        cin >> fim[i];
    }
    comeco = fim[x];

    reverse(fim.begin(),fim.end());

    int resp = -1;
    for(int i = 0; i <= x; i++)
    {
        if(fim[i] != ini[i]) resp = 2*(x + 1) - (i + 1);
    }

    return resp;
}

bool test1()
{
    int aux;
    cout << "L\n";
    cin >> aux;
    cout << "S\n";
    cout << "R\n";
    // cin >> aux;
    int novo; cin >> novo;
    if(novo != comeco)
    {
        comeco = novo;
        return true;
    }
    else
        return false;
}
int main()
{
    cin >> comeco;

    if(test1()) {cout << 1; return 0;}

    for(int i = 0; i <= LOG; i++)
    {
        int resp = walk(1 << i,comeco);
        if(resp != -1) {cout << resp; return 0;}
    }
}
