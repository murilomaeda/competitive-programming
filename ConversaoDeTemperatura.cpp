#include<bits/stdc++.h>
using namespace std;

int main()
{
	double Celcius; cin >> Celcius;

	double Fahrenheit, Kelvin;

	Fahrenheit = Celcius * 1.8 + 32;
	Kelvin = Celcius + 273.15;

	cout << fixed << setprecision(5) << Kelvin << ", " << Fahrenheit;
}