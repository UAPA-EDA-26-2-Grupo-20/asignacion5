#include <iostream>
#include <vector>
#include <string>
#include <limits>
using namespace std;

// clase simple, guarda los datos de cada pelicula
class Pelicula {
public:
    string titulo;
    int duracion; // en minutos
    string genero;

    Pelicula(string t, int d, string g) {
        titulo = t;
        duracion = d;
        genero = g;
    }
};

// ordenamiento burbuja por duracion, O(n^2)
void ordenarPorDuracion(vector<Pelicula>& pelis) {
    for (int i = 0; i < (int)pelis.size() - 1; i++) {
        for (int j = 0; j < (int)pelis.size() - 1 - i; j++) {
            if (pelis[j].duracion > pelis[j + 1].duracion) {
                swap(pelis[j], pelis[j + 1]);
            }
        }
    }
}

// busqueda lineal por titulo, O(n)
int buscarPelicula(vector<Pelicula>& pelis, string titulo) {
    for (int i = 0; i < (int)pelis.size(); i++) {
        if (pelis[i].titulo == titulo) return i;
    }
    return -1;
}

// suma recursiva de los minutos vistos, O(n)
int tiempoTotal(vector<Pelicula>& pelis, int i) {
    if (i == (int)pelis.size()) return 0; // caso base
    return pelis[i].duracion + tiempoTotal(pelis, i + 1);
}

void mostrarPeliculas(vector<Pelicula>& pelis) {
    if (pelis.empty()) {
        cout << "Todavia no hay peliculas registradas." << endl;
        return;
    }
    for (int i = 0; i < (int)pelis.size(); i++) {
        cout << i + 1 << ". " << pelis[i].titulo
             << " - " << pelis[i].duracion << " min"
             << " (" << pelis[i].genero << ")" << endl;
    }
}

int main() {
    vector<Pelicula> pelis;
    int opcion;

    do {
        cout << "\n===== REGISTRO DE PELICULAS =====" << endl;
        cout << "1. Agregar pelicula" << endl;
        cout << "2. Mostrar peliculas (ordenadas por duracion)" << endl;
        cout << "3. Buscar pelicula por titulo" << endl;
        cout << "4. Tiempo total viendo peliculas" << endl;
        cout << "5. Salir" << endl;
        cout << "Elige una opcion: ";
        cin >> opcion;

        // por si meten letras en vez de numeros
        if (cin.fail()) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Eso no es un numero valido." << endl;
            continue;
        }
        cin.ignore(); // limpia el enter que queda en el buffer

        if (opcion == 1) {
            string titulo, genero;
            int duracion;

            cout << "Titulo: ";
            getline(cin, titulo);
            cout << "Duracion (minutos): ";
            cin >> duracion;
            cin.ignore();
            cout << "Genero: ";
            getline(cin, genero);

            pelis.push_back(Pelicula(titulo, duracion, genero));
            cout << "Pelicula agregada!" << endl;

        } else if (opcion == 2) {
            ordenarPorDuracion(pelis);
            mostrarPeliculas(pelis);

        } else if (opcion == 3) {
            string buscada;
            cout << "Titulo a buscar: ";
            getline(cin, buscada);

            int pos = buscarPelicula(pelis, buscada);
            if (pos != -1) {
                cout << "Encontrada: " << pelis[pos].titulo
                     << ", dura " << pelis[pos].duracion << " min"
                     << " (" << pelis[pos].genero << ")" << endl;
            } else {
                cout << "Esa pelicula no esta en el registro." << endl;
            }

        } else if (opcion == 4) {
            int total = tiempoTotal(pelis, 0);
            cout << "Tiempo total: " << total << " minutos"
                 << " (" << total / 60 << " horas y " << total % 60 << " min)" << endl;

        } else if (opcion == 5) {
            cout << "Nos vemos!" << endl;

        } else {
            cout << "Opcion invalida, intenta de nuevo." << endl;
        }

    } while (opcion != 5);

    return 0;
}