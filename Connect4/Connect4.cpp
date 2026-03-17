#include <iostream>
#include <vector>
#include <thread>

using namespace std;

class Plansza {
public:
    int w;
    int h;
    vector <vector<char>> pola;
    Plansza() { //konstruktor domyslny - plansza standardowego rozmiaru
        h = 6;
        w = 7;
        pola.assign(h, vector<char>(w, 'O'));
    }
    Plansza(int a, int b) { // konstruktor z wybranym rozmiarem planszy
        h = a;
        w = b;
        pola.assign(h, vector<char>(w, 'O'));
    }

    void printBoard() { // Wyswietl obecny stan planszy
        int n = pola.size();
        for (int i = 0; i < h; i++) {
            for (int j = 0; j < w; j++) {
                std::cout << pola[i][j] << " ";
            }
            std::cout << endl;
        }
    }
    bool czyRuchMozliwy(int n) {
        if (pola[0][n] == 'O' ) return true; // sprawdz czy kolumna nie jest pelna
        else return false;
    }
};

class Bot {
private:
    string imie;
    char sig;
public:
    void setImie(string n) {
        imie = n;
    }
    string getImie() {
        return imie;
    }
    void setSig(char n) {
        sig = n;
    }
    char getSig() {
        return sig;
    }
    Bot(string c, char s) {
        imie = c;
        sig = s;
    }
    
    void ruch(int n, Plansza& p) { // Wykonaj ruch w podanej kolumnie
        int i = p.h-1;
        while (p.pola[i][n] != 'O' && i>0) i--;
        p.pola[i][n] = sig;
    }

    bool sprawdzWygrana(Plansza& p) { 
        bool wynik = false; 
        for (int i = 0; i < p.h; i++) {
            for (int j = 0; j < p.w; j++) {
                if (p.pola[i][j] == 'O') continue;
                else {
                    if (i < p.h - 3) { // Szukaj wygrywajacej kombinacji w pionie
                        if (p.pola[i][j] == sig && p.pola[i+1][j] == sig && p.pola[i+2][j] == sig && p.pola[i+3][j] == sig) {
                            wynik = true;
                        }
                    }

                    if (j < p.w - 3) { // Szukaj wygrywajacej kombinacji w poziomie
                        if (p.pola[i][j] == sig && p.pola[i][j + 1] == sig && p.pola[i][j + 2] == sig && p.pola[i][j + 3] == sig) {
                            wynik = true;
                        }
                    }

                    if (i < p.h - 3 && j < p.w - 3) { //Szukaj wygrywajacej kombinacji w skosie
                        if (p.pola[i][j] == sig && p.pola[i + 1][j + 1] == sig && p.pola[i + 2][j + 2] == sig && p.pola[i + 3][j + 3] == sig) {
                            wynik = true;
                        }
                    }

                    if (i < p.h - 3 && j > p.w - 3) {
                            if (p.pola[i][j] == sig && p.pola[i + 1][j - 1] == sig && p.pola[i + 2][j - 2] == sig && p.pola[i + 3][j - 3] == sig) {
                                wynik = true;
                            }
                    }
                    

                }
            }
            
        }
        return wynik;
    }

    bool czyWygra(Plansza p, int i) { // Sprawdz czy potencjalny ruch wygralby gre
        ruch(i, p);
        if (sprawdzWygrana(p)) return true;
        else return false;
    }

    void przypadkowyRuch(Plansza& p) { // Wykonaj ruch w przypadkowej kolumnie, jesli kolumna jest pelna losuj jeszcze raz
        bool wykonany = false;
        while (!wykonany) {
        int kol = rand() % (p.w);
        if (p.czyRuchMozliwy(kol)) {
            ruch(kol, p);
            wykonany = true;
        }
        }
    }

    void podstStrat(Bot opp, Plansza& p, bool& wykonany) {
        int i = 0;
        while (!wykonany && i<p.w) {
            if (czyWygra(p, i) == true) {
                if (p.czyRuchMozliwy(i)) {
                    ruch(i, p);
                    wykonany = true;
                }
            }
            i++;
        }
        i = 0;
        while (!wykonany && i<p.w) {
            if (opp.czyWygra(p, i) == true) {
                if (p.czyRuchMozliwy(i)) {
                    ruch(i, p);
                    wykonany = true;
                }
            }
            i++;
        }
    }

    void strat1(Bot opp, Plansza& p) {
        bool wykonany = false;
        podstStrat(opp, p, wykonany);
        while (!wykonany) {
            przypadkowyRuch(p);
            wykonany = true;

        }
    }

