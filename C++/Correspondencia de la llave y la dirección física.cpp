#include <iostream>
#include <vector>
#include <algorithm>
#include <string>
#include <limits>

using namespace std;

struct Registro{
       int key;
       string data;
};

struct Indice{
       int key;
       int pos;
};

int leerNumero(){
    int numero;
    while (true){
        cin >> numero;
        if (cin.fail()){
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Por favor, ingrese un numero valido: ";
        } else {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return numero; 
        }
    }
}

void crearIndice(const vector<Registro>& registro, vector<Indice>& indice){
        indice.clear();
        for(int i=0; i < registro.size(); i++){
                 indice.push_back({ registro[i].key, i});
     }
     
        sort(indice.begin(), indice.end(), [](const Indice& a, const Indice& b){
                  return a.key < b.key;                                        
     });
}
        
void agregarRegistro(vector<Registro>& registro, vector<Indice>& indice){
        int key;
        string data;
        
        cout << "Ingrese el ID (llave) del registro: ";
        key = leerNumero();
        cout << "Ingrese la informacion (data) del registro: ";
        getline(cin, data);
        
        registro.push_back({key, data});
        indice.push_back({ key, static_cast<int>(registro.size()-1) });
        
        sort(indice.begin(), indice.end(), [](const Indice& a, const Indice& b){
              return a.key < b.key;
        });
        
        cout << "| Datos Almacenados Correctamente |" << endl;
}

int busquedaBinariaIndice(const vector<Indice>& indice, int key){ 
        int left = 0, right = indice.size()-1;
        while(left <= right){
             int mid = left + (right-left)/2;
             if(indice[mid].key == key)
                     return mid;
               else if (indice[mid].key < key)
                      left = mid + 1;
               else 
                    right = mid - 1;                  
        }      
        return -1; 
}
     
void busquedaRegistro(const vector<Registro>& registro, const vector<Indice> indice, int key){
            int pos = busquedaBinariaIndice(indice, key);
            
            if(pos != -1){
                   int posicionRegistro = indice[pos].pos;
                   cout << "Datos del Registro encontrado:" << endl;
                   cout << " ID: " << registro[posicionRegistro].key << endl;
                   cout << " Data: " << registro[posicionRegistro].data << endl;  
            }else{
                   cout << "Registro No Existente" << endl;
            }   
}

void mostrarRegistros(const vector<Registro>& registro){
     cout << "---- Registros Almacenados ------ "<< endl;
     for(const auto& reg: registro){
               cout << "ID: " << reg.key << " || " << "Data: " << reg.data << endl;
               
     }
}

int main(){
    
    int opcion;
    int idBuscado;
    vector<Registro> registro;
    vector<Indice> indice;
    crearIndice(registro, indice);
    
    do{
       cout << "-------- Bienvenido ---------" << endl;
       cout << "1. Agregar un Registro " << endl;
       cout << "2. Buscar un Registro " << endl;
       cout << "3. Mostrar Todos los Registros " << endl;
       cout << "4. Salir " << endl;
       cout << "Opcion: ";
       
       opcion = leerNumero();
       
       switch(opcion){
             case 1:
                  agregarRegistro(registro,indice);
                  break;
             case 2:
                  cout << "Ingrese el ID (Llave) del Registro que desea buscar: ";
                  idBuscado = leerNumero();
                  busquedaRegistro(registro, indice, idBuscado);
                  break;
             case 3:
                  mostrarRegistros(registro);
                  break;
             case 4:
                  cout << "Saliendo..." << endl;
                  break;
             default: 
                  cout << "Por favor, Ingrese una opcion valida " << endl;
       }
        
    } while(opcion != 4);
    
    return 0;
}
