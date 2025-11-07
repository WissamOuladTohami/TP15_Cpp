#include <iostream>
#include <list>
#include <vector>
#include <string>
using namespace std;

class TableHachage {
    struct Entree {
        int cle;
        string valeur;
        Entree(int k, const string& v) : cle(k), valeur(v) {}
    };

    vector<list<Entree>> table;
    int capacite;

    int hachage(int cle) const { return cle % capacite; }

public:
    TableHachage(int taille = 10) : capacite(taille) {
        table.resize(capacite);
    }

    void inserer(int cle, const string& valeur) {
        int idx = hachage(cle);
        for (auto& e : table[idx]) {
            if (e.cle == cle) { e.valeur = valeur; return; }
        }
        table[idx].push_back(Entree(cle, valeur));
    }

    string rechercher(int cle) const {
        int idx = hachage(cle);
        for (const auto& e : table[idx]) {
            if (e.cle == cle) return e.valeur;
        }
        return ""; // non trouvé
    }

    void supprimer(int cle) {
        int idx = hachage(cle);
        auto& lst = table[idx];
        for (auto it = lst.begin(); it != lst.end(); ++it) {
            if (it->cle == cle) { lst.erase(it); return; }
        }
    }

    void afficher() const {
        for (int i = 0; i < capacite; ++i) {
            cout << "Case " << i << " : ";
            for (const auto& e : table[i]) {
                cout << "[" << e.cle << " -> " << e.valeur << "] ";
            }
            cout << "\n";
        }
    }
};

int main() {
    TableHachage th(5);

    th.inserer(1, "Alice");
    th.inserer(6, "Bob");
    th.inserer(11, "Charlie");
    th.inserer(2, "David");

    cout << "Table après insertion :\n";
    th.afficher();

    cout << "\nRecherche clé 6 : " << th.rechercher(6) << "\n";
    cout << "Recherche clé 3 : " << th.rechercher(3) << "\n"; // non trouvé

    th.supprimer(6);
    cout << "\nTable après suppression de la clé 6 :\n";
    th.afficher();

    return 0;
}
