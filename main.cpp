#include <iostream>
#include <random>
#include <set>

class Spanzuratoarea {
private:
    const std::string cuvantNecunoscut;
    std::string cuvantActual; // progresul utilizatorului in cautarea spre cuvantul necunoscut
    int nrVieti;
    int scor;
    int correctInARow;

    void addToScore(bool correct) {
        if (correct) {
            scor += correctInARow * 10;
            correctInARow += 1;
        } else {
            correctInARow = 1;
        }
    }

    void alegeLitera(char c, bool addToScore);
public:
    // Pentru a începe un joc, e necesar să știm cuvântu-l pe care vrem să-l ghicim
    // și numărul de vieți pe care îl avem la dispoziție
    // putem adăuga niște valori implicite
    Spanzuratoarea(const std::string &cuvant_necunoscut, int nr_vieti, int nr_caractere_cunoscute = 0)
        : cuvantNecunoscut(cuvant_necunoscut),
          nrVieti(nr_vieti), scor(0), correctInARow(1) {

        // cuvântul actual este mereu construit
        cuvantActual = cuvantNecunoscut; // se copiaza cuvantul necunoscut in cuvantul actual

        for (int i = 0; i < cuvantNecunoscut.size(); i++) {
            // folosim .size(), o metodă a clasei string pentru a obține numărul de caractere
            // pentru a vedea metodele definite pe o clasă, în CLion (sau orice IDE/Editor)
            // scriem numele variabilei . (sau -> pe pointer)
            // cuvantNecunoscut.
            // ar trebui să apară o fereastră ce listează toate metodele disponibile
            // evident, doar din experiență putem să cunoaștem clasele de care am avea nevoie sau metodele importante
            // putem consulta și https://en.cppreference.com/w/, dar nu e nevoie, doar un search pe Google e suficient

            // modificăm cuvântul în caractere necunoscute
            cuvantActual[i] = '*';
        }

        std::set<char> setOfCharacters(cuvantNecunoscut.cbegin(), cuvantNecunoscut.cend());
        if (setOfCharacters.size() > nr_caractere_cunoscute) {
            int i = 0;
            // ar trebui sa fie randomized
            for (auto character_: setOfCharacters) {
                if (i >= nr_caractere_cunoscute) {
                    break;
                }
                alegeLitera(character_, false);
                i += 1;
            }
        }
    }

    int getNrVieti() const;
    int getScor() const;
    const std::string& getCuvantActual() const;
    void alegeLitera(char c) {
        alegeLitera(c, true);
    }

    bool esteJocTerminat() const;
    bool esteJocCastigat() const;
};

int Spanzuratoarea::getScor() const {
    return scor;
}

int uniqueCharactersInString(const std::string& aux) {
    std::set<char> checker(aux.cbegin(), aux.cend());
    return checker.size();
}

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

