#include "List2.h"

List2::List2() {
	first = new Node();
	first->val = nullptr;
	first->next = nullptr;
	first->prev = nullptr;
}

List2::~List2() {
	Node* i = first;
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

void List2::push(Polynomial* nw) {
	Node* L = first;
	while (L != nullptr) {
		if (L->next != nullptr) {
			L = L->next;
		} else {
			Node* Q = new Node();
			Q->prev = L;
			Q->val = nw;
			L->next = Q;
			break;
		}
	}
}


vector<wstring> List2::List_out() {
	vector<wstring> ans;
	Node* i = first;
	while (i != nullptr) {
		wstring s;
		if (i->val != nullptr) {
			s = i->val->Poly_out();
			if (s.size() == 0) {
				s = '0';
			}
			ans.push_back(s);
		}
		i = i->next;
	}
	return ans;
}