/**************
		Made by Henrique Vianna && Murilo Maeda
**************/

#include <bits/stdc++.h>
using namespace std;

class Codigo{
	public:
		string codigo;
		vector<double> notas;

		Codigo(string s = "", vector<double> a = {}) : codigo(s), notas(a) { }

		double getAverage(void){
			double s = 0.0;
			for(auto x : notas) s += x;
			return (s / (double) notas.size());
		}

		void printGrades(void){
			cout << "-" << codigo << ": ";

			for(int i = 0; i < notas.size(); i++)
				cout << "(" << notas[i] << ") ";

			cout << " --> Average: " << getAverage() << '\n';
		}

        string getGroup(void)
        {
            char f = codigo[0];
            char s = codigo[1];
            char t = codigo[2];
            char frth = 'z';
            if(codigo.length() >= 4) frth = codigo[3];

            if(f == 'B') return "Biologia";
            if(f == 'F') return "Fisica";
            if(f == 'Q') return "Quimica";
            if(f == 'M') return "Matematica";
            if(f == 'C') return "Compl. de Matematica";
            if(f == 'G') return "Geografia";
            if(f == 'I') return "SAT/TOEFL";
            if(f == 'E') return "Artes";
            if(f == 'L') return "Laboratorio";
            if(f == 'H')
            {
                if(t == '3') return "Sociologia";
                if(t == '4') return "Atualidades";
                return "Historia";
            }
            if(f == 'P')
            {
                if(s == 'G') return "Prova Geral";
                if(s == 'R') return "Prova de Redacao";
                if(t == '5') return "Filosofia";
                return "Portugues";
            }
            if(f == 'T')
            {
                if(frth == 'z') return "Temas Diversos";
                if(t == '4')
                {
                    if(frth == '0') return "AP Literature";
                    if(frth == '1') return "AP Human Geography";
                    if(frth == '2') return "AP Psychology";
                    if(frth == '3') return "AP CS Principles";
                    if(frth == '4') return "AP French";
                }
                if(frth == '0') {return "AP Language";}
                if(frth == '1') return "AP Calculus";
                if(frth == '2') return "AP Chemistry";
                if(frth == '3') return "AP Biology";
                if(frth == '4') return "AP Statistics";
                if(frth == '5') return "AP Physics";
                if(frth == '6') return "AP World History";
                if(frth == '7') return "AP CS A";
                if(frth == '8') return "AP Latin";
                if(frth == '9') return "AP Microeconomics";
            }
            if(f == 'V') return "Verificacao Final";
            return codigo;
        }

        double getSum(void) { double s = 0.0; for(double x : notas) s += x; return s;}
        int getAmount(void) {return notas.size();}
		void insertGrade(double s){ notas.push_back(s); }
		bool operator < (Codigo other){ return getAverage() <= other.getAverage(); }
};

class Materia
{
    public:
        string nome;
        double sum;
        int qtd;
        Materia(string s = "", double b = 0.0, int c = 0) : nome(s), sum(b), qtd(c) { }

        void insertGrades(double a, int b) {sum += a; qtd += b;}

        double getSum(void) {return sum;}

        double getAmount(void) {return qtd;}

        double getTotalAverage()
        {
            return sum/ (double) qtd;
        }

        void printAverage(void){
			cout << "-" << nome << ": ";
			cout << "-> " << getTotalAverage() << '\n';
		}

        string getGp() {return nome;}

        void setGroup(string s) {nome = s;}

        bool operator < (Materia other){ return getTotalAverage() <= other.getTotalAverage(); }

};

string process(string bonga)
{
	int i = 0;
	string s = bonga;
	while(s[i] == 0 || s[i] == 7 || s[i] == 8 || s[i] == 9 || s[i] == 10 || s[i] == 11 || s[i] == 12 || s[i] == 13 || s[i] == 26 || s[i] == 27 || s[i] == ' ')
	{
		s.erase(i,i+1);
		i++;
	}
	i = s.length() - 1;
	while(s[i] == 0 || s[i] == 7 || s[i] == 8 || s[i] == 9 || s[i] == 10 || s[i] == 11 || s[i] == 12 || s[i] == 13 || s[i] == 26 || s[i] == 27 || s[i] == ' ')
	{
		s.erase(i,i+1);
		i--;
	}
	return s;
}

vector<string> splitString(string s){
	vector<string> words;

	string cur = "";

	for(int i = 0; i < (int) s.size(); i++){
		if(s[i] == 0 || s[i] == 7 || s[i] == 8 || s[i] == 9 || s[i] == 10 || s[i] == 11 || s[i] == 12 || s[i] == 13 || s[i] == 26 || s[i] == 27) {words.emplace_back(process(cur)); cur = ""; }
		else { cur += s[i]; }
	}

	// cerr << cur << "\n";
	words.emplace_back(cur);

	return words;
}