    void strat2rec(Plansza p, Bot opp, vector<bool>& dozwolone, bool& wykonany) {
        Plansza* kroki = new Plansza[p.w]; // Tablica potencjalnych przyszłych stanów tablicy
        for (int i = 0; i < p.w; i++) {
            kroki[i] = p;
            ruch(i, kroki[i]);  // Wypelnij tablice mozliwymi stanami planszy po tym ruchu
        }

        int i = 0;
        while (!wykonany && i < p.w && dozwolone[i]) {
            int j = 0;
            while (!wykonany && j < p.w && dozwolone[i]) {   //Program sprawdza wszystkie możliwe ruchy nastepujace wykonanemu ruchowi w nastepnej rundzie
                if (opp.czyWygra(kroki[i], j)) dozwolone[j] = false;    //Program odrzuca pola gdzie wykonanie ruchu pozwoli przeciwnikowi wygrac w 1 ruchu
                if (czyWygra(kroki[i], j) && dozwolone[j] == true) {    //Program szuka pola które pozwoli mu wygrać w nastepnym ruchu, i wybiera je
                    ruch(j, p);
                    wykonany = true;
                }
                j++;
            }
            i++;

        }
    }

    void strat2(Bot opp, Plansza& p) {
        bool wykonany = false;
        podstStrat(opp, p, wykonany);
        vector<bool> dozwolone;
        dozwolone.assign(p.w, true);

        int i = 0;
        int maxDoPrzodu = 3;
        while (!wykonany && i < maxDoPrzodu) {
            strat2rec(p, opp, dozwolone, wykonany);
            i++;
        }
        while (!wykonany) {
            przypadkowyRuch(p);
            wykonany = true;

        }
    }

    void strat3(Bot opp, Plansza& p) {
        vector<int> oceny;
        oceny.assign(p.w, 0);
        for (int i = 0; i < p.w; i++) oceny[i] -= abs(i - p.w / 2); // wypelnij wektor - domyslne oceny sa na podstawie odleglosci od srodka
        for (int o = 0; o < p.w - 1; o++) {
            if (czyWygra(p, o) == true) {
                oceny[o] += 100; // wygrywajacy ruch 
                break;
            }
            if (opp.czyWygra(p, o) == true) oceny[o] += 50; // blokujacy ruch

            for (int i = 0; i < p.h; i++) {
                for (int j = 0; j < p.w; j++) {
                    if (p.pola[i][j] == 'O') continue;
                    else {
                        if (i < p.h - 3) { // kolumny
                            if (p.pola[i][j] == sig && p.pola[i + 1][j] == sig && p.pola[i + 2][j] == sig) {
                                oceny[o] += 10;
                            }
                            else if (p.pola[i][j] == sig && p.pola[i + 1][j] == sig) {
                                oceny[o] += 5;
                            }
                        }

                        if (j < p.w - 3) { //wiersze
                            if (p.pola[i][j] == sig && p.pola[i][j + 1] == sig && p.pola[i][j + 2] == sig && p.pola[i][j + 3] == sig) {
                                oceny[o] += 10;
                            }
                            else if (p.pola[i][j] == sig && p.pola[i][j + 1] == sig && p.pola[i][j + 2] == sig) {
                                oceny[o] += 5;
                            }
                        }

                        if (i < p.h - 3 && j < p.w - 3) { //dla skosu
                            if (p.pola[i][j] == sig && p.pola[i + 1][j + 1] == sig && p.pola[i + 2][j + 2] == sig && p.pola[i + 3][j + 3] == sig) {
                                oceny[o] += 10;
                            }
                            else if (p.pola[i][j] == sig && p.pola[i + 1][j + 1] == sig && p.pola[i + 2][j + 2] == sig) {
                                oceny[o] += 5;
                            }
                        }

                        if (i < p.h - 3 && j > p.w - 3) {
                            if (p.pola[i][j] == sig && p.pola[i + 1][j - 1] == sig && p.pola[i + 2][j - 2] == sig && p.pola[i + 3][j - 3] == sig) {
                                oceny[o] += 10;
                            }
                            if (p.pola[i][j] == sig && p.pola[i + 1][j - 1] == sig && p.pola[i + 2][j - 2] == sig) {
                                oceny[o] += 5;
                            }
                        }


                    }
                }

            }
            if (p.czyRuchMozliwy(o) == false) oceny[o] = INT_MIN;

        }
        auto it = find(oceny.begin(), oceny.end(), *max_element(oceny.begin(), oceny.end()));
        int kol = int(it - oceny.begin());
        ruch(kol, p);

    }

};

