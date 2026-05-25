#include <iostream>
#include <string>
#include <conio.h>
#include <limits>
using namespace std;

struct Cancion {
    string nombre;
    string artista;
    float duracion;
    Cancion* siguiente;
    Cancion* anterior;
};

class ListaCircular {
private:
    Cancion* inicio;
public:
    ListaCircular() : inicio(nullptr) {}

    void agregarCancion(string nombre, string artista, float duracion) {
        Cancion* nueva = new Cancion{nombre, artista, duracion, nullptr, nullptr};
        if (!inicio) {
            inicio = nueva;
            inicio->siguiente = inicio;
            inicio->anterior = inicio;
        } else {
            Cancion* ultima = inicio->anterior;
            ultima->siguiente = nueva;
            nueva->anterior = ultima;
            nueva->siguiente = inicio;
            inicio->anterior = nueva;
        }
        cout << "Cancion agregada correctamente.\n";
    }

    void mostrarLista() {
        if (!inicio) {
            cout << "La lista está vacia.\n";
            return;
        }
        Cancion* actual = inicio;
        do {
            cout << " " << actual->nombre 
                 << " - " << actual->artista 
                 << " (" << actual->duracion << " min)\n";
            actual = actual->siguiente;
        } while (actual != inicio);
    }

    void reproducir() {
        if (!inicio) {
            cout << "No hay canciones para reproducir.\n";
            return;
        }
        Cancion* actual = inicio;
        bool reproduciendo = true;
        cout << "Modo reproduccion iniciado. Usa flechas (<-) (->) y ESC para salir.\n";

        while (reproduciendo) {
            cout << "\nReproduciendo: " << actual->nombre 
                 << " - " << actual->artista 
                 << " (" << actual->duracion << " min)\n";

            int tecla = _getch();
            if (tecla == 27) { // ESC
                reproduciendo = false;
            } else if (tecla == 75) { 
                actual = actual->anterior;
            } else if (tecla == 77) { 
                actual = actual->siguiente;
            }
        }
    }
};

int main() {
    ListaCircular playlist;
    int opcion;
    do {
        cout << "\n--- MENU ---\n";
        cout << "1. Agregar cancion\n";
        cout << "2. Mostrar lista completa\n";
        cout << "3. Reproducir playlist\n";
        cout << "4. Salir\n";
        cout << "Seleccione una opcion: ";
        cin >> opcion;
        cin.ignore();

        if (opcion == 1) {
            string nombre, artista;
            float duracion;
            cout << "Nombre de la cancion: ";
            getline(cin, nombre);
            cout << "Artista: ";
            getline(cin, artista);
            cout << "Duracion (minutos): ";
            cin >> duracion;
            playlist.agregarCancion(nombre, artista, duracion);
        } else if (opcion == 2) {
            playlist.mostrarLista();
        } else if (opcion == 3) {
            playlist.reproducir();
        } else if (opcion == 4) {
            cout << "Saliendo del programa...\n";
        } else if(cin.fail()){
            cin.clear(); 
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Opcion incorrecta. Por favor ingrese un numero entero.\n";
            
        }
    } while (opcion != 4);

    cout << "Saliendo del programa...\n";
    return 0;
}