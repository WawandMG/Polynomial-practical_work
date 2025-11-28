#include "Monomial.h"

Monomial::Monomial() {
	std::vector<int> A(26, 0);
	Powers = A;
	coef = 1;
	prev = nullptr;
	next = nullptr;
}

Monomial::Monomial(const Monomial* other) {
	Powers = other->Powers;
	coef = other->coef;
	next = nullptr;
	prev = nullptr;
}

void Monomial::Power_push(char c, int n) {
	Powers[c - 'a'] += n;
}

