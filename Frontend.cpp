#include "Frontend.h"
#include <fstream>
#include <SFML/Audio.hpp>
sf::Color color1(252, 255, 252); // Белый
sf::Color color2(35, 87, 137); // синий стандарт для основного окна
sf::Color color2_1(22, 58, 112); // темный синий обводка основного окна
sf::Color color2_2(135, 169, 201); // Окно ошибки синий
sf::Color color2_3(214, 236, 240); // Задний фон текста ошибки
sf::Color color3(193, 41, 46); // красынй стандарт для основного окна
sf::Color color3_1(193, 41, 46); // темный красный для обводки оснвного окна
sf::Color color3_2(224, 173, 173); // Окно ошибки красный
sf::Color color3_3(137, 2, 62); // Темный красыный - текст на экране ошибки

sf::Color color4_1(3, 25, 38); // Очень темный цвет
sf::Color color4_2(70, 129, 137); // Чуть-чуть светлее
sf::Color color4_2_1(90, 149, 157); 
sf::Color color4_3(119, 172, 162); // Ваще светло
sf::Color color4_4(169, 221, 214); // ещё светленький

bool WINDOW_ERROR = true;

//bool dfa(int a, int b) {
//    for (int i = 0; i < a; ++i) {
//        if (i == 5) {
//            throw exception("Oshibka");
//        }
//    }
//}
//
//void ValidateINput() {
//    try {
//
//        dfa(10, -6);
//
//    }
//    catch (std::exception& e) {
//        cout << e.what();
//    }
//}

List2 L;
wstring Input;
wstring Input_a;
wstring Input_b;
wstring Input_x;
wstring Input_n;
const int LENGTH = 1200, HEIGHT = 800;


int Scroll_y = 0;

// Левый верхний угол - 820 50
// Кнопки 3 в ряду по 4 ряда
// Ширина - 95 отступы - 23 снаружи и 10 внутри
// Высота - 120 отступы - 10

struct Button {
    Button(wstring note_, float x_, float y_, float Height_, float Width_);
    float x;
    float y;
    float Height;
    float Width;
    wstring note;
};

Button::Button(wstring note_ = L"nope :(", float x_ = 843, float y_ = 74, float Height_ = 135, float Width_ = 108) {
    x = x_;
    y = y_;
    Height = Height_;
    Width = Width_;
    note = note_;
}

