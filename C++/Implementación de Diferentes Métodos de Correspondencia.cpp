#include <iostream>
#include <string>
#include <vector>
#include <map>
#include <limits>
using namespace std;

struct registroNum {
    int key;
    string datos;
};

struct registroAlfa {
    string key;
    string datos;
};

int leerNumero(){
      int numero;
      while (true){
         cin >> numero;
        if (cin.fail()) {
             cin.clear();
             cin.ignore(numeric_limits<streamsize>::max(), '\n');
             cout << "Por favor, ingrese un numero valido: ";
        }else {
             cin.ignore(numeric_limits<streamsize>::max(), '\n');
             return numero;
        }
    }
}

int hashFunction(const string &key, int tableSize) {
     int suma = 0;
     for (char c : key)
       suma += c;
     return suma % tableSize;
}

void correspondenciaDirecta() {
       const int TAM = 10;
       registroNum archivo[TAM];

      for(int i = 0; i < TAM; i++) {
              
        archivo[i].key = -1;
}

       int opcion;
       
      do{
          cout << endl << "---------- Correspondencia Directa ---------" << endl;
          cout << "1. Ingresar datos" << endl;
          cout << "2. Mostrar datos" << endl;
          cout << "3. Volver al menu principal" << endl;
          cout << "Seleccione una opcion: ";
          opcion = leerNumero();

          if(opcion == 1){
               cout << "Ingrese la clave (1-10): ";
               int key = leerNumero();
               int pos = key - 1;
               if (pos >= 0 && pos < TAM) {
                    cout << "Ingrese los datos: ";
                    string datos;
                    getline(cin >> ws, datos);
                    archivo[pos].key = key;
                    archivo[pos].datos = datos;
                    cout << "Registro insertado en la posicion " << pos << endl;
             }else{
                    cout << "Clave fuera de rango" << endl;
            }
        }else if (opcion == 2){
              cout << endl << "------- Registros almacenados ----------" << endl;
              for (int i = 0; i < TAM; i++) {
                  if (archivo[i].key != -1) {
                      cout << "Posicion " << i << ": Clave " << archivo[i].key << " - Datos: " << archivo[i].datos << endl;
        }
      }
}
        }while (opcion != 3);
}

void correspondenciaCalculo() {
     const int TAM = 10;
     vector<registroAlfa> tabla(TAM, {"", ""});

      int opcion;
      do{
          cout << endl << "------------ Correspondencia por Calculo ---------" << endl;
          cout << "1. Ingresar datos" << endl;
          cout << "2. Mostrar datos" << endl;
          cout << "3. Volver al menu principal" << endl;
          cout << "Seleccione una opcion: ";
          opcion = leerNumero();

        if(opcion == 1){
             cout << "Ingrese la clave (alfanumerica): ";
             string key;
             getline(cin >> ws, key);
             cout << "Ingrese los datos: ";
             string datos;
             getline(cin >> ws, datos);
             int pos = hashFunction(key, TAM);
             tabla[pos] = {key, datos};
             cout << "Registro insertado en la posicion: " << pos << endl;
        }else if(opcion == 2){
              cout << endl << "-------- Registros almacenados ---------" << endl;
              for (int i = 0; i < TAM; i++) {
                  if(!tabla[i].key.empty()) {
                       cout << "Posicion " << i << ": Clave " << tabla[i].key << " - Datos: " << tabla[i].datos << endl;
              }
        }
}
              }while (opcion != 3);
}

void correspondenciaAsociacion() {
     const int TAM = 10;
     vector<registroAlfa> datos(TAM, {"", ""});
     map<string, int> indice;
     int siguientePos = 0;

     int opcion;
     do{
           cout << endl << "----------- Correspondencia por Asociacion ---------" << endl;
           cout << "1. Ingresar datos" << endl;
           cout << "2. Mostrar datos" << endl;
           cout << "3. Volver al menu principal" << endl;
           cout << "Seleccione una opcion: ";
           opcion = leerNumero();

         if(opcion == 1){
             if(siguientePos >= TAM){
                  cout << "No hay espacio disponible para mas registros" << endl;
                  continue;
            }
              cout << "Ingrese la clave (alfanumerica): ";
              string key;
              getline(cin >> ws, key);
              cout << "Ingrese los datos: ";
              string dato;
              getline(cin >> ws, dato);
              datos[siguientePos] = {key, dato};
              indice[key] = siguientePos;
              cout << "Registro insertado en la posicion: " << siguientePos << endl;
                siguientePos++;
         }else if(opcion == 2){
               cout << endl << "----------- Registros almacenados ---------" << endl;
               for (const auto &par : indice) {
                     int pos = par.second;
                     cout << "Clave: " << par.first << " - Datos: " << datos[pos].datos << endl;
}
   }
           }while (opcion != 3);
}

int main() {
    int opcion;
    do {
        cout << "----------- Menu Principal -------------" << endl;
        cout << "1. Correspondencia Directa " << endl;
        cout << "2. Correspondencia por Calculo " << endl;
        cout << "3. Correspondencia por Asociacion " << endl;
        cout << "4. Salir" << endl;
        cout << "Seleccione una opcion: ";
        opcion = leerNumero();

        switch (opcion) {
            case 1:
                correspondenciaDirecta();
                break;
            case 2:
                correspondenciaCalculo();
                break;
            case 3:
                correspondenciaAsociacion();
                break;
            case 4:
                cout << "Saliendo..." << endl;
                break;
            default:
                cout << "Opcion invalida" << endl;
        }
    }while (opcion != 4);



     return 0;
}