void gra(int mode, Plansza& p) {
    string imie;
    bool koniecGry = false;
        int maxruchy = 0;
    switch (mode) {
        int kol;
        int strat;
    case 1:
    {
        std::cout << "Gracz1: ";
        cin >> imie;
        Bot p1 = Bot(imie, 'X');
        std::cout << "Gracz1: ";
        cin >> imie;
        Bot p2 = Bot(imie, 'Y');
        p.printBoard();
        while (!koniecGry) {
            std::cout << "Gracz1: ";
            std::cin >> kol;
            p1.ruch(kol, p);
            maxruchy++;
            if (p1.sprawdzWygrana(p)) {
                cout << p1.getImie() << " wygrywa!\n";
                koniecGry = true;
            }
            else {
                std::cout << "Gracz2: ";
                std::cin >> kol;
                p2.ruch(kol, p);
                maxruchy++;
                if (p2.sprawdzWygrana(p)) {
                    cout << p2.getImie() << " wygrywa!\n";
                    koniecGry = true;
                }}
            if (maxruchy >= p.h * p.w - 1) {
                cout << "REMIS";
                koniecGry = true;
            }
            p.printBoard();
            std::cout << "\n=================================\n";
            this_thread::sleep_for(chrono::milliseconds(200));
        }
        break;
    }
    case 2:
    {
        cout << "Imie gracza: ";
        cin >> imie;
        Bot p1 = Bot(imie, 'X');
        Bot p2 = Bot("przeciwnik", 'Y');
        cout << "Strategia przeciwnika: ";
        cin >> strat;

        while (!koniecGry) {
            std::cout << "Gracz1: ";
            std::cin >> kol;
            p1.ruch(kol, p);
            maxruchy++;
            if (p1.sprawdzWygrana(p)) {
                cout << p1.getImie() << " wygrywa!\n\n";
                koniecGry = true;
            }
            else {
                switch (strat) {
                case 1:
                    p2.strat1(p2, p);
                    break;
                case 2:
                    p2.strat2(p2, p);
                    break;
                case 3:
                    p2.strat3(p2, p);
                    break;
                default:
                    std::cout << "ERROR";
                }
                maxruchy++;
                if (p2.sprawdzWygrana(p)) {
                    cout << p2.getImie() << " wygrywa!\n\n";
                    koniecGry = true;
                }
            }
            if (maxruchy >= p.h * p.w - 1) {
                cout << "REMIS";
                koniecGry = true;
            }
            p.printBoard();
            std::cout << "\n=================================\n";
            this_thread::sleep_for(chrono::milliseconds(200));
        }
        break;
    }

    case 3:
    {
        std::cout << "Strategia gracza 1: ";
        std::cin >> strat;
        Bot p1 = Bot("Gracz1", 'X');
        std::cout << "Strategia gracza 2: ";
        std::cin >> strat;
        Bot p2 = Bot("Gracz2", 'Y');

        while (!koniecGry) {
            switch (strat) {
            case 1:
                p1.strat1(p2, p);
                break;
            case 2:
                p1.strat2(p2, p);
                break;
            case 3:
                p1.strat3(p2, p);
                break;
            default:
                std::cout << "ERROR";
            }
            maxruchy++;
            if (p1.sprawdzWygrana(p)) {
                cout << p1.getImie() << " wygrywa!\n";
                koniecGry = true;
            }
            else {
                switch (strat) {
                case 1:
                    p2.strat1(p2, p);
                    break;
                case 2:
                    p2.strat2(p2, p);
                    break;
                case 3:
                    p2.strat3(p2, p);
                    break;
                default:
                    std::cout << "ERROR";
                }
                maxruchy++;
            }
            if (p2.sprawdzWygrana(p)) {
                cout << p2.getImie() << " wygrywa!\n";
                koniecGry = true;
            }
            if (maxruchy >= p.h * p.w - 1) {
                cout << "REMIS";
                koniecGry = true;
            }
            p.printBoard();
            std::cout << "\n=================================\n";
            this_thread::sleep_for(chrono::milliseconds(200));
        }
    }
    default:
        cout << "ERROR";
        break;
    }
}

int main()
{
    srand((unsigned int)time(NULL));
    Plansza obecna(6, 7);
    int mode = 0;
    std::cout << "PvP___PvB___BvB\n_1_____2_____3_\n";
    cin >> mode;
    gra(mode, obecna);
    Bot p1("Marek", 'X');
    Bot p2("Adam", 'Y');
}