vector<Button> Buttons;
void Frontend::Main_func() {
    sf::RenderWindow Extra_window(sf::VideoMode(600, 402), L"Parametres input", sf::Style::Default);
    sf::RenderWindow window(sf::VideoMode(LENGTH, HEIGHT), L"Goyda_protocol", sf::Style::Default);
    Extra_window.setPosition(sf::Vector2i(1300, 500));
    window.setPosition(sf::Vector2i(100, 100));     
    Extra_window.setVerticalSyncEnabled(true);
    window.setVerticalSyncEnabled(true);

    sf::Music Ya_ruski;
    Ya_ruski.openFromFile("Ya_ruski.mp3");
    Ya_ruski.play();
    
    Buttons.push_back(Button(L"Val \nat point"));       // 0
    Buttons.push_back(Button(L"Compare \nA and B"));       // 1
    Buttons.push_back(Button(L"Sum \nA and B"));    // 2
    Buttons.push_back(Button(L"Multiply \nA and B"));    // 3
    Buttons.push_back(Button(L"Derivative\nof A"));           // 4
    Buttons.push_back(Button(L"Devision \nof A by B"));             // 5
    Buttons.push_back(Button(L"Roots \nof A"));                // 6
    Buttons.push_back(Button(L"Useless \nbutton"));       // 7
    Buttons.push_back(Button(L"Delete A"));             // 8
    Buttons.push_back(Button(L"Useless \nbutton2"));             // 9
    Buttons.push_back(Button(L"SAVE"));                 // 10
    Buttons.push_back(Button(L"LOAD"));                 // 11
    Init_buttons();
    Test(L);

    // ПРОБА
    //color2 = color4_1;
    //color3 = color4_2;
    //color1 = color4_4;

    //color2_2 = color4_3;
    //color3_2 = color4_2_1;
    //color3_3 = color4_1;
    // ПРОБА

    int Num_of_input = 0;
    Input = L"> ";
    Input_a = L"A > 0";
    Input_b = L"B > 1";
    Input_x = L"X > x";
    Input_n = L"N > 1";

    while (window.isOpen()) {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed)
                window.close();
        
            if (event.key.code == sf::Keyboard::Enter && event.type == sf::Event::KeyPressed) {
                Polynomial* Pol = new Polynomial();
                wstring New_pol = Input;
                New_pol.erase(0, 1);
                New_pol.erase(0, 1);
                bool add = true;
                try {
                    Pol->Create(New_pol);
                }
                catch (std::exception& e) {
                    sf::RenderWindow Error_window(sf::VideoMode(406, 277), L"Microsoft Visual C++ Runtime Library", sf::Style::Close);
                    string s = e.what();
                    Frontend::Render_exception(Error_window, s);
                    
                    add = false;
                }
                if (add) {
                    L.push(Pol);
                }
                else {
                    delete(Pol);
                    Pol = nullptr;
                }
                Input = L"> ";
            } else if (event.key.code == sf::Keyboard::Backspace && event.type == sf::Event::KeyPressed) {
                if (Input.size() > 2) {
                    if (Input[Input.size() - 1] == '\n') {
                        Input.pop_back();
                    }
                    Input.pop_back();
                }
            }
            else if (event.type == sf::Event::TextEntered && event.text.unicode != sf::Keyboard::Backspace) {
                if (event.text.unicode != '\b' && event.text.unicode != '\r')
                    Input += event.text.unicode;
                if (Input.size() % ((LENGTH - 200) / 10) == 0) {
                    Input.push_back('\n');
                }
            } else if(event.type == sf::Event::MouseButtonPressed) {
                try {
                    Call_butt_func(event.mouseButton.x, event.mouseButton.y);
                }
                catch(std::exception& e) {
                    sf::RenderWindow Error_window(sf::VideoMode(406, 277), L"Microsoft Visual C++ Runtime Library", sf::Style::Close);
                    string s = e.what();
                    Frontend::Render_exception(Error_window, s);
                }
            }
            else if (event.type == sf::Event::MouseWheelScrolled) {
                Scroll_y -= event.mouseWheelScroll.delta * 25;
                if (Scroll_y < 0)
                    Scroll_y = 0;
            }
        
        }
        while (Extra_window.pollEvent(event)) {
            if (event.type == sf::Event::Closed) {
                Extra_window.close();
                window.close();
            }
            if (event.key.code == sf::Keyboard::Right && event.type == sf::Event::KeyPressed) {
                Num_of_input++;
                Num_of_input %= 4;
            }
            else if (event.key.code == sf::Keyboard::Left && event.type == sf::Event::KeyPressed) {
                Num_of_input--;
                Num_of_input %= 4;
                if (Num_of_input < 0) {
                    Num_of_input = 3;
                }
            }
            else if (event.key.code == sf::Keyboard::Backspace && event.type == sf::Event::KeyPressed) {
                switch (Num_of_input)
                {
                    case 0:
                        if (Input_a.size() > 4) {
                            if (Input_a[Input_a.size() - 1] == '\n') {
                                Input_a.pop_back();
                            }
                            Input_a.pop_back();
                        }
                        break;
                    case 1:
                        if (Input_b.size() > 4) {
                            if (Input_b[Input_b.size() - 1] == '\n') {
                                Input_b.pop_back();
                            }
                            Input_b.pop_back();
                        }
                        break;
                    case 2:
                        if (Input_x.size() > 4) {
                            if (Input_x[Input_x.size() - 1] == '\n') {
                                Input_x.pop_back();
                            }
                            Input_x.pop_back();
                        }
                        break;
                    case 3:
                        if (Input_n.size() > 4) {
                            if (Input_n[Input_n.size() - 1] == '\n') {
                                Input_n.pop_back();
                            }
                            Input_n.pop_back();
                        }
                        break;
                }
                
            }
            else if (event.type == sf::Event::TextEntered && event.text.unicode != sf::Keyboard::Backspace) {
                switch (Num_of_input)
                {
                    case 0:
                        if (event.text.unicode != '\b' && event.text.unicode != '\r')
                            Input_a += event.text.unicode;
                        if (Input_a.size() % ((LENGTH - 200) / 10) == 0) {
                            Input_a.push_back('\n');
                        }
                        break;
                    case 1:
                        if (event.text.unicode != '\b' && event.text.unicode != '\r')
                            Input_b += event.text.unicode;
                        if (Input_b.size() % ((LENGTH - 200) / 10) == 0) {
                            Input_b.push_back('\n');
                        }
                        break;
                    case 2:
                        if (event.text.unicode != '\b' && event.text.unicode != '\r')
                            Input_x += event.text.unicode;
                        if (Input_x.size() % ((LENGTH - 200) / 10) == 0) {
                            Input_x.push_back('\n');
                        }
                        break;
                    case 3:
                        if (event.text.unicode != '\b' && event.text.unicode != '\r')
                            Input_n += event.text.unicode;
                        if (Input_n.size() % ((LENGTH - 200) / 10) == 0) {
                            Input_n.push_back('\n');
                        }
                        break;
                }
                
            }

        }
        
        Render_extra(Extra_window, Num_of_input);
        Extra_window.display();
        window.clear(color1);
        Render_text(window);
        Render(window);
        
        Render_buttons(window);
        window.display();
    }

}

