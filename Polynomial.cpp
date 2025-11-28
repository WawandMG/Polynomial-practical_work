#include "Polynomial.h"

Polynomial::Polynomial() {
	val = nullptr;
}

Polynomial::~Polynomial() {
	Monomial* i = val;
	while (i != nullptr) {
		if (i->next != nullptr) {
			i = i->next;
			delete(i->prev);
		} else {
			delete(i);
			i = nullptr;
		}
	}
}

void Polynomial::push(Monomial* a) {
	Monomial* i = val;
	Monomial* i_last = i;
	if (i == nullptr) {
		val = a;
	}
	while (i != nullptr) {
		if (i->next == nullptr) {
			i_last = i;
		}
		bool Monos_equal = true;
		for (int j = 0; j < 26; j++) {
			if (i->Powers[j] != a->Powers[j]) {
				Monos_equal = false;
				break;
			}
		}
		if (Monos_equal) {
			i->coef += a->coef;
			delete(a);
			return;
		}
		i = i->next;
	}
	if (i_last != nullptr) {
		i_last->next = a;
		a->prev = i_last;
	} 
}


wstring Polynomial::Poly_out() {
	wstring ans = L"";
	Monomial* i = val;
	bool first = true;
	while (i != nullptr) {
		if (i->coef != 0) {
			if (!first) {
				ans += L"+ ";
			}
            ans += to_wstring(i->coef);

			wstring nw = ans;
			if (nw.find(L'.') != std::string::npos) {
				while (nw[nw.size() - 1] == L'0' || nw[nw.size() - 1] == L'.') {
					if (nw[nw.size() - 1] == L'.') {
						nw.pop_back();
						break;
					}
					nw.pop_back();
				}
			}
			if (nw.size() > 0) {
				ans = nw;
			}
			first = false;
			for (int j = 0; j < 26; j++) {
				int Power = i->Powers[j];
				if (Power != 0) {
					ans += 'a' + j;
					ans += '^';
					ans += to_wstring(Power);
				}
			}
			ans += L" ";
		}
		i = i->next;
	}
	if (ans == L"") {
		ans += L'0';
	}
	return ans;
}