int32_t main(void){
	ios_base::sync_with_stdio(false);
	cin.tie(NULL);

	int maxFreq = 0;
	int numberofaces = 0;
	string materia;
	vector<Codigo> codigos;
	vector<double> notas;
    vector<Materia> areas;
	map<double, int> freq;

	while(getline(cin, materia)){
		// cerr << materia << "\n";
		vector<string> aux = splitString(materia);

		Codigo cur;

		for(auto s : aux){
			int f = 0;
			// cerr << s << "\n";
			// if(s == "TE30") cerr << "HELLO";
			// if(s[0] == 0 || s[0] == 7 || s[0] == 8 || s[0] == 9 || s[0] == 10 || s[0] == 11 || s[0] == 12 || s[0] == 13 || s[0] == 26 || s[0] == 27) {f = 1;}
			if(s[0 + f] >= 'A' && (s[0 + f] <= 'Z') && s.back() >= '0' && s.back() <= '9') {if(s[0] == '	') {s.erase(0,1);} cur.codigo = s;}
			else if(s[0 + f] >= '0' && s[0 + f] <= '9' && s.back() >= '0' && s.back() <= '9' && cur.codigo.size() && !(cur.codigo[0] == 'A' && cur.codigo[1] =='R')){
				cur.insertGrade(stod(s)); notas.emplace_back(stod(s));
				freq[(stod(s))]++;
				maxFreq = max(maxFreq, freq[(stod(s))]);
			}
		}
		if(cur.codigo.size() && cur.codigo.size() <= 4 && !(cur.codigo[0] == 'A' && cur.codigo[1] =='R')) {codigos.emplace_back(cur);}
	}

    cout << fixed << setprecision(3);
    cerr << fixed << setprecision(2);
    for(Codigo c : codigos)
    {
        bool achou = false;
        for(Materia &m : areas)
        {
            if(c.getGroup() == m.getGp())
            {
                m.insertGrades(c.getSum(), c.getAmount());
                achou = true;
                break;
            }
        }

        if(achou) continue;

        Materia aux;
        aux.setGroup(c.getGroup());
        aux.insertGrades(c.getSum(),c.getAmount());
        areas.emplace_back(aux);
    }


	double GPA = 0.0;
	for(auto x : notas) {GPA += x; if(x == 10.0) {numberofaces++;}}
	cout << "---------===========+<-{GRADE REPORT}->+===========---------" << "\n\n";
	cout << "Your GPA is: " << (GPA / (double)(notas.size())) << "\n";

	sort(codigos.begin(), codigos.end());
	sort(notas.begin(), notas.end());
    sort(areas.begin(), areas.end());

	cout << "\n\n----==={AVERAGE PER AREA (SORTED BY AVERAGE GRADE)}===----" << "\n\n";

	for(Materia m : areas) m.printAverage();

	cout << "\n----==={PER SUBJECT (SORTED BY AVERAGE GRADE)}===----" << "\n\n";

	for(Codigo c : codigos) {c.printGrades();}

	cout << "\n\n-NUMBER OF ACES: " << numberofaces << "\n";
	cout << "-PERCENTAGE OF ACES: " << ((double) numberofaces/(double)notas.size())*100.0 << "%\n";
	cout << "-NUMBER OF TESTS: " << notas.size() << "\n\n";

	vector<double> modes;

	for(auto it = freq.begin(); it != freq.end(); ++it)
		if(it -> second == maxFreq) modes.emplace_back((it -> first));

	cout << "\n==================// PARA NERDOLAS //==================\n\n";

	cout << "STATISTICS: " << '\n';

	int n = notas.size();

	cout << "-MIN: " << notas[0] << '\n';
	cout << "-Q1: " << notas[n / 4] << '\n';
	cout << "-Q2 (MEDIAN): " << notas[n / 2] << '\n';
	cout << "-Q3: " << notas[n - 1 - (n / 4)] << '\n';
	cout << "-MAX: " << notas[n - 1] << '\n';
	cout << "-RANGE: " << (notas[n - 1] - notas[0]) << "\n";
    cout << "-IQR: "<< notas[n - 1 - (n / 4)] -  notas[n / 4] << "\n";
	cout << "-MODES: (" << modes.size() << ") "; for(auto x : modes) cout << x << ' ' << "\n";
	cout << "\n\n";



	cout << "DELTAS TABLE:\n";

	for(double nextGrade = 0.0; nextGrade <= 10.0; nextGrade += 0.5){
		double newGPA = (GPA + nextGrade)/((double)(n + 1));
		cout << nextGrade << "--> " << newGPA << " and delta " << newGPA - (GPA / (double)(n)) << '\n';
	}

	exit(0);
}
