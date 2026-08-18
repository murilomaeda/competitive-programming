#include <bits/stdc++.h>
using namespace std;
int sobra = 0;

int nPositive;
vector<bool> answer;
vector<int> marc;

bool test_students(vector<bool> s, int N);

bool query(int ini, int fim, int N)
{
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

double prob = 0.5;
int block;

int individuals(int ini, int fim, int N)
{
    int m = (ini + fim)/2;

    if(query(ini,m,N))
    {
        if(ini == fim)
        {
            answer[ini] = 1;
            return ini;
        }
        else return(individuals(ini,m,N));
    }
    else
    {
        // if(ini == fim)  return -1;
        if(m+1 == fim)
        {
            answer[fim] = 1;
            return fim;
        }
        return individuals(m+1,fim,N);
    }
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
    block = round(bSize(prob,N,P));
    cerr << block << "||\n";

    int ini = 0, fim = ini + block - 1;

    while(ini < N)
    {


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

// int main() {
//     int N, T; double P;
//     scanf("%d %lf %d", &N, &P, &T);
//
//     for (int i = 0; i < T; i++) {
//         std::vector<bool> answer = find_positive(N, P);
//         assert(answer.size() == (size_t)N);
//
//         std::string answer_str(N, ' ');
//         for (int j = 0; j < N; j++)
//             answer_str[j] = answer[j] ? '1' : '0';
//
//         printf("A %s\n", answer_str.c_str());
//         fflush(stdout);
//
//         char verdict;
//         scanf(" %c", &verdict);
//         if (verdict == 'W')
//             exit(0);
//     }
//
//     return 0;
// }
