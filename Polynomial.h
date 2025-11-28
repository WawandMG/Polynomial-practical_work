#pragma once
#include "Monomial.h"
using namespace std;

class Polynomial {
public:
	Monomial* val;
	void push(Monomial* a);
	void Create(wstring s);
	void Create2(wstring s);
	wstring Poly_out();
	double Point_val(vector<int> Power_val);
	Polynomial* Sum(Polynomial* B);
	Polynomial* Multiply(Polynomial* B);
	char IsSingleVar();
	int GetMaxDegree(char variable);
	Polynomial* Copy();
	void RemoveZero();
	std::pair<Polynomial*, Polynomial*> Divide(Polynomial * B);
	Monomial* GetLeading(char variable);
	Polynomial* Derivative(char X, int n);
	std::vector<int> Roots();
	bool Compare(Polynomial* B);
	Polynomial();
	~Polynomial();
};

