#include <bits/stdc++.h>
using namespace std;
mt19937 rng(chrono::steady_clock::now().time_since_epoch().count());

pair<vector<pair<int, int>>, map<pair<int,int>, bool>> PruferCode(int N) {
    map<pair<int,int>, bool> emarc;
    vector<pair<int,int>> arestas;
    //-------Prufer code ---------------//
        vector<int> code(N-2);
        for (auto &x : code) x = uniform_int_distribution<int>(1, N)(rng);
        vector<int> grau(N+1);
        for (auto x : code) ++grau[x];
        int p = 0;
        while (grau[++p]);
        int folha = p;

        for (auto x : code)
        {
            emarc[{x,folha}] = true;
            emarc[{folha,x}] = true;
            arestas.emplace_back(x, folha);
            if (--grau[x] == 0 && x < p)
                folha = x;
            else
            {
                while (grau[++p]);
                folha = p;
            }
        }
        arestas.emplace_back(folha, N);
    //----------------------------------//
    shuffle(arestas.begin(), arestas.end(), rng);
    return {arestas, emarc};
}

void subtask1() {
    int N = 1e3;
    int M = uniform_int_distribution<int>(1, (int)1e4)(rng);
    if(M < N - 1) M = N - 1;
    int K = uniform_int_distribution<int>(2, 500)(rng);
    cout << N << " " << M << " " << K << '\n';

    vector<int> nodes;
    for(int i = 1; i <= N; i++) nodes.push_back(i);
    shuffle(nodes.begin(), nodes.end(), rng);

    for(int i = 1; i <= K; i++) cout << nodes[i] << " ";
    cout << "\n";

    auto graph = PruferCode(N);
    vector<pair<int,int>> arestas = graph.first;
    map<pair<int,int>, bool> emarc = graph.second;

    while(arestas.size() < M)
    {
        int A = uniform_int_distribution<int>(1, N)(rng);
        int B = uniform_int_distribution<int>(1, N)(rng);

        if(A != B && !emarc[{A,B}])
            arestas.emplace_back(A,B);
    }

    for (auto [x, y] : arestas)
    {
        int P = uniform_int_distribution<int>(1, (int)1e4)(rng);

        cout << x << " " << y << " " << P << "\n";
    }
}
void subtask2() {
    int N = 1e5;
    int M = N - 1;
    int K = uniform_int_distribution<int>(2, (int)1e4)(rng);
    cout << N << " " << M << " " << K << '\n';

    vector<int> nodes;
    for(int i = 1; i <= N; i++) nodes.push_back(i);
    shuffle(nodes.begin(), nodes.end(), rng);

    for(int i = 1; i <= K; i++) cout << nodes[i] << " ";
    cout << "\n";

    auto graph = PruferCode(N);
    vector<pair<int,int>> arestas = graph.first;
    map<pair<int,int>, bool> emarc = graph.second;

    for (auto [x, y] : arestas)
    {
        int P = uniform_int_distribution<int>(1, (int)1e4)(rng);

        cout << x << " " << y << " " << P << "\n";
    }
}
void maxtest() {
    int N = 1e5;
    int M = uniform_int_distribution<int>(1, (int)3e5)(rng);
    if(M < N - 1) M = N - 1;
    int K = uniform_int_distribution<int>(2, (int)1e4)(rng);
    cout << N << " " << M << " " << K << '\n';

    vector<int> nodes;
    for(int i = 1; i <= N; i++) nodes.push_back(i);
    shuffle(nodes.begin(), nodes.end(), rng);

    for(int i = 1; i <= K; i++) cout << nodes[i] << " ";
    cout << "\n";

    auto graph = PruferCode(N);
    vector<pair<int,int>> arestas = graph.first;
    map<pair<int,int>, bool> emarc = graph.second;

    while(arestas.size() < M)
    {
        int A = uniform_int_distribution<int>(1, N)(rng);
        int B = uniform_int_distribution<int>(1, N)(rng);

        if(A != B && !emarc[{A,B}])
            arestas.emplace_back(A,B);
    }

    for (auto [x, y] : arestas)
    {
        int P = uniform_int_distribution<int>(1, (int)1e4)(rng);

        cout << x << " " << y << " " << P << "\n";
    }
}

int main(int argc, char *argv[])
{
    freopen("in.txt", "w", stdout);
    if (stoi(argv[1]) == 1) subtask1();
    else if (stoi(argv[1]) == 2) subtask2();
    else maxtest();
}
