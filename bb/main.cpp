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

    virtual ~Obiect() {
        contor -=1;
    }

    friend std::ostream& operator<<(std::ostream& out, const Obiect& c);
    static int getNrObiecte() { return Obiect::contor; }
protected:
    virtual void afisare(std::ostream& out) const = 0;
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

class Revista: public Obiect {
private:
    std::string titlu;
    int month;
    int year;

    void afisare(std::ostream &out) const;
public:
    Revista(const std::string &titlu, int month, int year)
        : titlu(titlu),
          month(month),
          year(year) {
    }
};


class Biblioteca {
private:
    std::vector<Obiect*> objects;
public:
    void addObject(Obiect *c) {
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
    b.addObject(new Carte("cc", "dd"));
    b.addObject(new Carte("cc", "dd"));
    b.addObject(new Carte("cc", "dd"));
    b.addObject(new Revista("aa", 10, 2025));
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

void Revista::afisare(std::ostream &out) const {
    out << "Revista(nume = " << titlu << ", luna = " << this->month << ", an" << this->year << ", ";
    Obiect::afisare(out);
    out << ")";
}
