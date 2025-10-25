#include <iostream>

class Spanzuratoarea {
private:
    const std::string cuvantNecunoscut;
    std::string cuvantActual; // progresul utilizatorului in cautarea spre cuvantul necunoscut
    int nrVieti;
public:
    int getNrVieti() const;
    const std::string& getCuvantActual() const;
    void alegeLitera(char c);
};

int main()
{
    return 0;
}
