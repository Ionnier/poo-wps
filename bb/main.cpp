#include <iostream>
#include <vector>

class Obiect {
private:
    const int id;
    static int contor;
    static int idGenerator;
public:
    Obiect(): id(idGenerator++) {
        contor+=1;
    }

    ~Obiect() {
        contor -=1;
    }

    friend std::ostream& operator<<(std::ostream& out, const Obiect& c);
    static int getNrObiecte() { return Obiect::contor; }
protected:
    virtual void afisare(std::ostream& out) const;
};

class Carte: public Obiect {
private:
    std::string titlu;
    std::string autor;

    void afisare(std::ostream &out) const;
public:
    Carte(const std::string & titlu,
        const std::string & autor): Obiect(), titlu(titlu), autor(autor) {
    }
};

class Biblioteca {
private:
    std::vector<Obiect*> objects;
public:
    void addBook(Obiect *c) {
        objects.push_back(c);
    }

    const std::vector<Obiect*>& getBooks() const {
        return this->objects;
    }

    ~Biblioteca() {
        // ne asumăm că această clasa va avea ownership pe obiectele din interior
        for (auto& object: objects) {
            delete object;
        }
    }
};

int main() {
    Biblioteca b;
    Carte c("cc", "dd");
    Carte d("cc", "dd");
    Carte f("cc", "dd");
    b.addBook(new Carte("cc", "dd"));
    b.addBook(new Carte("cc", "dd"));
    b.addBook(new Carte("cc", "dd"));
    for (auto &book: b.getBooks()) {
        std::cout << *book << std::endl;
    }
}

std::ostream & operator<<(std::ostream &out, const Obiect &c) {
    c.afisare(out);
    return out;
}

void Obiect::afisare(std::ostream &out) const {
    out << "Obiect(id = " << id << ")";
}

int Obiect::contor = 0;
int Obiect::idGenerator = 0;

void Carte::afisare(std::ostream &out) const {
    out << "Carte(titlu = " << titlu << ", autor = " << autor << ", ";
    Obiect::afisare(out);
    out << ")";
}
