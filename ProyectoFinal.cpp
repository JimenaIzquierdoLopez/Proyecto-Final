//LIBRERIAS
#include <iostream>
#include <vector>
using namespace std;

//ESTRUCTURA PARA NODO
struct Nodo {
    int valor; //valor que se guardara en el nodo
    vector<Nodo*> hijosIzq; // nodo con valor menor que nodo padre
    vector<Nodo*> hijosDer; // nodo con valor mayor que nodo padre

    Nodo(int v) { valor = v; } //se inicia la variable v con el valor del nodo
};

//CLASE ARBOL
class Arbol {
private:
    Nodo* raiz; //Nodo denominado raiz

    // Funcion que nos permite buscar el nodo que se necesite para diferentes acciones
    Nodo* buscar(Nodo* nodo, int valor) {
        if (nodo == nullptr) return nullptr; //Si el nodo no existe no se devolvera ningun nodo
        if (nodo->valor == valor) return nodo; //si el valor ingresado si existe se devolvera el nodo buscado

        for (auto hijo : nodo->hijosIzq) { //recorre todos los hijos izquierdos
            Nodo* encontrado = buscar(hijo, valor); //por cada nodo utilizamos la funcion buscar
            if (encontrado) return encontrado; //si encuentra el nodo lo devuelve
        }

        for (auto hijo : nodo->hijosDer) { //recorre todos los hijos derechos
            Nodo* encontrado = buscar(hijo, valor); //por cada nodo utiliza la funcion buscar
            if (encontrado) return encontrado; //si encuentra el nodo lo devuelve
        }

        return nullptr; //no existe el nodo, por lo que no retorna ninguno
    }

    // MOSTRAR ARBOL
    void mostrarRecursivo(Nodo* nodo, int nivel) { 
        if (nodo == nullptr) return;  
        for (int i = 0; i < nivel; i++) cout << "    ";
        cout << "- " << nodo->valor << endl;

        for (auto hijo : nodo->hijosIzq)
            mostrarRecursivo(hijo, nivel + 1);
        for (auto hijo : nodo->hijosDer)
            mostrarRecursivo(hijo, nivel + 1);
    }

    // Recorridos
    void preorden(Nodo* nodo) {
        if (nodo == nullptr) return;
        cout << nodo->valor << " ";
        for (auto hijo : nodo->hijosIzq) preorden(hijo);
        for (auto hijo : nodo->hijosDer) preorden(hijo);
    }

    void inorden(Nodo* nodo) {
        if (nodo == nullptr) return;
        for (auto hijo : nodo->hijosIzq) inorden(hijo);
        cout << nodo->valor << " ";
        for (auto hijo : nodo->hijosDer) inorden(hijo);
    }

    void postorden(Nodo* nodo) {
        if (nodo == nullptr) return;
        for (auto hijo : nodo->hijosIzq) postorden(hijo);
        for (auto hijo : nodo->hijosDer) postorden(hijo);
        cout << nodo->valor << " ";
    }

    // Calcular altura del árbol (sin usar std::max)
    int altura(Nodo* nodo) {
        if (nodo == nullptr) return 0;

        int maxAltura = 0;
        for (auto hijo : nodo->hijosIzq) {
            int h = altura(hijo);
            if (h > maxAltura) maxAltura = h;
        }
        for (auto hijo : nodo->hijosDer) {
            int h = altura(hijo);
            if (h > maxAltura) maxAltura = h;
        }

        return 1 + maxAltura;
    }

    // Verificar si es binario (máximo un hijo izq y un hijo der)
    bool esBinario(Nodo* nodo) {
        if (nodo == nullptr) return true;

        if (nodo->hijosIzq.size() > 1 || nodo->hijosDer.size() > 1)
            return false;

        for (auto hijo : nodo->hijosIzq)
            if (!esBinario(hijo)) return false;
        for (auto hijo : nodo->hijosDer)
            if (!esBinario(hijo)) return false;

        return true;
    }

public:
    Arbol() { raiz = nullptr; }