int Frontend::Inp_int(wstring s) {
    int ret = 0;
    for (int i = 4; i < s.size(); i++) {
        if (s[i] > L'9' || s[i] < L'0') {
            ret = -1;
            break;
        } 
        ret *= 10;
        ret += s[i] - L'0';
    }
    return ret;
}

char Frontend::Inp_wstr(wstring s) {
    char X;
    X = towlower(s[4]);
    return X;

}

void Frontend::Render(sf::RenderWindow& window) {
    
    sf::RectangleShape Lines;
    sf::RectangleShape Extra_lines;
    Lines.setFillColor(color2);
    Lines.setSize(sf::Vector2f(1200, 50));
    Lines.setPosition(sf::Vector2f({ 0, 0 }));
    Extra_lines.setSize(sf::Vector2f(800, 5));
    Extra_lines.setPosition(sf::Vector2f(50, 45));
    Extra_lines.setFillColor(color2_1);
    window.draw(Lines);
    window.draw(Extra_lines);
   //
    Lines.setSize(sf::Vector2f(1200, 50));
    Lines.setPosition(sf::Vector2f(0, 650));
    Extra_lines.setPosition(sf::Vector2f(50, 650));
    window.draw(Lines);
    window.draw(Extra_lines);
   // 
    Lines.setSize(sf::Vector2f(1200, 20));
    Lines.setPosition(sf::Vector2f(0, 780));
    Extra_lines.setPosition(sf::Vector2f(50, 780));
    window.draw(Lines);
    window.draw(Extra_lines);
   // 
    Extra_lines.setPosition(sf::Vector2f(50, 695));
    window.draw(Extra_lines);

    
    Lines.setSize(sf::Vector2f(50, 800));
    Lines.setPosition(sf::Vector2f({ 0, 0 }));
    Extra_lines.setSize(sf::Vector2f(5, 610));
    Extra_lines.setPosition(sf::Vector2f(45, 45));
    window.draw(Lines);
    window.draw(Extra_lines);
    Extra_lines.setSize(sf::Vector2f(5, 90));
    Extra_lines.setPosition(sf::Vector2f(45, 695));
    window.draw(Extra_lines);
   // 
    Lines.setSize(sf::Vector2f(20, 650));
    Lines.setPosition(sf::Vector2f(800, 0));
    window.draw(Lines);
   // 
    Lines.setSize(sf::Vector2f(25, 850));
    Lines.setPosition(sf::Vector2f(1175, 0));
    window.draw(Lines);



    sf::RectangleShape Lines_red;
    Lines_red.setFillColor(color3);
    Lines_red.setSize(sf::Vector2f(400, 50));
    Lines_red.setPosition(sf::Vector2f({ 800, 0 }));
    window.draw(Lines_red);
    Lines_red.setPosition(sf::Vector2f(800, 650));
    window.draw(Lines_red);
    Lines_red.setSize(sf::Vector2f(400, 20));
    Lines_red.setPosition(sf::Vector2f( 800, 780 ));
    window.draw(Lines_red);

    Lines_red.setSize(sf::Vector2f(20, 650));
    Lines_red.setPosition(sf::Vector2f( 800, 0 ));
    window.draw(Lines_red);
    Lines_red.setSize(sf::Vector2f(25, 800));
    Lines_red.setPosition(sf::Vector2f( 1175, 0));
    window.draw(Lines_red);


    // 600 на 375
    sf::Texture Shaman_texture;
    Shaman_texture.loadFromFile("Shamanchiki.png");
    sf::Sprite Shaman;
    Shaman.setTexture(Shaman_texture);
    Shaman.setPosition(sf::Vector2f(820, 50));
    window.draw(Shaman);
}