void Polynomial::Create(wstring s) {
	int State = 0;
	Monomial* Mono = nullptr;
	wstring Cur_coef = L"";
	int Cur_power = 1;
	wchar_t Cur_var;
	wstring temp;
	bool negative_coef = false;
	for (int i = 0; i < s.size(); i++) {
		if (s[i] != L' ') {
			temp += s[i];
		}
	}
	s = temp;
	if (s.empty()) {
		throw exception("Empty line input");
		return;
	}
	s += L"#";
	for (int i = 0; i < s.size(); i++) {
		wchar_t c = s[i];
		if (c == '\n' || c == '\r') continue;
		switch (State)
		{
			case 0: // Самое начало
				if (c == L'+' || c == L'-') {
					negative_coef = c == L'-';
					Cur_coef = c;
					State = 1;
				}
				else if (c >= L'0' && c <= L'9') {
					Cur_coef += c;
					State = 2;
				}
				else if ((c >= L'a' && c <= L'z') || (c >= L'A' && c <= L'Z')) {
					Cur_coef = L"1";
					Cur_var = towlower(c);
					Cur_power = 1;
					Mono = new Monomial();
					Mono->coef = 1;
					State = 4;
				}
				else {
					// ОШИБКА
					throw exception("Unaccaptable input");
					if (Mono) 
						delete Mono;
					return;
				}
				break;
			case 1: // После выбора знака коэффицнта
				if (c >= L'0' && c <= L'9') {
					Cur_coef += c;
					State = 2;
				}
				else if ((c >= L'a' && c <= L'z') || (c >= L'A' && c <= L'Z')) {
					Cur_coef = L"1";
					Cur_var = towlower(c);
					Cur_power = 1;
					Mono = new Monomial();
					Mono->coef = negative_coef ? -1.0 : 1.0;
					State = 4;
				}
				else {
					// ОШИБКА
					throw exception("After the +/- sign \nthere must be a coefficient or variable");
					if (Mono) 
						delete Mono;
					return;
				}
				break;
			case 2:	// обработка целого/дробного коэффициента
				if (c >= L'0' && c <= L'9') {
					Cur_coef += c;
				}
				else if (c == L'.' || c == L',') {
					if (Cur_coef.find(L'.') != wstring::npos) {
						// ОШИБКА
						throw exception("Multiple points within one coefficient");
						if (Mono) 
							delete Mono;
						return;
					}
					Cur_coef += L'.';
					State = 3;
				}
				else if ((c >= L'a' && c <= L'z') || (c >= L'A' && c <= L'Z')) {
					Cur_var = towlower(c);
					Cur_power = 1;
					Mono = new Monomial();
					Mono->coef = stod(Cur_coef);
					State = 4;
				}
				else if (c == L'+' || c == L'-' || c == L'#') {
					// Завершение числового одночлена, устанавливаем только коэффициент!
					Mono = new Monomial();
					Mono->coef = stod(Cur_coef);
					this->push(Mono);
					// Сброс
					Cur_coef = L"";
					negative_coef = (c == L'-');
					if (c == L'-') {
						Cur_coef += L"-";
					}
					Mono = nullptr;
					State = (c == L'+' || c == L'-') ? 1 : 0;
				}
				else {
					// ОШИБКА
					throw exception("Invalid character after coefficient");
					if (Mono) 
						delete Mono;
					return;
				}
				break;
			case 3: // дробная часть коэффициента
				if (c >= L'0' && c <= L'9') {
					Cur_coef += c;
				}
				else if (c == L'.' || c == L',') {
					// ОШИБКА
					throw exception("Multiple points within one coefficient");
					if (Mono) 
						delete Mono;
					return;
				}
				else if ((c >= L'a' && c <= L'z') || (c >= L'A' && c <= L'Z')) {
					Cur_var = towlower(c);
					Cur_power = 1;
					Mono = new Monomial();
					Mono->coef = stod(Cur_coef);
					State = 4;
				}
				else if (c == L'+' || c == L'-' || c == L'#') {
					if (Cur_coef.back() == L'.') {
						// ОШИБКА
						throw exception("The coefficient ends with a period");
						if (Mono) 
							delete Mono;
						return;
					}
					Mono = new Monomial();
					Mono->coef = stod(Cur_coef);
					this->push(Mono);
					Cur_coef = L"";
					negative_coef = (c == L'-');
					if (c == L'-') {
						Cur_coef += L"-";
					}
					Mono = nullptr;
					State = (c == L'+' || c == L'-') ? 1 : 0;
				}
				else {
					// ОШИБКА
					throw exception("Invalid character \nin the fractional part of the coefficient");
					if (Mono) 
						delete Mono;
					return;
				}
				break;

			case 4: // обработка переменной
				if (c == L'^') {
					State = 5;
				}
				else if ((c >= L'a' && c <= L'z') || (c >= L'A' && c <= L'Z')) {
					if (!Mono) {
						// ОШИБКА
						throw exception("The monomial was not initialized correctly.");
						return;
					}
					Mono->Power_push(Cur_var, Cur_power);
					Cur_var = towlower(c);
					Cur_power = 1;
				}
				else if (c == L'+' || c == L'-' || c == L'#') {
					if (!Mono) {// ОШИБКА
						throw exception("How did we get here?");
						return;
					}
					Mono->Power_push(Cur_var, Cur_power);
					this->push(Mono);
					Cur_coef = L"";
					negative_coef = (c == L'-');
					if (c == L'-') {
						Cur_coef += L"-";
					}
					Mono = nullptr;
					State = (c == L'+' || c == L'-') ? 1 : 0;
				}
				else {
					// ОШИБКА
					throw exception("Invalid character after variable");
					delete Mono;
					return;
				}
				break;

			case 5: // ожидание степени
				if (c >= L'0' && c <= L'9') {
					Cur_power = 0;
					Cur_power += c - L'0';
					State = 6;
				}
				else if (c == L'-') {
					// ОШИБКА
					throw exception("Negative degree is not allowed");
					return;
				}
				else {
					// ОШИБКА: После ^ должна идти степень
					throw exception("Invalid character after degree sign");
					delete Mono;
					return;
				}
				break;
			case 6: // обработка степени
				if (c >= L'0' && c <= L'9') {
					Cur_power *= 10;
					Cur_power += c - L'0';
				}
				else if ((c >= L'a' && c <= L'z') || (c >= L'A' && c <= L'Z')) {
					if (!Mono) {
						throw exception("How did get here?");
						return;
					}
					//if (Cur_power == 0) {
					//	delete Mono;
					//	break;
					//}
					Mono->Power_push(Cur_var, Cur_power);
					Cur_power = 1;
					Cur_var = towlower(c);
					State = 4;
				}
				else if (c == L'+' || c == L'-' || c == L'#') {
					if (!Mono) {
						return;
					}
					//if (Cur_power == 0) {
					//	delete Mono;
					//	return;
					//}
					Mono->Power_push(Cur_var, Cur_power);
					this->push(Mono);
					Cur_coef = L"";
					Cur_power = 0;
					negative_coef = (c == L'-');
					if (c == L'-') {
						Cur_coef += L"-";
					}
					Mono = nullptr;
					State = (c == L'+' || c == L'-') ? 1 : 0;
				}
				else {
					// ОШИБКА
					throw exception("Invalid character in degree");
					delete Mono;
					return;
				}
				break;
			default:
				break;
		}
	}
	
}


