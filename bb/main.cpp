#include <iostream>
#include <vector>

class Carte {
private:
    const int id;
    std::string titlu;
    std::string autor;
    static int contor;
    static int idGenerator;
public:
    Carte(const std::string & titlu, 
        const std::string & autor): titlu(titlu), autor(autor), id(idGenerator++) {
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
    Carte c("cc", "dd");
    Carte d("cc", "dd");
    Carte f("cc", "dd");
    b.addBook(c);
    b.addBook(d);
    b.addBook(f);
    for (auto &book: b.getBooks()) {
        std::cout << book << std::endl;
    }
}

std::ostream & operator<<(std::ostream &out, const Carte &c) {
    c.afisare(out);
    return out;
}

void Carte::afisare(std::ostream &out) const {
    out << "Carte(id = "<< id <<", titlu = " << this->titlu << ", autor = " << this->autor << ")";
}

int Carte::contor = 0;
int Carte::idGenerator = 0;
