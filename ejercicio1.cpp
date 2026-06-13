#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

// Clase Producto
class Producto {
private:
    string nombre;
    double precio;
    int cantidad;

public:
    Producto(string nombre, double precio, int cantidad) {
        this->nombre = nombre;
        this->precio = precio;
        this->cantidad = cantidad;
    }

    string getNombre() {
        return nombre;
    }

    double getPrecio() {
        return precio;
    }

    int getCantidad() {
        return cantidad;
    }

    void mostrar() {
        cout << "Nombre: " << nombre
             << " | Precio: RD$" << precio
             << " | Cantidad: " << cantidad << endl;
    }
};

// Ordenar productos por precio ascendente
void ordenarPorPrecio(vector<Producto>& productos) {
    sort(productos.begin(), productos.end(),
        [](Producto a, Producto b) {
            return a.getPrecio() < b.getPrecio();
        });
}

// Buscar producto por nombre
void buscarProducto(vector<Producto>& productos, string nombreBuscado) {

    bool encontrado = false;

    for (int i = 0; i < productos.size(); i++) {

        if (productos[i].getNombre() == nombreBuscado) {

            cout << "\n=== PRODUCTO ENCONTRADO ===\n";
            productos[i].mostrar();

            encontrado = true;
            break;
        }
    }

    if (!encontrado) {
        cout << "\nProducto no encontrado.\n";
    }
}

// Función recursiva para calcular el total de unidades
int totalUnidades(vector<Producto>& productos, int indice) {

    if (indice >= productos.size()) {
        return 0;
    }

    return productos[indice].getCantidad() +
           totalUnidades(productos, indice + 1);
}

int main() {

    vector<Producto> productos;
    int opcion;

    do {

        cout << "\n===================================" << endl;
        cout << "      SISTEMA DE INVENTARIO" << endl;
        cout << "===================================" << endl;
        cout << "1. Agregar producto" << endl;
        cout << "2. Mostrar productos" << endl;
        cout << "3. Ordenar por precio" << endl;
        cout << "4. Buscar producto" << endl;
        cout << "5. Total de unidades" << endl;
        cout << "0. Salir" << endl;
        cout << "Seleccione una opcion: ";
        cin >> opcion;
        cin.ignore();

        switch (opcion) {

        case 1: {

            string nombre;
            double precio;
            int cantidad;

            cout << "\nNombre del producto: ";
            getline(cin, nombre);

            cout << "Precio: ";
            cin >> precio;

            cout << "Cantidad: ";
            cin >> cantidad;
            cin.ignore();

            productos.push_back(
                Producto(nombre, precio, cantidad)
            );

            cout << "\nProducto agregado correctamente.\n";
            break;
        }

        case 2: {

            if (productos.empty()) {
                cout << "\nNo hay productos registrados.\n";
                break;
            }

            cout << "\n=== PRODUCTOS REGISTRADOS ===\n";

            for (int i = 0; i < productos.size(); i++) {
                productos[i].mostrar();
            }

            break;
        }

        case 3: {

            if (productos.empty()) {
                cout << "\nNo hay productos para ordenar.\n";
                break;
            }

            ordenarPorPrecio(productos);

            cout << "\n=== PRODUCTOS ORDENADOS POR PRECIO ASCENDENTE ===\n";

            for (int i = 0; i < productos.size(); i++) {
                productos[i].mostrar();
            }

            break;
        }

        case 4: {

            if (productos.empty()) {
                cout << "\nNo hay productos registrados.\n";
                break;
            }

            string nombreBuscar;

            cout << "\nIngrese el nombre del producto: ";
            getline(cin, nombreBuscar);

            buscarProducto(productos, nombreBuscar);

            break;
        }

        case 5: {

            if (productos.empty()) {
                cout << "\nNo hay productos registrados.\n";
                break;
            }

            int total = totalUnidades(productos, 0);

            cout << "\n=== TOTAL DE UNIDADES DISPONIBLES ===\n";
            cout << total << endl;

            break;
        }

        case 0:
            cout << "\nGracias por utilizar el sistema.\n";
            break;

        default:
            cout << "\nOpcion invalida. Intente nuevamente.\n";
        }

    } while (opcion != 0);

    return 0;
}