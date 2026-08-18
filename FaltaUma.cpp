#include<bits/stdc++.h>
using namespace std;

const int MAXN = 40330;
//pos e num
int marc[9][9];

int main()
{
    cin.tie(0)->sync_with_stdio(0);
    int n; cin >> n;

    int fat = 1;
    for(int i = 1; i <= n; i++) fat *= i;
    int aux = fat / n;

    for(int i = 0; i < fat - 1; i++)
    {
        for(int j = 1; j <= n; j++)
        {
            int a; cin >> a;
            marc[j][a]++;
        }
    }

    int resp[9];
    for(int i = 1; i <= n; i++)
    {
        for(int j = 1; j <= n; j++)
        {
            if(marc[i][j] != aux) resp[i] = j;
        }
    }

    for(int i = 1; i <= n; i++)
    {
        cout << resp[i] << " ";
    }
}
