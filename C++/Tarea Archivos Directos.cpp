#include <iostream>
#include <string>
#include <limits>
using namespace std;

const int tableSize = 10;

struct Registro {
    int key;
    string data;
    string estado;
};

int leerNumero(){
    int numero;
    while (true){
        cin >> numero;
        if (cin.fail()){
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Por favor, ingrese un numero valido: ";
          }else {
                 cin.ignore(numeric_limits<streamsize>::max(), '\n');
                 return numero;
            }
     }
}

void agregarRegistro(Registro table[]) {
    int key;
    string data;

     do{
        cout << " Ingrese la llave del registro (0 a 99): ";
        key = leerNumero();

            if (key < 0 || key >= 100) {
            cout << "La llave del registro debe estar entre 0 y 99" << endl;
          }
     } while (key < 0 || key >= 100);

     cout << "Ingrese la informacion del registro: ";
     getline(cin, data);

    int pos = key % tableSize;

    if (table[pos].key == -1) {
        table[pos].key = key;
        table[pos].data = data;
        table[pos].estado = "Ocupado";
        cout << "Registro agregado correctamente en la posicion: " << pos << endl;
     } else {
        cout << "Colision en la posicion: " << pos << endl;
      }
}

void mostrarTabla(Registro table[]) {
    cout << "------------------- Tabla de Registros ------------------" << endl;
    for (int i = 0; i < tableSize; i++) {
        cout << "Posicion " << i << " : ";
        cout << "Llave: " << table[i].key << " | Datos: " << table[i].data << " | Estado: " << table[i].estado << endl;
    }
}

void buscarRegistro(Registro table[], int key) {
    int pos = key % tableSize;

    if (table[pos].key == key) {
        cout << "Registro encontrado en la posicion: " << pos << endl;
        cout << "Llave: " << table[pos].key << "| Datos: " << table[pos].data << "|  Estado: " << table[pos].estado << endl;
    } else {
        cout << "No se encontro un registro con la llave proporcionada " << endl;
    }
}

void eliminarRegistro(Registro table[], int key) {
     int pos = key % tableSize;

     if(table[pos].key == key){
         table[pos].key = -1;
         table[pos].data = "";
         table[pos].estado = "Disponible";
         cout << "Registro eliminado correctamente de la posicion: " << pos << endl;
      }else{
        cout << "No se encontro un registro con esa llave para eliminar " << endl;
    }
}



int main() {
    Registro table[tableSize];
    for (int i = 0; i < tableSize; i++) {
        table[i].key = -1;
        table[i].data = "";
        table[i].estado = "Disponible";
    }

    int opcion;
    int key;

    do {
        cout << "---------------- Menu Principal --------------" << endl;
        cout << "1. Agregar Registro " << endl;
        cout << "2. Buscar Registro " << endl;
        cout << "3. Eliminar Registro " << endl;
        cout << "4. Mostrar la Tabla de Registros " << endl;
        cout << "5. Salir " << endl;
        cout << "Seleccione una opcion: ";

        opcion = leerNumero();

        switch (opcion) {
            case 1:
                agregarRegistro(table);
                break;
            case 2:
                cout << "Ingrese la llave del registro para buscar: ";
                key = leerNumero();
                if (key >= 0 && key < 100){
                    buscarRegistro(table, key);
                }else{
                    cout << "Llave fuera de rango valido (0-99)" << endl;
                  }
                break;
            case 3:
                cout << "Ingrese la llave del registro para eliminar: ";
                key = leerNumero();
                if (key >= 0 && key < 100){
                    eliminarRegistro(table, key);
                }else{
                    cout << "Llave fuera de rango valido (0-99) " << endl;
                    }
                break;
             case 4:
                mostrarTabla(table);
                break;
            case 5:
                cout << "Saliendo... " << endl;
                break;
            default:
                cout << "Opcion no valida " << endl;
        }
    } while (opcion != 5);

    return 0;
}

