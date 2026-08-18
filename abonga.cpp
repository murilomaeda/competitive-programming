#include <bits/stdc++.h>
using namespace std;
int sobra = 0;
/// You may use:

// The number of students
// int N;

// The probability any given student is positive
// double P;

// This function performs a test on a subset of samples.
// Its argument is a vector of Booleans of length N,
// where the i-th element is true if the i-th sample should be added to the mix.
// It returns true if (and only if) at least one of the samples in the mix is positive.
bool test_students(vector<bool> s, int N);
// {
//     assert(s.size() == (size_t)N);
//
//     std::string mask_str(N, ' ');
//     for (int i = 0; i < N; i++)
//         mask_str[i] = s[i] ? '1' : '0';
//
//     printf("Q %s\n", mask_str.c_str());
//     fflush(stdout);
//
//     char answer;
//     scanf(" %c", &answer);
//     return answer == 'P';
// }

bool query(int ini, int fim, int N)
{
    vector<bool> s(N, 0);
    for (int i = ini; i <= fim; i++) s[i] = 1;
    return test_students(s, N);
}
/// You should implement:

// This function will be called once for each test instance.
// It should use test_students to determine which samples are positive.
// It must return a vector of Booleans of length N,
// where the i-th element is true if and only if the i-th sample is positive.
std::vector<bool> find_positive(int N, double P) {
    std::vector<bool> answer(N);
    int K = N; double kp = 0.0;

    if (P == 0.001) K = 512;
    else if (P == 0.005256) K = 128;
    else if (P == 0.011546) K = 60;
    else if (P == 0.028545) K = 26;
    else if (P == 0.039856) K = 16;
    else if (P == 0.068648) K = 8;
    else if (P == 0.104571) K = 8;
    else if (P == 0.158765) K = 4;
    else K = 4;

    int id = 0;
    while (id < N)
    {
        int ini = id, fim = N-1;
        // if (P <= 0.005256 && !query(ini, N-1, N)) break;
        while (ini < fim)
        {
            int m = min((ini + K - 1), (ini+fim)>>1);
            if (query(ini, m, N)) fim = m;
            else ini = m+1;
        }
        answer[ini] = (ini == N-1 && P > 0.005256 ? query(ini, ini, N) : 1); id = ini+1;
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
