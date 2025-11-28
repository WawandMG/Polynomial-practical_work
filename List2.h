#pragma once
#include "Polynomial.h"

class List2 {
public:
	struct Node {
		Polynomial* val;
		Node* prev, * next;
	};
	Node* first;
	void push(Polynomial* nw);
	vector<wstring> List_out();
	List2();
	~List2();
};

