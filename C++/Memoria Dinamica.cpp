#include <iostream>
using namespace std;

struct SubNodo {
    int dato;
    SubNodo* siguiente;
    SubNodo(int d): dato(d), siguiente(nullptr) {}
};

struct Nodo{
    int dato;
    Nodo* siguiente;
    Nodo* anterior;
    SubNodo* sublista;
    Nodo(int d): dato(d), siguiente(nullptr), anterior(nullptr), sublista(nullptr) {}
};

class ListaDobleConSub{
    Nodo* inicio;
    public:
           ListaDobleConSub(): inicio(nullptr) {}

    void agregarFinal(int valor){
        Nodo* nuevo = new Nodo(valor);
        if (!inicio) {
            inicio = nuevo;
        }else{
            Nodo* p = inicio;
            while (p->siguiente) p = p->siguiente;
            p->siguiente = nuevo;
            nuevo->anterior = p;
    }
}

   void agregarSub(int posicion, int valor){
        Nodo* p = inicio;
        int i = 0;
        while (p && i < posicion){
            p = p->siguiente;
            i++;
      }
        if (!p){
            cout << "Posicion invalida" << endl;
            return;
       }
        SubNodo* nuevo = new SubNodo(valor);
        if(!p->sublista) {
            p->sublista = nuevo;
        }else {
            SubNodo* q = p->sublista;
            while (q->siguiente) q = q->siguiente;
            q->siguiente = nuevo;
         }
     }

   void mostrar() const{
        Nodo* p = inicio;
        int idx = 0;
        while (p) {
            cout << "Nodo[" << idx << "] = " << p->dato << " -> ";
            SubNodo* q = p->sublista;
            if (!q) cout << "(sin sublista)";
            else {
                while (q){
                    cout << q->dato << " -> ";
                    q = q->siguiente;
                  }
                cout << "NULL";
             }
            cout << endl;
            p = p->siguiente;
            idx++;
         }
}

    ~ListaDobleConSub() {
        while (inicio) {
            SubNodo* q = inicio->sublista;
            while (q) {
                SubNodo* temp = q;
                q = q->siguiente;
                delete temp;
            }
            Nodo* temp = inicio;
            inicio = inicio->siguiente;
            delete temp;
            }
        }
 };

int main() {
    ListaDobleConSub lista;
    int opcion;

    do {
        cout << "| ------------------ Menu ------------------ |"<< endl;
        cout << "1. Insertar nodo principal"<< endl;
        cout << "2. Insertar en sublista"<< endl;
        cout << "3. Mostrar lista completa"<< endl;
        cout << "4. Salir"<< endl;
        cout << "Elige opcion: ";
        cin >> opcion;

        switch(opcion) {
            case 1: {
                int valor;
                cout << "Valor para nodo principal: ";
                cin >> valor;
                lista.agregarFinal(valor);
                break;
            }
            case 2: {
                int pos, valor;
                cout << "Posicion del nodo principal (0 para el primero): ";
                cin >> pos;
                cout << "Valor para sublista: ";
                cin >> valor;
                lista.agregarSub(pos, valor);
                break;
            }
            case 3:
                lista.mostrar();
                break;
            case 4:
                cout << "Saliendo..." << endl;
                break;
            default:
                cout << "Opcion invalida, intenta otra vez " << endl;
        }
    } while (opcion != 4);

    return 0;
}
