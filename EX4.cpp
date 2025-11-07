#include <iostream>
#include <vector>
#include <stdexcept>
#include <string>
using namespace std;

template <typename T>
class Pile {
    vector<T> data;
public:
    void empiler(const T& element) { data.push_back(element); }

    T depiler() {
        if (estVide()) throw runtime_error("Pile vide : impossible de dépiler !");
        T val = data.back();
        data.pop_back();
        return val;
    }

    T sommet() const {
        if (estVide()) throw runtime_error("Pile vide : impossible d'obtenir le sommet !");
        return data.back();
    }

    bool estVide() const { return data.empty(); }

    void inverser() {
        int n = data.size();
        for (int i = 0; i < n / 2; ++i) {
            swap(data[i], data[n - i - 1]);
        }
    }

    void afficher() const {
        cout << "Pile (top -> bottom) : ";
        for (auto it = data.rbegin(); it != data.rend(); ++it) cout << *it << " ";
        cout << "\n";
    }
};

int main() {
    Pile<int> pi;
    Pile<string> ps;
    Pile<double> pd;

    
    pi.empiler(1);
    pi.empiler(2);
    pi.empiler(3);
    pi.afficher();
    cout << "Depile : " << pi.depiler() << "\n";
    pi.afficher();
    pi.inverser();
    cout << "Pile inversée : ";
    pi.afficher();

    
    ps.empiler("Alice");
    ps.empiler("Bob");
    ps.afficher();
    cout << "Sommet : " << ps.sommet() << "\n";

    // Test pile double
    pd.empiler(3.14);
    pd.empiler(2.71);
    pd.afficher();
    cout << "Depile : " << pd.depiler() << "\n";

    
    try {
        Pile<int> vide;
        vide.depiler();
    }
    catch (const runtime_error& e) {
        cout << "Exception attrapée : " << e.what() << "\n";
    }

    return 0;
}
