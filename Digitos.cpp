#include<bits/stdc++.h>
using namespace std;
const int MAXN = 1e3 + 10;
int n;
int v[MAXN];

vector<int> add1(vector<int> num)
{
    vector<int> resp;

    int extra = 1;

    for(int i = num.size() - 1; i >= 0; i--)
    {
        int nw = num[i] + extra;
        if(nw == 10) extra = 1;
        else extra = 0;

        resp.push_back(nw % 10);
    }

    if(extra) resp.push_back(extra);

    reverse(resp.begin(),resp.end());

    // for(int i = 0; i < num.size(); i++) cerr << num[i];
    // cerr << "\n";

    // for(int i = 0; i < resp.size(); i++) cerr << resp[i];

    // cerr << "\n\n";

    return resp;
}

bool comp(vector<int> num, int i, int j)
{
    for(int k = 0; k < num.size(); k++)
        if(num[k] != v[i + k])
            return false;

    return true;
}

pair<int,int> test(int ini, int fim)
{

    vector<int> aux;
    for(int i = ini; i <= fim; i++)
        aux.push_back(v[i]);

    vector<int> nxt = add1(aux);

    if(fim + nxt.size() > n) return {-1, -1};

    if(comp(nxt,fim + 1, fim + nxt.size())) return {fim + 1, fim + nxt.size()};
    else return {-1, -1};
}

bool solve(int ini, int fim)
{
    if(fim == n) return true;

    // cerr << ini << " " << fim << "||\n";

    auto nxt = test(ini,fim);
    pair<int,int> negative = {-1,-1};
    if(nxt == negative) return false;
    else return solve(nxt.first, nxt.second);
}

int main()
{
    cin.tie(0)->sync_with_stdio(0);

    cin >> n;
    for(int i = 1; i <= n; i++)
        cin >> v[i];

    for(int i = 0; i < n; i++)
    {
        if(solve(1,1 + i))
        {
            for(int j = 1; j <= i + 1; j++) cout << v[j];
            break;
        }
        // cerr << "\n";
    }


}
