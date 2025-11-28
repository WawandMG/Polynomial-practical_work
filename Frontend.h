#pragma once
#include "List2.h"
#include <SFML/Graphics.hpp>
namespace Frontend {
	void Main_func();
	void Save();
	void Load();
	void Test(List2 &L);
	void Init(sf::Font& font);
	void Init_buttons();
	int Inp_int(wstring s);
	char Inp_wstr(wstring s);
	void Call_butt_func(int x, int y);
	Polynomial* Find_poly(wstring Input);
	void Render(sf::RenderWindow &window);
	void Render_text(sf::RenderWindow &window);
	void Render_extra(sf::RenderWindow &window, int Num_of_input);
	void Render_buttons(sf::RenderWindow& window);
	void Render_exception(sf::RenderWindow& window, string Error_text);
	void Render_func_window(sf::RenderWindow& window, wstring s);
};