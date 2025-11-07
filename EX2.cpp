#include <iostream>
#include <stdexcept>
using namespace std;

class FileVideException : public runtime_error {
public:
    FileVideException(const string& msg) : runtime_error(msg) {}
};

class File {
    int* data;
    int capacite;
    int debut, fin, tailleCourante;

public:
    File(int cap = 10) : capacite(cap), debut(0), fin(0), tailleCourante(0) {
        data = new int[capacite];
    }

    ~File() { delete[] data; }

    bool estVide() const { return tailleCourante == 0; }
    bool estPleine() const { return tailleCourante == capacite; }

    void enfiler(int valeur) {
        if (estPleine()) {
            cout << "File pleine, redimensionnement...\n";
            int* nouveau = new int[capacite * 2];
            for (int i = 0; i < tailleCourante; ++i)
                nouveau[i] = data[(debut + i) % capacite];
            delete[] data;
            data = nouveau;
            debut = 0;
            fin = tailleCourante;
            capacite *= 2;
        }
        data[fin] = valeur;
        fin = (fin + 1) % capacite;
        tailleCourante++;
    }

    int defiler() {
        if (estVide()) throw FileVideException("Impossible de défiler : la file est vide !");
        int val = data[debut];
        debut = (debut + 1) % capacite;
        tailleCourante--;
        return val;
    }

    void afficher() const {
        cout << "File : ";
        for (int i = 0; i < tailleCourante; ++i)
            cout << data[(debut + i) % capacite] << " ";
        cout << "\n";
    }
};

int main() {
    File f(5);

    try {
        f.enfiler(10);
        f.enfiler(20);
        f.enfiler(30);
        f.afficher();

        cout << "Défilé : " << f.defiler() << "\n";
        cout << "Défilé : " << f.defiler() << "\n";
        f.afficher();

        cout << "Défilé : " << f.defiler() << "\n";
        cout << "Défilé : " << f.defiler() << "\n"; 
    }
    catch (const FileVideException& e) {
        cout << "Exception attrapée : " << e.what() << "\n";
    }

    
    int choix, val;
    cout << "\nInterface texte : 1=enfiler, 2=defiler, 0=quitter\n";
    while (true) {
        cout << "Choix : ";
        cin >> choix;
        if (choix == 0) break;
        if (choix == 1) {
            cout << "Valeur à enfiler : ";
            cin >> val;
            f.enfiler(val);
            f.afficher();
        }
        else if (choix == 2) {
            try {
                val = f.defiler();
                cout << "Défilé : " << val << "\n";
                f.afficher();
            }
            catch (const FileVideException& e) {
                cout << e.what() << "\n";
            }
        }
        else cout << "Option invalide\n";
    }

    return 0;
}