void Polynomial::Create2(wstring s) {
	int State = 0;
	Monomial* Mono = nullptr;
	wstring Cur_coef = L"";
	int Cur_power = 1;
	wchar_t Cur_var;
	wstring temp;
	bool negative_coef = false;
	for (int i = 0; i < s.size(); i++) {
		if (s[i] != L' ') {
			temp += s[i];
		}
	}
	s = temp;
	if (s.empty()) {
		return;
	}
	s += L"#";
	for (int i = 0; i < s.size(); i++) {
		wchar_t c = s[i];
		switch (State)
		{
		case 0: // Самое начало
			if (c == L'+' || c == L'-') {
				negative_coef = c == L'-';
				Cur_coef = c;
				State = 1;
			}
			else if (c >= L'0' && c <= L'9') {
				Cur_coef += c;
				State = 2;
			}
			else if ((c >= L'a' && c <= L'z') || (c >= L'A' && c <= L'Z')) {
				Cur_coef = L"1";
				Cur_var = towlower(c);
				Cur_power = 1;
				Mono = new Monomial();
				Mono->coef = 1;
				State = 4;
			}
			else {
				if (Mono)
					delete Mono;
				return;
			}
			break;
		case 1: // После выбора знака коэффицнта
			if (c >= L'0' && c <= L'9') {
				Cur_coef += c;
				State = 2;
			}
			else if ((c >= L'a' && c <= L'z') || (c >= L'A' && c <= L'Z')) {
				Cur_coef = L"1";
				Cur_var = towlower(c);
				Cur_power = 1;
				Mono = new Monomial();
				Mono->coef = negative_coef ? -1.0 : 1.0;
				State = 4;
			}
			else {
				if (Mono)
					delete Mono;
				return;
			}
			break;
		case 2:	// обработка целого/дробного коэффициента
			if (c >= L'0' && c <= L'9') {
				Cur_coef += c;
			}
			else if (c == L'.' || c == L',') {
				if (Cur_coef.find(L'.') != wstring::npos) {
					if (Mono)
						delete Mono;
					return;
				}
				Cur_coef += L'.';
				State = 3;
			}
			else if ((c >= L'a' && c <= L'z') || (c >= L'A' && c <= L'Z')) {
				Cur_var = towlower(c);
				Cur_power = 1;
				Mono = new Monomial();
				Mono->coef = stod(Cur_coef);
				State = 4;
			}
			else if (c == L'+' || c == L'-' || c == L'#') {
				// Завершение числового одночлена, устанавливаем только коэффициент!
				Mono = new Monomial();
				Mono->coef = stod(Cur_coef);
				this->push(Mono);
				// Сброс
				Cur_coef = L"";
				negative_coef = (c == L'-');
				if (c == L'-') {
					Cur_coef += L"-";
				}
				Mono = nullptr;
				State = (c == L'+' || c == L'-') ? 1 : 0;
			}
			else {
				if (Mono)
					delete Mono;
				return;
			}
			break;
		case 3: // дробная часть коэффициента
			if (c >= L'0' && c <= L'9') {
				Cur_coef += c;
			}
			else if (c == L'.' || c == L',') {
				if (Mono)
					delete Mono;
				return;
			}
			else if ((c >= L'a' && c <= L'z') || (c >= L'A' && c <= L'Z')) {
				Cur_var = towlower(c);
				Cur_power = 1;
				Mono = new Monomial();
				Mono->coef = stod(Cur_coef);
				State = 4;
			}
			else if (c == L'+' || c == L'-' || c == L'#') {
				if (Cur_coef.back() == L'.') {
					if (Mono)
						delete Mono;
					return;
				}
				Mono = new Monomial();
				Mono->coef = stod(Cur_coef);
				this->push(Mono);
				Cur_coef = L"";
				negative_coef = (c == L'-');
				if (c == L'-') {
					Cur_coef += L"-";
				}
				Mono = nullptr;
				State = (c == L'+' || c == L'-') ? 1 : 0;
			}
			else {
				if (Mono)
					delete Mono;
				return;
			}
			break;

		case 4: // обработка переменной
			if (c == L'^') {
				State = 5;
			}
			else if ((c >= L'a' && c <= L'z') || (c >= L'A' && c <= L'Z')) {
				if (!Mono) {
					return;
				}
				Mono->Power_push(Cur_var, Cur_power);
				Cur_var = towlower(c);
				Cur_power = 1;
			}
			else if (c == L'+' || c == L'-' || c == L'#') {
				if (!Mono) {
					return;
				}
				Mono->Power_push(Cur_var, Cur_power);
				this->push(Mono);
				Cur_coef = L"";
				negative_coef = (c == L'-');
				if (c == L'-') {
					Cur_coef += L"-";
				}
				Mono = nullptr;
				State = (c == L'+' || c == L'-') ? 1 : 0;
			}
			else {
				delete Mono;
				return;
			}
			break;

		case 5: // ожидание степени
			if (c >= L'0' && c <= L'9') {
				Cur_power = 0;
				Cur_power += c - L'0';
				State = 6;
			}
			else if (c == L'-') {
				return;
			}
			else {
				delete Mono;
				return;
			}
			break;
		case 6: // обработка степени
			if (c >= L'0' && c <= L'9') {
				Cur_power *= 10;
				Cur_power += c - L'0';
			}
			else if ((c >= L'a' && c <= L'z') || (c >= L'A' && c <= L'Z')) {
				if (!Mono) {
					return;
				}
				//if (Cur_power == 0) {
				//	delete Mono;
				//	break;
				//}
				Mono->Power_push(Cur_var, Cur_power);
				Cur_power = 1;
				Cur_var = towlower(c);
				State = 4;
			}
			else if (c == L'+' || c == L'-' || c == L'#') {
				if (!Mono) {
					return;
				}
				//if (Cur_power == 0) {
				//	delete Mono;
				//	return;
				//}
				Mono->Power_push(Cur_var, Cur_power);
				this->push(Mono);
				Cur_coef = L"";
				Cur_power = 0;
				negative_coef = (c == L'-');
				if (c == L'-') {
					Cur_coef += L"-";
				}
				Mono = nullptr;
				State = (c == L'+' || c == L'-') ? 1 : 0;
			}
			else {
				delete Mono;
				return;
			}
			break;
		default:
			break;
		}
	}

}