void Frontend::Render_text(sf::RenderWindow& window) {
    sf::Font fnt;
    Init(fnt);
    sf::Text INPUT;
    
    sf::Text Output;
    Output.setCharacterSize(20);
    Output.setFont(fnt);
    Output.setFillColor(color3);
    vector<wstring> S;
    S = L.List_out();
    long double x = 50, y = 50;
    for (int i = 0; i < S.size(); i++) {
        wstring out = to_wstring(i);
        out += L" |";
        out += S[i];
        Output.setString(out);
        Output.setPosition(sf::Vector2f(x, y + 25 * i - Scroll_y));
        window.draw(Output);
    }


    sf::RectangleShape rect;
    rect.setSize(sf::Vector2f(1125, 80));
    rect.setPosition(sf::Vector2f(50, 700));
    rect.setFillColor(color1);
    window.draw(rect);
    INPUT.setCharacterSize(20);
    INPUT.setFont(fnt);
    INPUT.setString(Input);
    INPUT.setPosition(sf::Vector2f(50, 700));
    INPUT.setFillColor(color3);
    window.draw(INPUT);
    
}

void Frontend::Render_extra(sf::RenderWindow& window, int Num_of_input) {
    sf::RectangleShape rect;
    rect.setSize(sf::Vector2f(600, 134));
    rect.setPosition(sf::Vector2f(0, 0));
    rect.setFillColor(color1);
    window.draw(rect);
    rect.setPosition(sf::Vector2f(0, 134));
    rect.setFillColor(color2_2);
    window.draw(rect);
    rect.setPosition(sf::Vector2f(0, 268));
    rect.setFillColor(color3_2);
    window.draw(rect);

    rect.setFillColor(color2_3);
    rect.setSize(sf::Vector2f(500, 60));

    sf::Font fnt;
    Init(fnt);
    sf::Text txt;
    txt.setCharacterSize(30);
    txt.setFont(fnt);
    txt.setFillColor(color3);

    rect.setPosition(sf::Vector2f(50, 50));
    window.draw(rect);
    txt.setPosition(sf::Vector2f(51, 51));
    txt.setString(Input_a);
    window.draw(txt);

    rect.setPosition(sf::Vector2f(50, 130));
    window.draw(rect);
    txt.setPosition(sf::Vector2f(51, 131));
    txt.setString(Input_b);
    window.draw(txt);

    rect.setPosition(sf::Vector2f(50, 210));
    window.draw(rect);
    txt.setPosition(sf::Vector2f(51, 211));
    txt.setString(Input_x);
    window.draw(txt);

    rect.setPosition(sf::Vector2f(50, 290));
    window.draw(rect);
    txt.setPosition(sf::Vector2f(51, 291));
    txt.setString(Input_n);
    window.draw(txt);

    rect.setSize(sf::Vector2f(500, 4));
    rect.setFillColor(color3_3);
    if (Num_of_input == 0) {
        rect.setPosition(sf::Vector2f(50, 110));
    } else if (Num_of_input == 1) {
        rect.setPosition(sf::Vector2f(50, 190));
    } else if (Num_of_input == 2) {
        rect.setPosition(sf::Vector2f(50, 270));
    } else if (Num_of_input == 3) {
        rect.setPosition(sf::Vector2f(50, 350));
    }
    window.draw(rect);
}

