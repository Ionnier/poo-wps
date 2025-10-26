#include <iostream>
#include <vector>

class Carte {
private:
    std::string titlu;
    std::string autor;
    static int contor;
public:
    Carte(const std::string & titlu, 
        const std::string & autor): titlu(titlu), autor(autor) {
        contor+=1;
    }

    ~Carte() {
        contor -=1;
    }

    friend std::ostream& operator<<(std::ostream& out, const Carte& c);
    static int getNrObiecte() { return Carte::contor; }
private:
    void afisare(std::ostream& out) const;
};

class Biblioteca {
private:
    std::vector<Carte> objects;
public:
    void addBook(Carte &c) {
        objects.push_back(c);
    }

    const std::vector<Carte>& getBooks() const {
        return this->objects;
    }
};

int main() {
    Biblioteca b;
    std::cout << Carte::getNrObiecte() << std::endl;
    Carte c("aa", "bb");
    {
        Carte c("dd", "ff");
        std::cout << Carte::getNrObiecte() << std::endl;
    }
    std::cout << Carte::getNrObiecte() << std::endl;
    b.addBook(c);
    for (auto &book: b.getBooks()) {
        std::cout << book;
    }
}

std::ostream & operator<<(std::ostream &out, const Carte &c) {
    c.afisare(out);
    return out;
}

void Carte::afisare(std::ostream &out) const {
    out << "Carte(titlu = " << this->titlu << ", autor = " << this->autor << ")";
}

int Carte::contor = 0;
