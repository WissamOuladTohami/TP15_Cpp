#include <iostream>
using namespace std;

class Noeud {
public:
    int valeur;
    Noeud* suivant;
    Noeud(int val) : valeur(val), suivant(nullptr) {}
};

class ListeChainee {
    Noeud* tete;
    int nbElements;
public:
    ListeChainee() : tete(nullptr), nbElements(0) {}
    
    ~ListeChainee() {
        Noeud* courant = tete;
        while (courant) {
            Noeud* temp = courant;
            courant = courant->suivant;
            delete temp;
        }
    }

    void ajouterDebut(int valeur) {
        Noeud* n = new Noeud(valeur);
        n->suivant = tete;
        tete = n;
        nbElements++;
    }

    void ajouterFin(int valeur) {
        Noeud* n = new Noeud(valeur);
        if (!tete) {
            tete = n;
        } else {
            Noeud* courant = tete;
            while (courant->suivant) courant = courant->suivant;
            courant->suivant = n;
        }
        nbElements++;
    }

    void supprimer(int valeur) {
        Noeud* courant = tete;
        Noeud* precedent = nullptr;
        while (courant) {
            if (courant->valeur == valeur) {
                if (precedent) precedent->suivant = courant->suivant;
                else tete = courant->suivant;
                delete courant;
                nbElements--;
                return;
            }
            precedent = courant;
            courant = courant->suivant;
        }
    }

    void afficher() const {
        Noeud* courant = tete;
        while (courant) {
            cout << courant->valeur << " -> ";
            courant = courant->suivant;
        }
        cout << "NULL\n";
    }

    int taille() const { return nbElements; }


    class Iterator {
        Noeud* courant;
    public:
        Iterator(Noeud* n) : courant(n) {}
        int& operator*() { return courant->valeur; }
        Iterator& operator++() { courant = courant->suivant; return *this; }
        bool operator!=(const Iterator& other) const { return courant != other.courant; }
    };

    Iterator begin() { return Iterator(tete); }
    Iterator end() { return Iterator(nullptr); }
};

int main() {
    ListeChainee liste;
    liste.ajouterDebut(3);
    liste.ajouterDebut(1);
    liste.ajouterFin(5);
    liste.ajouterFin(7);

    cout << "Liste : ";
    liste.afficher();
    cout << "Taille : " << liste.taille() << "\n";

    liste.supprimer(5);
    cout << "Après suppression de 5 : ";
    liste.afficher();
    cout << "Taille : " << liste.taille() << "\n";

    cout << "Parcours avec l'itérateur : ";
    for (auto& val : liste) cout << val << " ";
    cout << "\n";

    return 0;
}