bool Polynomial::Compare(Polynomial* B) {
	Monomial* i = val;
	Monomial* j = B->val;
	bool ans = true;
	while (i != nullptr && j != nullptr && ans) {
		bool eq = i->coef == j->coef;
		for (int h = 0; h < 26 && eq; h++) {
			eq = i->Powers[h] == j->Powers[h];
		}
		ans = eq;
		i = i->next;
		j = j->next;
	}
	if (!ans || (i == nullptr && j != nullptr) || (i != nullptr && j == nullptr)) {
		ans = false;
		return ans;
	}
	return ans;
}

Polynomial* Polynomial::Sum(Polynomial* B) {
	Polynomial* ANS = new Polynomial();
	Monomial* i = val;
	Monomial* A;
	while (i != nullptr) {
		A = new Monomial(i);
		ANS->push(A);
		i = i->next;
	}
	i = B->val;
	while (i != nullptr) {
		A = new Monomial(i);
		ANS->push(A);
		i = i->next;
	}
	return ANS;
}

Polynomial* Polynomial::Multiply(Polynomial* B) {
	Polynomial* ANS = new Polynomial();
	Monomial* i = val;
	Monomial* j = B->val;
	while (i != nullptr) {
		j = B->val;
		while (j != nullptr) {
			Monomial* N = new Monomial(i);
			N->coef *= j->coef;
			for (int h = 0; h < 26; h++) {
				N->Powers[h] += j->Powers[h];
			}
			ANS->push(N);
			j = j->next;
		}
		i = i->next;
	}
	return ANS;
}