void Frontend::Render_buttons(sf::RenderWindow& window) {
    sf::Font fnt;
    Init(fnt);
    sf::Text txt;
    txt.setFont(fnt);
    txt.setCharacterSize(17);
    txt.setFillColor(color3_3);
    sf::RectangleShape Rect;
    Rect.setFillColor(color3_2);
    for (int i = 0; i < Buttons.size(); i++) {
        Rect.setPosition(sf::Vector2f(Buttons[i].x, Buttons[i].y));
        Rect.setSize(sf::Vector2f(Buttons[i].Width, Buttons[i].Height));
        window.draw(Rect);

        txt.setString(Buttons[i].note);
        txt.setPosition(sf::Vector2f(Buttons[i].x + 1, Buttons[i].y + 1));
        window.draw(txt);
    }
}

void Frontend::Render_exception(sf::RenderWindow& window, string Error_text) {

    sf::Texture txtr;
    txtr.loadFromFile("Error.jpg");
    sf::RectangleShape rect;
    rect.setSize(sf::Vector2f(406, 277));
    rect.setPosition(sf::Vector2f(0, 0));
    rect.setTexture(&txtr);

    sf::RectangleShape Blue;
    Blue.setSize(sf::Vector2f(406, 92));
    Blue.setPosition(sf::Vector2f(0, 92));
    Blue.setFillColor(color2_2);

    sf::RectangleShape Red;
    Red.setSize(sf::Vector2f(406, 94));
    Red.setPosition(sf::Vector2f(0, 184));
    Red.setFillColor(color3_2);


    sf::Music Error;
    Error.openFromFile("Error_sound.mp3");
    Error.play();

    bool Draw_error = WINDOW_ERROR;

    sf::Font fnt;
    Init(fnt);
    sf::Text txt;
    txt.setFont(fnt);
    txt.setCharacterSize(18);
    txt.setFillColor(color3_3);
    txt.setString(Error_text);
    txt.setPosition(8, 10);


    sf::Text try_again;
    try_again.setFont(fnt);
    try_again.setCharacterSize(20);
    try_again.setFillColor(color3_3);
    try_again.setString("Try again!");
    try_again.setPosition(150, 120);
    while (window.isOpen()) {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed) {
                window.close();
            }
            if (event.type == sf::Event::MouseButtonReleased || event.type == sf::Event::KeyPressed) {
                Draw_error = false;
                window.setTitle("Gotcha :p");
            }
            
        }
        window.clear(color1);
        window.draw(Blue);
        window.draw(Red);
        window.draw(txt);
        window.draw(try_again);

        if (Draw_error) {
            window.draw(rect);
        }
        window.display();
    }
    WINDOW_ERROR = false;
}

void Frontend::Render_func_window(sf::RenderWindow& window, wstring s) {
    if (!window.isOpen()) {
        window.create(sf::VideoMode(700, 400), L"Result", sf::Style::Close);
    }
    window.clear(color3_2);
    sf::Font fnt;
    Init(fnt);
    sf::Text Note;
    Note.setFont(fnt);
    Note.setFillColor(color3_3);
    Note.setCharacterSize(28);
    Note.setPosition(sf::Vector2f(20, 20));
    Note.setString(s);
    window.draw(Note);
    window.display();
}

Polynomial* Frontend::Find_poly(wstring Input) {
    int A = Frontend::Inp_int(Input);
    List2::Node* i = L.first;
    if (i->next == nullptr) {
        throw exception("Empty polynomial list");
        return nullptr;
    }
    i = i->next;
    Polynomial* A_pol = nullptr;
    int j = 0;
    while (i != nullptr && i->val != nullptr) {
        if (j == A) {
            A_pol = i->val;
            break;
        }
        j++;
        i = i->next;
    }
    return A_pol;
}