    void crearRaiz(int valor) {
        if (raiz != nullptr) {
            cout << "La raiz ya existe.\n";
            return;
        }
        raiz = new Nodo(valor);
        cout << "Raiz creada con valor " << valor << endl;
    }

    void agregarNodo(int padre, int nuevoValor) {
        if (raiz == nullptr) {
            cout << "Primero debes crear la raiz.\n";
            return;
        }

        Nodo* nodoPadre = buscar(raiz, padre);
        if (nodoPadre == nullptr) {
            cout << "No se encontro el nodo padre con valor " << padre << ".\n";
            return;
        }

        if (nuevoValor < nodoPadre->valor) {
            nodoPadre->hijosIzq.push_back(new Nodo(nuevoValor));
            cout << "Nodo " << nuevoValor << " agregado a la IZQUIERDA de " << padre << ".\n";
        } else {
            nodoPadre->hijosDer.push_back(new Nodo(nuevoValor));
            cout << "Nodo " << nuevoValor << " agregado a la DERECHA de " << padre << ".\n";
        }
    }

    void mostrar() {
        if (raiz == nullptr) {
            cout << "El arbol esta vacio.\n";
            return;
        }
        cout << "\nEstructura del arbol:\n";
        mostrarRecursivo(raiz, 0);
    }

    void recorrer(int tipo) {
        if (raiz == nullptr) {
            cout << "El arbol esta vacio.\n";
            return;
        }

        cout << "\nRecorrido: ";
        if (tipo == 1) {
            cout << "Preorden:  ";
            preorden(raiz);
        } else if (tipo == 2) {
            cout << "Inorden:  ";
            inorden(raiz);
        } else if (tipo == 3) {
            cout << "Postorden:  ";
            postorden(raiz);
        }
        cout << endl;
    }

    void mostrarAltura() {
        cout << "La altura del arbol es: " << altura(raiz) << endl;
    }

    void verificarBinario() {
        if (esBinario(raiz))
            cout << "El arbol ES binario.\n";
        else
            cout << "El arbol NO es binario.\n";
    }

    void realizarTodosRecorridos() {
        cout << "\nPreorden: ";
        preorden(raiz);
        cout << "\nInorden: ";
        inorden(raiz);
        cout << "\nPostorden: ";
        postorden(raiz);
        cout << endl;
    }
};

int main() {
    Arbol arbol;
    int opcion;

    do {
        cout << "\n==================== MENU ARBOL  ====================\n";
        cout << "1. Crear nodo raiz\n";
        cout << "2. Agregar nuevo nodo\n";
        cout << "3. Mostrar arbol\n";
        cout << "4. Recorridos (Preorden, Inorden, Postorden)\n";
        cout << "5. Altura del arbol\n";
        cout << "6. Es binario\n";
        cout << "7. Realizar todos los recorridos\n";
        cout << "8. Salir\n";
        cout << "======================================================\n";
        cout << "Seleccione una opcion: ";
        cin >> opcion;

        switch (opcion) {
            case 1: {
                int valor;
                cout << "Ingrese valor de la raiz: ";
                cin >> valor;
                arbol.crearRaiz(valor);
                break;
            }
            case 2: {
                int padre, nuevo;
                cout << "Ingrese valor del nodo padre: ";
                cin >> padre;
                cout << "Ingrese valor del nuevo nodo: ";
                cin >> nuevo;
                arbol.agregarNodo(padre, nuevo);
                break;
            }
            case 3:
                arbol.mostrar();
                break;
            case 4: {
                int tipo;
                cout << "1. Preorden\n2. Inorden\n3. Postorden\nSeleccione tipo de recorrido: ";
                cin >> tipo;
                arbol.recorrer(tipo);
                break;
            }
            case 5:
                arbol.mostrarAltura();
                break;
            case 6:
                arbol.verificarBinario();
                break;
            case 7:
                arbol.realizarTodosRecorridos();
                break;
            case 8:
                cout << "Saliendo...\n";
                break;
            default:
                cout << "Opcion invalida.\n";
        }
    } while (opcion != 8);

    return 0;
}