Polynomial* Polynomial::Derivative(char X, int n) {
	Polynomial* ANS = new Polynomial();
	Monomial* i = val;
	while (i != nullptr) {
		Monomial* N = new Monomial(i);
		ANS->push(N);
		i = i->next;
	}
	i = ANS->val;
	while (i != nullptr) {
		if (i->Powers[X - 'a'] > 0) {
			int P = 1, P1 = i->Powers[X - 'a'], total_p = 1;
			for (int i = 0; i < n; i++) {
				P = P1;
				P1--;
				total_p *= P;
			}
			if (P1 < 0) {
				throw exception("Too big N, degree of viriable turned negative");
				return this;
			} else {
				i->coef *= total_p;
				i->Powers[X - 'a'] = P1;
			}
		}
		i = i->next;
	}
	return ANS;
}

char Polynomial::IsSingleVar() {
	char variable = '1'; 
	int varCount = 0;
	bool b = true;
	Monomial* cur = val;
	while (cur != nullptr) {
		for (int i = 0; i < 26; i++) {
			if (cur->Powers[i] > 0) {
				if (b) {
					variable = '\0';
					b = false;
				}
				char curVar = 'a' + i;
				if (variable == '\0') {
					variable = curVar;
					varCount = 1;
				}
				else if (variable != curVar) {
					return '\0';  
				}
			}
		}
		cur = cur->next;
	}

	return varCount <= 1 ? variable : '\0';
}
int Polynomial::GetMaxDegree(char variable) {
	int maxDegree = -1;
	Monomial* current = val;

	while (current != nullptr) {
		int degree = current->Powers[variable - 'a'];
		if (degree > maxDegree) {
			maxDegree = degree;
		}
		current = current->next;
	}

	return maxDegree;
}
Polynomial* Polynomial::Copy() {
	Polynomial* copy = new Polynomial();
	Monomial* cur = val;

	while (cur != nullptr) {
		Monomial* newMono = new Monomial(cur);
		copy->push(newMono);
		cur = cur->next;
	}

	return copy;
}
void Polynomial::RemoveZero() {
	Monomial* current = val;

	while (current != nullptr) {
		Monomial* next = current->next;

		if (abs(current->coef) < 1e-10) {
			if (current->prev) {
				current->prev->next = current->next;
			}
			else {
				val = current->next;
			}

			if (current->next) {
				current->next->prev = current->prev;
			}

			delete current;
		}

		current = next;
	}
}
Monomial* Polynomial::GetLeading(char variable) {
	if (!val)
		return nullptr;

	Monomial* leadingTerm = val;
	int maxDegree = val->Powers[variable - 'a'];

	Monomial* current = val->next;
	while (current != nullptr) {
		int currentDegree = current->Powers[variable - 'a'];
		if (currentDegree > maxDegree) {
			maxDegree = currentDegree;
			leadingTerm = current;
		}
		current = current->next;
	}

	return leadingTerm;
}