void Frontend::Call_butt_func(int x, int y) {
    sf::RenderWindow Window;
    for (int i = 0; i < Buttons.size(); i++) {
        if (x >= Buttons[i].x && x <= Buttons[i].x + Buttons[i].Width && y >= Buttons[i].y && y <= Buttons[i].y + Buttons[i].Height) {
            if (i == 0) {
                cout << "Button " << i << " pressed\n";
                Polynomial* A = Find_poly(Input_a);
                if (A == nullptr) {
                    throw exception("Invalid Polynomial number A");
                    return;
                }
                wstring Input_new = L"> ";
                wstring Note = L"Please enter followig variables\nin the same order\n";
                wstring Note_2 = L"Please enter followig variables\nin the same order\n  ";
                wstring Note_3 = L"";
                Monomial* i = A->val;
                if (i == nullptr) {
                    throw exception("Empty Polynomial called :(");
                    return;
                }
                vector<char> Connection;
                vector<bool> asked(26, false);
                while (i != nullptr) {
                    for (int h = 0; h < 26; h++) {
                        if (i->Powers[h] != 0 && !asked[h]) {
                            Note_2 += char(h + 'a');
                            Note_2 += L" ";
                            Connection.push_back(h + 'a');
                            asked[h] = true;
                        }
                    }
                    i = i->next;
                }
                double ANS;
                bool output = false;
                bool last_render = false;
                bool Not_open_yet = true;
                //Render_func_window(Window, Note);
                while (Window.isOpen() || Not_open_yet) {
                    sf::Event event;
                    while (Window.pollEvent(event)) {
                        if (event.type == sf::Event::Closed || (output && event.type == sf::Event::KeyPressed)) {
                            Window.close();
                            return;
                        }
                        if (event.key.code == sf::Keyboard::Enter && event.type == sf::Event::KeyPressed) {
                            Window.close();
                            vector<int> B(26, 1);
                            wstring Temp = L"";
                            int h = 0;
                            for (int j = 2; j < Input_new.size(); j++) {
                                if (Input_new[j] != ' ') {
                                    if (Input_new[j] == '-' && (j > 0 || Input_new[j - 1] == ' ')) {
                                        Temp.push_back(Input_new[j]);
;                                    } else if (Input_new[j] >= '0' && Input_new[j] <= '9') {
                                        Temp.push_back(Input_new[j]);
                                    }
                                    else {
                                        throw exception("Invalid value of variables input");
                                        return;
                                    }
                                }
                                else {
                                    if (h < Connection.size()) {
                                        B[Connection[h] - 'a'] = stoi(Temp);
                                        Temp = L"";
                                        h++;
                                    }
                                    else {
                                        throw exception("Invalid value of variables input\n too many arguments");
                                        return;
                                    }
                                }
                            }
                            if(Temp.size() > 0)
                                B[Connection[h] - 'a'] = stoi(Temp);
                            ANS = A->Point_val(B);
                            output = true;
                            Note_3 = L"Answer:\n";
                            Note_3 += to_wstring(ANS);
                        }
                        else if (event.key.code == sf::Keyboard::Backspace && event.type == sf::Event::KeyPressed) {
                            if (Input_new.size() > 2) {
                                if (Input_new[Input.size() - 1] == '\n') {
                                    Input_new.pop_back();
                                }
                                Input_new.pop_back();
                            }
                        }
                        else if (event.type == sf::Event::TextEntered && event.text.unicode != sf::Keyboard::Backspace) {
                            if (event.text.unicode != '\b' && event.text.unicode != '\r')
                                Input_new += event.text.unicode;
                            if (Input_new.size() % ((LENGTH - 200) / 10) == 0) {
                                Input_new.push_back('\n');
                            }
                        }
                        
                    }
                    if (!output) {
                        Note = Note_2;
                        Note += '\n';
                        Note += Input_new;
                    }
                    else {
                        Note = Note_3;
                    }

                    Not_open_yet = false;
                    Render_func_window(Window, Note);
                    
                }
            }
            else if (i == 1) { // Сравнение многочелнов
                cout << "Button " << i << " pressed\n";
                int A = Inp_int(Input_a);
                int B = Inp_int(Input_b);

                List2::Node* i = L.first;
                if (i->next == nullptr) {
                    throw exception("Empty polynomial list");
                    return;
                }
                i = i->next;
                Polynomial* A_pol = nullptr;
                Polynomial* B_pol = nullptr;
                int j = 0;
                while (i != nullptr && i->val != nullptr && !(j > A && j > B)) {
                    if (j == A) {
                        A_pol = i->val;
                    }
                    if (j == B) {
                        B_pol = i->val;
                    }
                    j++;
                    i = i->next;
                }
                bool ans = A_pol->Compare(B_pol);
                Window.create(sf::VideoMode(450, 170), L"Result", sf::Style::Close);
                Render_func_window(Window, ans ? L"Polynomials are equal" : L"Polynomials are not equal");
                while (Window.isOpen()) {
                    sf::Event event;
                    while (Window.pollEvent(event)) {
                        if (event.type == sf::Event::Closed || event.type == sf::Event::KeyPressed) {
                            Window.close();
                        }
                        
                    }
                }
            } 
            else if (i == 2) {
                cout << "Button " << i << " pressed\n";
                Polynomial* A = Find_poly(Input_a);
                Polynomial* B = Find_poly(Input_b);
                if (A == nullptr || B == nullptr) {
                    throw exception("Invalid line input");
                }
                Polynomial* C = A->Sum(B);
                wstring Sum_result = C->Poly_out();
                Sum_result += L"\n\nPress Enter\nto add Polynomial to the list";
                Render_func_window(Window, Sum_result);
                while (Window.isOpen()) {
                    sf::Event event;
                    while (Window.pollEvent(event)) {
                        if (event.type == sf::Event::Closed || event.type == sf::Event::KeyPressed) {
                            Window.close();
                        }
                        if (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::Enter) {
                            L.push(C);
                        }

                    }
                }
            } 
            else if (i == 3) {
                cout << "Button " << i << " pressed\n";
                Polynomial* A = Find_poly(Input_a);
                Polynomial* B = Find_poly(Input_b);
                if (A == nullptr || B == nullptr) {
                    throw exception("Invalid line input");
                }
                Polynomial* C = A->Multiply(B);

                wstring Sum_result = C->Poly_out();
                Sum_result += L"\n\nPress Enter\nto add Polynomial to the list";
                Render_func_window(Window, Sum_result);
                while (Window.isOpen()) {
                    sf::Event event;
                    while (Window.pollEvent(event)) {
                        if (event.type == sf::Event::Closed || event.type == sf::Event::KeyPressed) {
                            Window.close();
                        }
                        if (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::Enter) {
                            L.push(C);
                        }

                    }
                }
            } 
            else if (i == 4) {
                cout << "Button " << i << " pressed\n";
                Polynomial* A = Find_poly(Input_a);
                Polynomial* B = Find_poly(Input_b);
                char X = Inp_wstr(Input_x);
                int N = Inp_int(Input_n);
                if (X < 'a' || X > 'z' || Input_x.size() > 5) {
                    throw exception("Wrong X input");
                    break;
                }
                if (A == nullptr || B == nullptr) {
                    throw exception("Invalid line input");
                }
                Polynomial* C = A->Derivative(X, N);

                wstring Sum_result = C->Poly_out();
                Sum_result += L"\n\nPress Enter\nto add Polynomial to the list";
                Render_func_window(Window, Sum_result);
                while (Window.isOpen()) {
                    sf::Event event;
                    while (Window.pollEvent(event)) {
                        if (event.type == sf::Event::Closed || event.type == sf::Event::KeyPressed) {
                            Window.close();
                        }
                        if (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::Enter) {
                            L.push(C);
                        }

                    }
                }
            } 
            else if (i == 5) {
                cout << "Button " << i << " pressed\n";
                Polynomial* A = Find_poly(Input_a);
                Polynomial* B = Find_poly(Input_b);
                if (A == nullptr || B == nullptr) {
                    throw exception("Invalid line input");
                }
                std::pair<Polynomial*, Polynomial*> C = A->Divide(B);

                wstring Sum_result = L"Quotient: ";
                Sum_result +=  C.first->Poly_out();
                
                Sum_result += L'\n';
                Sum_result += L"Remainder: ";
                Sum_result += C.second->Poly_out();
                Sum_result += L"\n\nPress Up_arrow\nto add Quotient to the list\nPress Down_arrow\nto add Remainder to the list\nPress Enter\nto add both to the list";
                Render_func_window(Window, Sum_result);
                while (Window.isOpen()) {
                    sf::Event event;
                    while (Window.pollEvent(event)) {
                        if (event.type == sf::Event::Closed || event.type == sf::Event::KeyPressed) {
                            Window.close();
                        }
                        if (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::Up) {
                            L.push(C.first);
                        }
                        if (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::Down) {
                            L.push(C.first);
                        }
                        if (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::Enter) {
                            L.push(C.first);
                            L.push(C.second);
                        }

                    }
                }
            } 
            else if (i == 6) {
                cout << "Button " << i << " pressed\n";
                Polynomial* A = Find_poly(Input_a);
                if (A == nullptr) {
                    throw exception("Invalid line input");
                }
                vector<int> ANS = A->Roots();
                wstring Note = L"The integer roots are:\n";
                for (int i = 0; i < ANS.size(); i++) {
                    Note += to_wstring(ANS[i]);
                    Note += L" ";
                }
                if (ANS.size() == 0) {
                    Note = L"No integer roots are found";
                }
                Render_func_window(Window, Note);
                while (Window.isOpen()) {
                    sf::Event event;
                    while (Window.pollEvent(event)) {
                        if (event.type == sf::Event::Closed || event.type == sf::Event::KeyPressed) {
                            Window.close();
                        }

                    }
                }
            } 
            else if (i == 7) {
                cout << "Button " << i << " pressed\n";
            } 
            else if (i == 8) { // Удаление многочлена
                cout << "Button " << i << " pressed\n";
                int A = Frontend::Inp_int(Input_a);
                if (A == -1) {
                    throw("Invalid polynomial number :(");
                    return;
                }
                List2::Node* i = L.first->next;
                int j = 0;
                bool mistake = true;
                while (i != nullptr && i->val != nullptr && j <= A) {
                    if (j == A) {
                        if (i->prev != nullptr) {
                            i->prev->next = i->next;
                        }
                        if (i->next != nullptr) {
                            i->next->prev = i->prev;
                        }
                        delete(i->val);
                        delete(i);
                        mistake = false;
                        break;
                    }
                    i = i->next;
                    j++;
                }
                if (mistake) {
                    throw exception("Invalid polynomial number");
                }
            } 
            else if (i == 9) {
                cout << "Button " << i << " pressed\n";
            }
            else if (i == 10) {
                cout << "Button " << i << " pressed\n";
                Save();
            } 
            else if (i == 11) {
                cout << "Button " << i << " pressed\n";
                Load();
            }
        }
    }
}


