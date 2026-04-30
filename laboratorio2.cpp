#include <iostream>
using namespace std;

// ====================== ESTRUCTURA DEL NODO ======================
struct Nodo {
    int info;
    Nodo* liga;
};

// ====================== CLASE LISTA ======================
class ListaSimple {
private:
    Nodo* cabeza;

public:
    ListaSimple() {
        cabeza = nullptr;
    }

    // ------------------- INSERTAR AL INICIO -------------------
    void insertar_inicio(int dato) {
        Nodo* nuevo = new Nodo();
        nuevo->info = dato;
        nuevo->liga = cabeza;
        cabeza = nuevo;
        cout << "Insertado " << dato << " al inicio.\n";
    }

    // ------------------- INSERTAR DESPUES DE X -------------------
    void insertar_despues_X(int x, int dato) {
        if (cabeza == nullptr) {
            cout << "Lista vacia. No se puede insertar despues de " << x << ".\n";
            return;
        }

        Nodo* actual = cabeza;
        while (actual != nullptr && actual->info != x) {
            actual = actual->liga;
        }

        if (actual == nullptr) {
            cout << "No se encontro el valor " << x << " en la lista.\n";
            return;
        }

        Nodo* nuevo = new Nodo();
        nuevo->info = dato;
        nuevo->liga = actual->liga;
        actual->liga = nuevo;
        cout << "Insertado " << dato << " despues de " << x << ".\n";
    }

    // ------------------- ELIMINAR INICIO -------------------
    void elimina_inicio() {
        if (cabeza == nullptr) {
            cout << "Lista vacia. No se puede eliminar.\n";
            return;
        }
        Nodo* temp = cabeza;
        cabeza = cabeza->liga;
        delete temp;
        cout << "Nodo inicial eliminado.\n";
    }

    // ------------------- ELIMINAR ULTIMO -------------------
    void elimina_ultimo() {
        if (cabeza == nullptr) {
            cout << "Lista vacia.\n";
            return;
        }
        if (cabeza->liga == nullptr) {  // Solo un nodo
            delete cabeza;
            cabeza = nullptr;
            cout << "Nodo unico eliminado.\n";
            return;
        }

        Nodo* actual = cabeza;
        while (actual->liga->liga != nullptr) {
            actual = actual->liga;
        }
        delete actual->liga;
        actual->liga = nullptr;
        cout << "Ultimo nodo eliminado.\n";
    }

    // ------------------- ELIMINAR POR VALOR X -------------------
    void elimina_X(int x) {
        if (cabeza == nullptr) {
            cout << "Lista vacia.\n";
            return;
        }

        // Caso especial: eliminar cabeza
        if (cabeza->info == x) {
            elimina_inicio();
            return;
        }

        Nodo* actual = cabeza;
        while (actual->liga != nullptr && actual->liga->info != x) {
            actual = actual->liga;
        }

        if (actual->liga == nullptr) {
            cout << "No se encontro el valor " << x << ".\n";
            return;
        }

        Nodo* temp = actual->liga;
        actual->liga = temp->liga;
        delete temp;
        cout << "Nodo con valor " << x << " eliminado.\n";
    }

    // ------------------- ELIMINAR ANTES DE X -------------------
    void elimina_antes_de_X(int x) {
        if (cabeza == nullptr || cabeza->liga == nullptr) {
            cout << "No hay suficientes nodos para eliminar antes de " << x << ".\n";
            return;
        }

        if (cabeza->info == x) {
            cout << "No existe nodo antes del primero.\n";
            return;
        }

        Nodo* prev = nullptr;
        Nodo* actual = cabeza;

        while (actual != nullptr && actual->info != x) {
            prev = actual;
            actual = actual->liga;
        }

        if (actual == nullptr) {
            cout << "No se encontro " << x << " en la lista.\n";
            return;
        }

        // prev apunta al nodo antes de X
        if (prev == cabeza) {
            elimina_inicio();
        } else {
            Nodo* temp = prev;
            prev = prev->liga;           // nodo a eliminar
            temp->liga = actual;         // reconectar
            delete prev;
            cout << "Nodo anterior a " << x << " eliminado.\n";
        }
    }

    // ------------------- ELIMINAR DESPUES DE X -------------------
    void elimina_despues_de_X(int x) {
        if (cabeza == nullptr) {
            cout << "Lista vacia.\n";
            return;
        }

        Nodo* actual = cabeza;
        while (actual != nullptr && actual->info != x) {
            actual = actual->liga;
        }

        if (actual == nullptr) {
            cout << "No se encontro " << x << ".\n";
            return;
        }

        if (actual->liga == nullptr) {
            cout << "No hay nodo despues de " << x << ".\n";
            return;
        }

        Nodo* temp = actual->liga;
        actual->liga = temp->liga;
        delete temp;
        cout << "Nodo posterior a " << x << " eliminado.\n";
    }

    // ------------------- IMPRIMIR LISTA -------------------
    void imprimir() {
        if (cabeza == nullptr) {
            cout << "Lista vacia.\n";
            return;
        }

        Nodo* actual = cabeza;
        cout << "Lista: ";
        while (actual != nullptr) {
            cout << actual->info;
            if (actual->liga != nullptr) cout << " -> ";
            actual = actual->liga;
        }
        cout << " -> NULL\n";
    }
};

// ====================== PROGRAMA PRINCIPAL ======================
int main() {
    ListaSimple lista;
    int opcion, valor, x;

    cout << "=== LABORATORIO #2 - LISTAS SIMPLEMENTE ENLAZADAS ===\n";

    do {
        cout << "\n--- MENU INTERACTIVO ---\n";
        cout << "1. Insertar al inicio\n";
        cout << "2. Insertar despues de X\n";
        cout << "3. Eliminar inicio\n";
        cout << "4. Eliminar ultimo\n";
        cout << "5. Eliminar por valor X\n";
        cout << "6. Eliminar antes de X\n";
        cout << "7. Eliminar despues de X\n";
        cout << "8. Imprimir lista\n";
        cout << "0. Salir\n";
        cout << "Opcion: ";
        cin >> opcion;

        switch (opcion) {
            case 1:
                cout << "Ingrese valor: ";
                cin >> valor;
                lista.insertar_inicio(valor);
                lista.imprimir();
                break;

            case 2:
                cout << "Ingrese valor de X: ";
                cin >> x;
                cout << "Ingrese valor a insertar: ";
                cin >> valor;
                lista.insertar_despues_X(x, valor);
                lista.imprimir();
                break;

            case 3:
                lista.elimina_inicio();
                lista.imprimir();
                break;

            case 4:
                lista.elimina_ultimo();
                lista.imprimir();
                break;

            case 5:
                cout << "Ingrese valor a eliminar: ";
                cin >> valor;
                lista.elimina_X(valor);
                lista.imprimir();
                break;

            case 6:
                cout << "Eliminar antes de: ";
                cin >> valor;
                lista.elimina_antes_de_X(valor);
                lista.imprimir();
                break;

            case 7:
                cout << "Eliminar despues de: ";
                cin >> valor;
                lista.elimina_despues_de_X(valor);
                lista.imprimir();
                break;

            case 8:
                lista.imprimir();
                break;

            case 0:
                cout << "Saliendo del programa...\n";
                break;

            default:
                cout << "Opcion invalida.\n";
        }
    } while (opcion != 0);

    return 0;
}