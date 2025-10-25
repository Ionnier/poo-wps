#include <iostream>
#include <random>
#include <set>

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


class GameDificulty { // in general as folosi un namespace in care nu expun functii
                      // dar intrucat nu prea sunt promovate la acest curs folosim clase si folosim modificatorii de vizibilitate
public:
    enum Dificultate {
        USOR, MEDIU, DIFICIL
    }; // as fi fosolosit enum-ul separat dar nu pot definii functii in stilul in care imi doresc in C++

    static Dificultate of(const std::string& aux);

    static std::vector<Dificultate> allCases() {
        return {
            GameDificulty::Dificultate::USOR,
            GameDificulty::Dificultate::MEDIU,
            GameDificulty::Dificultate::DIFICIL,
        };
    }

    static const std::vector<std::string> cuvinte; // constantele statice mai merg lasate publice
    static std::vector<std::string> getCuvinteFiltrate(Dificultate d) {
        std::vector<std::string> cuvinteFiltrate;
        for (auto & cuvant_: cuvinte) {
            if (GameDificulty::of(cuvant_) == d) {
                cuvinteFiltrate.push_back(cuvant_);
            }
        }
        return cuvinteFiltrate;
    }
    static std::string getCuvantDeDficiultate(Dificultate d) {
        auto cuvinte = getCuvinteFiltrate(d);

        if (cuvinte.empty()) {
            return "";
        }

        if (cuvinte.size() == 1) {
            return cuvinte[0];
        }

        return cuvinte[getNumarAleator(0, cuvinte.size() - 1)];
    }
private:
    static int maxScoreOfDificulty(GameDificulty::Dificultate);
};

const std::vector<std::string> GameDificulty::cuvinte = {
    "asdasd",
    "bsdsd",
    "asdad",
    "asdasdsa",
    "wewe"
};

int GameDificulty::maxScoreOfDificulty(Dificultate d)  {
    switch (d) {
        case Dificultate::USOR: {
            return 50;
        }
        case Dificultate::MEDIU: {
            return 100;
        }
        case Dificultate::DIFICIL: {
            return 200;
        }
    }
}

GameDificulty::Dificultate GameDificulty::of(const std::string &aux) {
    int score = 0;

    // adaugare scor in functie de lungimea cuvantului
    score += aux.size() * 5;

    // adaugare scor in functie de numarul distinct de litere
    std::set<char> checker(aux.cbegin(), aux.cend());
    score += checker.size() * 10;

    // sortez dificultatile ca sa fie cea mai grea prima, nu e un lucru bun ca e facut aici
    auto cases = allCases();
    std::sort(cases.begin(), cases.end(), [](Dificultate a, Dificultate b) {
        return GameDificulty::maxScoreOfDificulty(a) > GameDificulty::maxScoreOfDificulty(b);
    });

    for (auto case_ : cases) {
        if (score > GameDificulty::maxScoreOfDificulty(case_)) {
            return case_;
        }
    }

    return Dificultate::USOR;
}

int main()
{
    auto cuvant = GameDificulty::getCuvantDeDficiultate(GameDificulty::DIFICIL);
    if (cuvant.empty()) {
        std::cout << "Nu s-a putut gasi cuvant de dificultatea potrivita";
        return 0;
    }
    Spanzuratoarea s(cuvant, getNumarAleator(2, 5));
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
