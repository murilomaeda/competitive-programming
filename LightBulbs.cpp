#include<bits/stdc++.h>
using namespace std;
int N;
const int MAXN = 210;
int grid[MAXN][MAXN];

int cnt = 0;
map<vector<pair<int,int>>,int> marc;
int query(vector<pair<int,int>> v)
{
    // if(v.size() < N) return -1;
    if(marc[v]) return marc[v];
    cnt++;
    for(auto [i,j] : v)
    {
        grid[i][j] = 1;
    }

    cout << "?\n";
    for(int i = 1; i <= N; i++)
    {
        for(int j = 1; j <= N; j++)
        {
            cout << grid[i][j];
            grid[i][j] = 0;
        }
        cout << "\n";
    }

    int resp; cin >> resp;
    return marc[v] = resp;
}

void printResp(vector<pair<int,int>> v)
{
    for(auto [i,j] : v)
    {
        grid[i][j] = 1;
    }

    cout << "!\n";
    for(int i = 1; i <= N; i++)
    {
        for(int j = 1; j <= N; j++)
            cout << grid[i][j];
        cout << "\n";
    }

    exit(0);
}

//0 -> hor
//1 -> vert
bool isValid(vector<pair<int,int>> v, int type)
{
    if(v.size() < N) return false;

    set<int> aux;

    for(auto [l,c] : v)
    {
        if(type == 0) aux.insert(l);
        else aux.insert(c);
    }

    if(aux.size() == N) return true;
    return false;
}

int getType(pair<int,int> base, pair<int,int> teste, int typeBase)
{
    vector<pair<int,int>> aux = {base,teste};
    int resp = query(aux);

    //Retorna que são diferentes
    if(resp == 2*N - 1) return typeBase^1;
    return typeBase;
}

vector<pair<int,int>> fix(vector<pair<int,int>> v, int type)
{
    set<int> aux;
    vector<pair<int,int>> resp;
    for(auto [l,r] : v)
    {
        if(type == 1)
        {
            if(aux.find(r) == aux.end())
                resp.push_back(make_pair(l,r));
            aux.insert(r);
        }
        else
        {
            if(aux.find(l) == aux.end())
                resp.push_back(make_pair(l,r));
            aux.insert(l);
        }
    }
    return resp;
}

vector<pair<int,int>> calc2(vector<pair<int,int>> v)
{
    //type 0 = horizontal
    //type 1 = vertical

    //Guarda o tipo de c1
    random_shuffle(v.begin(),v.end());
    int base;
    pair<int,int> c1,c2,c3;
    c1 = {1,1}; c2 = {1,2}; c3 = {1,3};

    vector<pair<int,int>> aux1 = {c1,c2}, aux2 = {c1,c3}, aux3 = {c2,c3};

    int r1 = query(aux1);
    if(r1 == 2*N)
        base = 1;
    else if(r1 == N)
        base = 0;
    else
    {
        r1 = query(aux2);
        if(r1 == 2*N)
            base = 1;
        else if(r1 == N)
            base = 0;
        else
        {
            r1 = query(aux3);
            if(r1 == 2*N)
                base = 0;
            else
                base = 1;
        }
    }
    // cerr << "BASE: " << base << "\n";

    vector<pair<int,int>> hor,vert;
    for(auto cur : v)
    {
        if(isValid(hor,0)) return fix(hor,0);
        if(isValid(vert,1)) return fix(vert,1);

        int type = getType(c1,cur,base);
        if(type == 0) hor.push_back(cur);
        else vert.push_back(cur);
    }

    if(isValid(hor,0)) return fix(hor,0);
    if(isValid(vert,1)) return fix(vert,1);
}

vector<pair<int,int>> calc(vector<pair<int,int>> v)
{
    cerr << "Tamaho do vetor: " << v.size() << "||\n";
    if(cnt > 2001) exit(0);
    random_shuffle(v.begin(),v.end());
    if(v.size() == N) return v;

    if(v.size() <= 1350)
    {
        // exit(0);
        return calc2(v);
    }

    vector<pair<int,int>> grupo[2];

    for(auto elem : v)
    {
        int lado = rand()%2;
        grupo[lado].push_back(elem);
    }

    while(grupo[0].size() < N)
    {
        grupo[0].push_back(grupo[1].back());
        grupo[1].pop_back();
    }

    int r1 = query(grupo[0]);
    if(r1 == N*N) return calc(grupo[0]);

    int r2 = query(grupo[1]);
    if(r2 == N*N) return calc(grupo[1]);

    return calc(v);
}


int main()
{
    // cin.tie(0)->sync_with_stdio(0);
    srand(time(0));
    cin >> N;

    vector<pair<int,int>> aux;
    for(int i = 1; i <= N; i++)
    {
        for(int j = 1; j <= N; j++)
        {
            aux.push_back({i,j});
        }
    }

    vector<pair<int,int>> resp = calc(aux);

    printResp(resp);
}