std::pair<Polynomial*, Polynomial*> Polynomial::Divide(Polynomial* B) {
	char A_var = this->IsSingleVar();
	char B_var = B->IsSingleVar();

	if (A_var == '\0') {
		throw std::exception("Polynomial A has more than 1 variable \nor is empty");
	}
	if (B_var == '\0') {
		throw std::exception("Polynomial B has more than 1 variable \nor is empty");
	}
	if (A_var != B_var && (B_var != '1' && A_var != '1')) {
		throw std::exception("Polynomials A and B \nhave different variables");
	}

	if (B->val == nullptr) {
		throw std::exception("Division by zero polynomial");
	}

	char variable = A_var;

	Polynomial* dividend = this->Copy();  // Делимое
	Polynomial* divisor = B->Copy();      // Делитель
	Polynomial* quotient = new Polynomial();  // Частное
	dividend->RemoveZero();
	divisor->RemoveZero();

	if (dividend->val == nullptr) {
		Polynomial* remainder = new Polynomial();
		delete divisor;
		return std::make_pair(quotient, remainder);
	}

	if (divisor->val == nullptr) {
		delete dividend;
		delete divisor;
		delete quotient;
		throw std::exception("Division by zero polynomial after removing zero terms");
	}

	int divisorDegree = divisor->GetMaxDegree(variable);

	while (dividend->val != nullptr) {
		dividend->RemoveZero();

		if (dividend->val == nullptr) break;

		int dividendDegree = dividend->GetMaxDegree(variable);

		if (dividendDegree < divisorDegree) {
			break;
		}

		Monomial* dividendLeading = dividend->GetLeading(variable);
		Monomial* divisorLeading = divisor->GetLeading(variable);

		if (!dividendLeading || !divisorLeading) {
			break;
		}

		Monomial* quotientTerm = new Monomial();
		quotientTerm->coef = dividendLeading->coef / divisorLeading->coef;

		bool canDivide = true;
		for (int i = 0; i < 26; i++) {
			int resultDegree = dividendLeading->Powers[i] - divisorLeading->Powers[i];
			if (resultDegree < 0) {
				canDivide = false;
				break;
			}
			quotientTerm->Powers[i] = resultDegree;
		}

		if (!canDivide) {
			delete quotientTerm;
			break; 
		}

		quotient->push(quotientTerm);

		Polynomial* quotientMonomial = new Polynomial();
		Monomial* quotientCopy = new Monomial();
		quotientCopy->coef = quotientTerm->coef;
		for (int i = 0; i < 26; i++) {
			quotientCopy->Powers[i] = quotientTerm->Powers[i];
		}
		quotientMonomial->push(quotientCopy);

		Polynomial* product = divisor->Multiply(quotientMonomial);

		Monomial* productTerm = product->val;
		while (productTerm != nullptr) {
			Monomial* negTerm = new Monomial();
			negTerm->coef = -productTerm->coef; 
			for (int i = 0; i < 26; i++) {
				negTerm->Powers[i] = productTerm->Powers[i];
			}
			dividend->push(negTerm);
			productTerm = productTerm->next;
		}

		delete quotientMonomial;
		delete product;

		dividend->RemoveZero();
	}

	Polynomial* remainder = dividend;

	delete divisor;

	quotient->RemoveZero();
	remainder->RemoveZero();

	return std::make_pair(quotient, remainder);
}

std::vector<int> Polynomial::Roots() {
	char variable = this->IsSingleVar();
	if (variable == '\0') {
		throw std::exception("Integer root finding is not applicable \nto polynomials with multiple variables");
	}
	if (variable == '1') {
		throw std::exception("Cannot find roots of a constant polynomial");
	}

	std::vector<int> roots;
	long double constantTerm = 0;
	Monomial* current = val;
	while (current != nullptr) {
		bool isConstant = true;
		for (int i = 0; i < 26; i++) {
			if (current->Powers[i] > 0) {
				isConstant = false;
				break;
			}
		}
		if (isConstant) {
			constantTerm = current->coef;
			break;
		}
		current = current->next;
	}

	if (abs(constantTerm) < 1e-10) {
		roots.push_back(0);
	}

	if (abs(constantTerm) >= 1e-10) {
		if (abs(constantTerm - round(constantTerm)) > 1e-10) {
			return roots; 
		}

		int constInt = (int)round(constantTerm);
		std::vector<int> divisors;

		for (int i = 1; i <= abs(constInt); i++) {
			if (constInt % i == 0) {
				divisors.push_back(i);
				if (i != 1) {
					divisors.push_back(-i);
				}
			}
		}
		if (constInt > 0) {
			divisors.push_back(-1);
		}

		for (int candidate : divisors) {
			std::vector<int> values(26, 0);
			values[variable - 'a'] = candidate;

			double result = this->Point_val(values);

			if (abs(result) < 1e-10) {
				roots.push_back(candidate);
			}
		}
	}

	std::sort(roots.begin(), roots.end());
	roots.erase(std::unique(roots.begin(), roots.end()), roots.end());

	return roots;
}



double Polynomial::Point_val(vector<int> Power_val) { // Косяк где-то здесь
	Monomial* i = val;
	double ans = 0;
	double extra = 1;
	while (i != nullptr) {
		vector<int> Pw = i->Powers;
		double temp = 1;
		for (int h = 0; h < 26; h++) {
			temp = 1;
			for (int j = 0; j < Pw[h]; j++) {
				temp *= Power_val[h];
			}
			extra *= temp;
		}
		ans += extra * i->coef;
		extra = 1;
		i = i->next;
	}
	return ans;
}