void Spanzuratoarea::alegeLitera(char c, bool shouldAddToScore) {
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

    // momentan avem un bug in care nu luam in calcul atunci cand se introduce o litera care exista deja,
    // dar ignoram
    if (shouldAddToScore) {
        addToScore(foundOnce);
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

    static std::string getCuvantDeDificiultate(Dificultate d) {
        auto cuvinte = getCuvinteFiltrate(d);

        if (cuvinte.empty()) {
            return "";
        }

        if (cuvinte.size() == 1) {
            return cuvinte[0];
        }

        return cuvinte[getNumarAleator(0, cuvinte.size() - 1)];
    }

    static int numarVieti(Dificultate d) {
        switch (d) {
            case USOR:
                return 10;
            case MEDIU:
                return 5;
            case DIFICIL:
                return 3;
        }
    }

    static int litereCunoscuteDin(const std::string& cuvant, Dificultate d) {
        return procentajLitereCunoscuteBazatPeDificultate(d) * float(uniqueCharactersInString(cuvant));
    }

private:
    static int maxScoreOfDificulty(GameDificulty::Dificultate d) {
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

    static float procentajLitereCunoscuteBazatPeDificultate(Dificultate d) {
        switch (d) {
            case USOR:
                return 0.5f;
            case MEDIU:
                return 0.2f;
            case DIFICIL:
                return 0.1f;
        }
    }
};

const std::vector<std::string> GameDificulty::cuvinte = {
    "asdasd",
    "bsdsd",
    "asdad",
    "asdasdsa",
    "wewe"
};

GameDificulty::Dificultate GameDificulty::of(const std::string &aux) {
    int score = 0;

    // adaugare scor in functie de lungimea cuvantului
    score += aux.size() * 5;

    // adaugare scor in functie de numarul distinct de litere
    score += uniqueCharactersInString(aux) * 10;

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

Spanzuratoarea getGameBasedOnDificulty(GameDificulty::Dificultate d) {
    // Functia aceasta ar trebui sa fie statica in clasa Spanzuratoarea, insa datorita unor constrangeri
    // (vreau sa fie doar un fisier + se vede dificil pe git daca mut cele doua clase)
    // o las asa

    auto cuvant = GameDificulty::getCuvantDeDificiultate(d);

    if (cuvant.empty()) {
        std::cout << "Nu s-a putut gasi cuvant de dificultatea potrivita";
        return {"eroare", 0};
    }

    return {
        cuvant, GameDificulty::numarVieti(d), GameDificulty::litereCunoscuteDin(cuvant, d)
    };
}

void playGame(Spanzuratoarea &s) {
    char c;
    while (!s.esteJocTerminat()) {
        std::cout << s.getCuvantActual() << " " << s.getNrVieti() << std::endl;
        std::cout << "Introduceti litera (! pentru anulare) = ";
        std::cin >> c;
        if (c == '!') {
            return;
        }
        s.alegeLitera(c);
    }

    if (s.esteJocCastigat()) {
        std::cout << "Felicitari! Ai castigat! Scor: " << s.getScor() << std::endl;
    } else {
        std::cout << "Ai pierdut..." << std::endl;
    }
}

class User {
private:
    std::string name;
    std::vector<Spanzuratoarea> games;
public:
    User(const std::string& name): name(name) {

    }

    std::string getName() const {
        return name;
    }

    int getScor() const {
        int sum_of_elems = 0;
        for (const Spanzuratoarea &game: games) {
            sum_of_elems += game.getScor();
        }
        return sum_of_elems;
    }


    void playerMenu() {
        int choice;
        const std::vector<std::string> options = {
            "0. Iesire",
            "1. Adauga un joc",
        };
        const int diff = options.size();
        while (true) {
            for (auto &option: options) {
                std::cout << option << std::endl;
            }
            for (int i = 0; i < games.size(); i++) {
                Spanzuratoarea& current = games[i];
                std::cout << i + diff << ". Resume: " << current.getCuvantActual() << " " << current.getNrVieti() << " Scor: " << current.getScor() << std::endl;
            }
            std::cout << "Alegere = ";
            std::cin >> choice;
            if (choice == 0) {
                return;
            }
            if (choice == 1) {
                games.push_back(getGameBasedOnDificulty(GameDificulty::USOR));
                playGame(games[games.size() - 1]);
            }
            if (choice - diff < games.size()) {
                playGame(games[choice - diff]);
            }
        }

    }
};

int main()
{
    std::vector<User> users;
    int choice;
    const std::vector<std::string> options = {
        "0. Iesire",
        "1. Adauga utilizator",
        "2. Leaderboard",
    };
    const int diff = options.size();
    while (true) {
        for (auto &option: options) {
            std::cout << option << std::endl;
        }
        for (int i = 0; i < users.size(); i++) {
            User& current = users[i];
            std::cout << i + diff << ". Pick user: " << current.getName() <<  " Scor: " << current.getScor() << std::endl;
        }
        std::cout << "Alegere = ";
        std::cin >> choice;
        if (choice == 0) {
            return 0;
        }
        if (choice == 1) {
            std::string name;
            std::cout << "Introduceti un nume = ";
            std::cin >> name;
            users.push_back({name});
            users[users.size() - 1].playerMenu();
        }
        if (choice == 2) {
            std::vector<const User *> auxUsers;
            for (const User &user: users) {
                auxUsers.push_back(&user);
            }
            std::sort(auxUsers.begin(), auxUsers.end(), [](const User *a, const User *b) {
                return a->getScor() > b->getScor();
            });

            std::cout << "Leaderboard" << std::endl;

            for (int i = 0; i < auxUsers.size(); i ++) {
                std::cout << i + 1 << ". " << auxUsers[i]->getName() << " Scor: " << auxUsers[i]->getScor() << std::endl;
            }
        }
        if (choice - diff < users.size()) {
            users[choice - diff].playerMenu();
        }

    }
    return 0;
}