void Frontend::Save() {
    vector<wstring> Data = L.List_out();
    std::wofstream Out(L"Save_Poly.txt", std::ios_base::out);
    if (!Out.is_open()) {
        exit(0);
    }
    for (int i = 0; i < Data.size(); i++) {
        Out << Data[i];
        Out << '\n';
    }
    Out.close();
}

void Frontend::Load() {
    std::wifstream In(L"Save_Poly.txt", std::ios_base::in);
    if (!In.is_open()) {
        exit(0);
    }
    std::wstring Load_string;
    while (!In.eof()) {
        std::getline(In, Load_string);
        Polynomial* P = new Polynomial();
        if (Load_string.size() > 0) {
            P->Create2(Load_string);
            L.push(P);
        }
    }
    In.close();
}

void Frontend::Init(sf::Font& font) {
    if (!font.loadFromFile("Share Tech Mono Cyrillic/ShareTechMono.otf")) {
        exit(0);
    }
}

void::Frontend::Init_buttons() {
    float Start_x = 825;
    float Start_y = 60;
    float Addx = 10;
    float Addy = 10;
    for (int i = 0; i < 4;i++) {
        for (int j = 0; j < 3; j++) {
            Buttons[i * 3 + j].x = Start_x + (Addx + Buttons[i * 3 + j].Width) * j;
            Buttons[i * 3 + j].y = Start_y + (Addy + Buttons[i * 3 + j].Height) * i;
        }
    }
}

void Frontend::Test(List2& L) {
    Polynomial* P = new Polynomial();
    Monomial* M = new Monomial();
    vector<int> Pow(26, 0);
    Pow[1] = 2;
    Pow[13] = 25;
    M->Powers = Pow;
    M->coef = 25.12335;
    P->push(M);
    Monomial* M2 = new Monomial();
    M2->coef = 13;
    M2->Powers = Pow;
    P->push(M2);
    L.push(P);

    Pow[1] + 12;
    Polynomial* P2 = new Polynomial();
    Monomial* M3 = new Monomial();
    M3->coef = 2.2;
    M3->Powers = Pow;
    P2->push(M3);
    L.push(P2);
}


// 2167 lines of code