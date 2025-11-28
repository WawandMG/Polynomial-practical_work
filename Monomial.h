#include<iostream>
#include<vector>
#include<string>
#include<cmath>
#include <stdexcept>
#include <SFML/Graphics.hpp>
#pragma once

class Monomial {
public:
	long double coef;
	std::vector<int> Powers;
	Monomial* prev, * next;
	void Power_push(char c, int n);
	Monomial();
	Monomial(const Monomial* other);
};

