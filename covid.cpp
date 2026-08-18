#include <bits/stdc++.h>
using namespace std;
int sobra = 0;

int nPositive;
vector<bool> answer;
vector<int> marc;

bool test_students(vector<bool> s, int N)
{
    assert(s.size() == (size_t)N);

    std::string mask_str(N, ' ');
    for (int i = 0; i < N; i++)
        mask_str[i] = s[i] ? '1' : '0';

    printf("Q %s\n", mask_str.c_str());
    fflush(stdout);

    char answer;
    scanf(" %c", &answer);
    return answer == 'P';
}
bool query(int ini, int fim, int N)
{
    // cerr << ini << " " << fim << "||\n";
    vector<bool> s(N, 0);
    for (int i = ini; i <= fim; i++) s[i] = 1;
    return test_students(s, N);
}

int round(int x)
{
    // return x;
    int aux = 1;

    while(aux <= x) aux *= 2;
    return aux;
}

int bSize(double prob, int N, double P)
{
    double curP = 1;
    int resp = 0;
    for(int i = 1; i <= N && curP >= prob; i++)
    {
        resp = i;
        curP *= (1 - P);
    }
    return resp - 1;
}

double prob = 0.50;
int block;

int individuals(int ini, int fim, int N)
{
    if(ini == fim)
    {
        answer[ini] = 1;
        return ini;
    }

    int m = (ini + fim)/2;

    if(query(ini,m,N))
        return(individuals(ini,m,N));
    else
        return individuals(m+1,fim,N);
}
/// You should implement:

// This function will be called once for each test instance.
// It should use test_students to determine which samples are positive.
// It must return a vector of Booleans of length N,
// where the i-th element is true if and only if the i-th sample is positive.
vector<bool> find_positive(int N, double P)
{

    answer.clear();
    answer.resize(N);
    if(N == 1) block = 1;
    else if (P == 0.001) block = 512;
    else if (P == 0.005256) block = 128;
    else if (P == 0.011546) block = 60;
    else if (P == 0.028545) block = 26;
    else if (P == 0.039856) block = 16;
    else if (P == 0.068648) block = 8;
    else if (P == 0.104571) block = 8;
    else if (P == 0.158765) block = 4;
    else block = 4;
    // cerr << block << "||\n";
    // block = 4;

    int ini = 0, fim = ini + block - 1;

    while(ini < N)
    {
        // fim = min((ini + m) >> 1, fim)
        // if(P == 0.158765 && !query(ini,N-1,N)) break;

        if(!query(ini,fim,N))
        {
            ini = fim + 1;
            fim = min(N - 1, ini + block - 1);
        }
        else
        {
            ini = individuals(ini,fim,N) + 1;
            fim = min(N - 1, ini + block - 1);
        }

    }

    return answer;
}

int main() {
    int N, T; double P;
    scanf("%d %lf %d", &N, &P, &T);

    for (int i = 0; i < T; i++) {
        std::vector<bool> answer = find_positive(N, P);
        assert(answer.size() == (size_t)N);

        std::string answer_str(N, ' ');
        for (int j = 0; j < N; j++)
            answer_str[j] = answer[j] ? '1' : '0';

        printf("A %s\n", answer_str.c_str());
        fflush(stdout);

        char verdict;
        scanf(" %c", &verdict);
        if (verdict == 'W')
            exit(0);
    }

    return 0;
}
