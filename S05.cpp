/* 
Creați clasa Cinematograf cu atributele: cod (const int), nume (string), tip (enum TipSala: CLASIC, IMAX, VIP), nrProiectii (int) și bilete (int*, alocat dinamic). Adăugați un atribut static nrCinematografe, care numără obiectele create.
Implementați constructorul implicit, constructorul cu parametri, constructorul de copiere, destructorul și operator=. Mai implementați setNume (aruncă excepție dacă numele are sub 3 caractere), totalBilete() și afisare().
În main, creați obiecte, copiați-le, testați excepția și afișați numărul de cinematografe.
*/
#include<iostream>
#include<string>

using namespace std;

enum TipSala { CLASIC = 1, IMAX = 2, VIP = 3 };

class Cinematograf {
private:
    const int cod;
    string nume;
    TipSala tip;
    int nrProiectii;
    int* bilete;

public:
    static int nrCinematografe;

    Cinematograf() : cod(++nrCinematografe) {
        this->nume = "Necunoscut";
        this->tip = CLASIC;
        this->nrProiectii = 0;
        this->bilete = nullptr;
    }

    Cinematograf(int cod, string nume, TipSala tip, int nrProiectii, int* bilete) : cod(cod) {
        this->nume = nume;
        this->tip = tip;
        if (nrProiectii > 0 && bilete != nullptr) {
            this->nrProiectii = nrProiectii;
            this->bilete = new int[nrProiectii];
            for (int i = 0; i < nrProiectii; i++) {
                this->bilete[i] = bilete[i];
            }
        }
        else {
            this->nrProiectii = 0;
            this->bilete = nullptr;
        }
        nrCinematografe++;
    }

    // constructor de copiere
    Cinematograf(const Cinematograf& c) : cod(++nrCinematografe) {
        this->nume = c.nume;
        this->tip = c.tip;
        this->nrProiectii = c.nrProiectii;
        if (c.bilete != nullptr) {
            this->bilete = new int[c.nrProiectii];
            for (int i = 0; i < c.nrProiectii; i++) {
                this->bilete[i] = c.bilete[i];
            }
        }
        else {
            this->bilete = nullptr;
        }
    }

    // operator= (codul nu se modifica)
    Cinematograf& operator=(const Cinematograf& c) {
        if (this != &c) {
            if (this->bilete != nullptr) {
                delete[] this->bilete;
            }
            this->nume = c.nume;
            this->tip = c.tip;
            this->nrProiectii = c.nrProiectii;
            if (c.bilete != nullptr) {
                this->bilete = new int[c.nrProiectii];
                for (int i = 0; i < c.nrProiectii; i++) {
                    this->bilete[i] = c.bilete[i];
                }
            }
            else {
                this->bilete = nullptr;
            }
        }
        return *this;
    }

    ~Cinematograf() {
        if (this->bilete != nullptr) {
            delete[] this->bilete;
        }
    }

    string getNume() {
        return this->nume;
    }

    void setNume(string numeNou) {
        if (numeNou.length() >= 3) {
            this->nume = numeNou;
        }
        else {
            throw "Nume prea scurt";
        }
    }

    int totalBilete() {
        int suma = 0;
        for (int i = 0; i < this->nrProiectii; i++) {
            suma += this->bilete[i];
        }
        return suma;
    }

    void afisare() {
        cout << endl << "Cod: " << this->cod << ", Nume: " << this->nume << ", Tip: ";
        if (this->tip == CLASIC) cout << "CLASIC";
        else if (this->tip == IMAX) cout << "IMAX";
        else cout << "VIP";
        cout << ", Total bilete: " << this->totalBilete();
    }
};

// initializare atribut static
int Cinematograf::nrCinematografe = 0;

int main() {
    Cinematograf c1;
    c1.afisare();

    int* bilete = new int[4] {120, 85, 64, 150};
    Cinematograf c2(15, "City Cinema", IMAX, 4, bilete);
    delete[] bilete;
    c2.afisare();

    Cinematograf c3 = c2;   // constructor de copiere
    c3.afisare();

    c1 = c2;                // operator=
    c1 = c1;                // auto-atribuire
    c1.afisare();

    try {
        c1.setNume("AB");
    }
    catch (const char* mesaj) {
        cout << endl << "Eroare: " << mesaj;
    }

    cout << endl << "Cinematografe create: " << Cinematograf::nrCinematografe << endl;
    return 0;
}
