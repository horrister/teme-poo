/*Se dau clasele Carte și Biblioteca.
- Clasa Carte are un atribut privat nrPagini (int), un constructor implicit, un constructor cu parametru și un getter.
- Clasa Biblioteca conține un vector alocat dinamic de obiecte Carte (relație 1:m), numărul de cărți și numele bibliotecii.
- Implementați pentru Biblioteca:
  a. un constructor cu parametri care primește numărul de cărți, numele și un vector cu numerele de pagini;
  b. operator[], care întoarce cartea de la un index dat și aruncă o excepție dacă indexul nu e valid;
  c. constructorul de copiere și destructorul.
- În main, creați o bibliotecă, faceți o copie a ei și afișați câte pagini are o carte din fiecare. Tratați excepția pentru un index greșit.
*/

#include<iostream>
#include<string>

using namespace std;

class Carte {
private:
    int nrPagini = 0;

public:
    Carte() {}

    Carte(int nrPagini) {
        this->nrPagini = nrPagini;
    }

    int getNrPagini() {
        return this->nrPagini;
    }
};

class Biblioteca {
private:
    //1:m
    Carte* carti;
    int nrCarti;
    string nume;

public:
    Biblioteca(int nrC, string nume, int* pagini) {
        this->nrCarti = nrC;
        this->nume = nume;
        this->carti = new Carte[nrC];
        for (int i = 0; i < nrC; i++) {
            this->carti[i] = Carte(pagini[i]);
        }
    }

    Carte& operator[](int index) {
        if (index >= 0 && index < this->nrCarti) {
            return this->carti[index];
        }
        else {
            throw "Index invalid!";
        }
    }

    string getNume() {
        return this->nume;
    }

    Biblioteca(const Biblioteca& b) {
        this->nrCarti = b.nrCarti;
        this->nume = b.nume;
        if (b.carti != nullptr) {
            this->carti = new Carte[b.nrCarti];
            for (int i = 0; i < b.nrCarti; i++) {
                this->carti[i] = b.carti[i];
            }
        }
        else {
            this->carti = nullptr;
        }
    }

    ~Biblioteca() {
        if (this->carti != nullptr) {
            delete[] this->carti;
        }
    }
};

int main() {
    int* pagini = new int[3] {120, 340, 250};
    Biblioteca b1(3, "Biblioteca Centrala", pagini);
    delete[] pagini;

    cout << endl << "Prima carte din " << b1.getNume()
        << " are " << b1[0].getNrPagini() << " pagini.";

    Biblioteca b2 = b1; // apel constructor de copiere

    cout << endl << "A treia carte din copie are "
        << b2[2].getNrPagini() << " pagini.";

    try {
        cout << endl << b2[5].getNrPagini();
    }
    catch (const char* mesaj) {
        cout << endl << "Eroare: " << mesaj;
    }

    return 0;
}
