#include <iostream>
#include <random>

class Spanzuratoarea {
private:
    const std::string cuvantNecunoscut;
    std::string cuvantActual; // progresul utilizatorului in cautarea spre cuvantul necunoscut
    int nrVieti;
public:
    // Pentru a începe un joc, e necesar să știm cuvântu-l pe care vrem să-l ghicim
    // și numărul de vieți pe care îl avem la dispoziție
    // putem adăuga niște valori implicite
    Spanzuratoarea(const std::string &cuvant_necunoscut, int nr_vieti)
        : cuvantNecunoscut(cuvant_necunoscut),
          nrVieti(nr_vieti) {

        // cuvântul actual este mereu construit
        cuvantActual = cuvantNecunoscut; // se copiaza cuvantul necunoscut in cuvantul actual

        for (int i = 0; i < cuvantNecunoscut.size(); i++) {
            // folosim .size(), o metodă a clasei string pentru a obține numărul de caractere
            // pentru a vedea metodele definite pe o clasă, în CLion (sau orice IDE/Editor)
            // scriem numele variabilei . (sau -> pe pointer)
            // cuvantNecunoscut.
            // ar trebui să apară o fereastră ce listează toate metodele disponibile
            // evident, doar din experiență putem să cunoaștem clasele de care am avea nevoie sau metodele importante
            // putem consula și https://en.cppreference.com/w/, dar nu e nevoie, doar un search pe Google e suficient

            // modificăm cuvântul în caractere necunoscute
            cuvantActual[i] = '*';
        }
    }

    int getNrVieti() const;
    const std::string& getCuvantActual() const;
    void alegeLitera(char c);

    bool esteJocTerminat() const;
    bool esteJocCastigat() const;
};

bool Spanzuratoarea::esteJocTerminat() const {
    return (nrVieti <= 0) || esteJocCastigat();
}

bool Spanzuratoarea::esteJocCastigat() const {
    return cuvantActual == cuvantNecunoscut;
}

int Spanzuratoarea::getNrVieti() const {
    return nrVieti;
}

const std::string & Spanzuratoarea::getCuvantActual() const {
    return cuvantActual;
}

void Spanzuratoarea::alegeLitera(char c) {
    // pastram o variabila ce va contoriza dacă litera este corectă
    bool foundOnce = false;

    // iterăm prin variabila în care menținem progresul utilizatorului,
    // dacă litera din cuvântul ce trebuie ghicit coincide cu litera aleasă atunci
    // modificăm progresul utilizatorului

    for (int i = 0; i < cuvantActual.size(); i++) {
        if (cuvantNecunoscut[i] == c) {
            cuvantActual[i] = c;
            foundOnce = true;
        }
    }

    // dacă litera nu este corectă, scădem numărul de vieți
    if (foundOnce == false) {
        nrVieti -= 1;
    }
}

int getNumarAleator(int min, int max) {
    std::random_device rd;
    std::mt19937 gen(rd());

    std::uniform_int_distribution<> dis(min, max);
    return dis(gen);
    return 0;
}

std::string getCuvantAleator() {
    const std::vector<std::string> cuvinte = {
        "hello",
        "abecedar",
        "wooooooow",
        "aaaaaaaa"
    };
    return cuvinte[getNumarAleator(0, cuvinte.size() - 1)];
}

int main()
{
    Spanzuratoarea s(getCuvantAleator(), getNumarAleator(2, 5));
    char literaGhicita;
    while (!s.esteJocTerminat()) {
        std::cout << s.getCuvantActual() << " " << s.getNrVieti() << std::endl;
        std::cout << "Introduceti litera = ";
        std::cin >> literaGhicita;
        s.alegeLitera(literaGhicita);
    }
    if (s.esteJocCastigat()) {
        std::cout << "Felicitari! Ai castigat!";
    } else {
        std::cout << "Ai pierdut...";
    }
    return 0;
}
