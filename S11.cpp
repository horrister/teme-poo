/*Creați clasa Restaurant cu atributele private: nume (string), adresa (char*, alocat dinamic), nrMese (int) și esteDeschis (bool).
- Implementați constructorul implicit, constructorul cu parametri, destructorul și constructorul de copiere.
- Supraîncărcați:
  a. operator<< pentru afișarea la consolă (ostream);
  b. operator<< pentru scrierea într-un fișier text (fstream);
  c. operator>> pentru citirea dintr-un fișier text (ifstream).
- În main, scrieți un restaurant în fișierul Restaurant.txt, apoi citiți-l într-un obiect creat cu constructorul implicit și afișați obiectul înainte și după citire.
*/

#include<iostream>
#include<string>
#include<fstream>
#include<cstring>

using namespace std;

class Restaurant {
private:
    string nume = "Anonim";
    char* adresa = nullptr;
    int nrMese = 0;
    bool esteDeschis = false;

public:
    Restaurant() {}

    Restaurant(string nume, const char* adresa, int nrMese, bool esteDeschis) {
        this->nume = nume;
        this->nrMese = nrMese;
        this->esteDeschis = esteDeschis;

        this->adresa = new char[strlen(adresa) + 1];
        strcpy_s(this->adresa, strlen(adresa) + 1, adresa);
    }

    ~Restaurant() {
        if (this->adresa != nullptr) {
            delete[] this->adresa;
        }
    }

    Restaurant(const Restaurant& copie) {
        this->nume = copie.nume;
        this->nrMese = copie.nrMese;
        this->esteDeschis = copie.esteDeschis;

        if (copie.adresa != nullptr) {
            this->adresa = new char[strlen(copie.adresa) + 1];
            strcpy_s(this->adresa, strlen(copie.adresa) + 1, copie.adresa);
        }
        else {
            this->adresa = nullptr;
        }
    }

    // afisare consola
    friend void operator<<(ostream& out, Restaurant r) {
        out << endl << "Nume: " << r.nume;
        out << endl << "Nr mese: " << r.nrMese;
        out << endl << (r.esteDeschis ? "Deschis" : "Inchis");
        out << endl << (r.adresa != nullptr ? "Adresa: " + string(r.adresa) : "Adresa necunoscuta");
        out << endl;
    }

    // scriere in fisier text
    friend void operator<<(fstream& outFile, Restaurant r) {
        outFile << r.nume << endl;
        outFile << r.nrMese << endl;
        outFile << r.esteDeschis << endl;
        outFile << r.adresa << endl;
    }

    // citire din fisier text
    friend void operator>>(ifstream& inFile, Restaurant& r) {
        inFile >> r.nume;
        inFile >> r.nrMese;
        inFile >> r.esteDeschis;

        if (r.adresa != nullptr) {
            delete[] r.adresa;
            r.adresa = nullptr;
        }

        char buffer[50];
        inFile >> buffer;

        r.adresa = new char[strlen(buffer) + 1];
        strcpy_s(r.adresa, strlen(buffer) + 1, buffer);
    }
};

int main() {
    Restaurant r1("LaMama", "StradaVictoriei", 20, true);

    fstream fisierOut("Restaurant.txt", ios::out);
    fisierOut << r1;
    fisierOut.close();

    Restaurant r2;
    cout << "Inainte de citire:";
    cout << r2;

    ifstream fisierIn("Restaurant.txt", ios::in);
    fisierIn >> r2;
    fisierIn.close();

    cout << endl << "Dupa citire:";
    cout << r2;

    return 0;
}
