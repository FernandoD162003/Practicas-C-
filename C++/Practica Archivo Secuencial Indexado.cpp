#include <iostream>
#include <cstring>
#include <fstream>
#include <limits>
using namespace std;

struct Estudiante{       
           int id;
           char nombre[40];
           float promedio;
       };
       
struct Indice{          
              int id;
              int pos;
       };

int leerNumero(){
    int numero;
    while (true){
        cin >> numero;
        if (cin.fail()){
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Por favor, ingrese un numero valido: "<<endl;;
        } else {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return numero;
        }
    }
}

void agregarEstudiante(){
     Estudiante estudiante;
     Indice index;

     ofstream archivoEstudiante("estudiantes.dat", ios::app | ios::binary);
     ofstream indice("indice_est.dat", ios::app | ios::binary);
     
     if(!archivoEstudiante || !indice){
            cout << "Ha ocurrido un error al intentar abrir los archivos"<< endl;
            return;
     }
     
     cout << "Ingrese el Id del estudiante" << endl;
     estudiante.id = leerNumero();
     
     cout << "Ingrese el Nombre del estudiante" << endl;
     cin.getline(estudiante.nombre, 40);
     
     cout << "Ingrese el Promedio del estudiante" << endl;
     estudiante.promedio = leerNumero();
     
     archivoEstudiante.write(reinterpret_cast<char*>(&estudiante), sizeof(Estudiante));
     
     index.id = estudiante.id;
     archivoEstudiante.seekp(0, ios::end); 
     index.pos = (archivoEstudiante.tellp() / sizeof(Estudiante)) - 1;
     
     
     indice.write(reinterpret_cast<char*>(&index), sizeof (Indice));
     
     cout << "Estudiante guardado con exito" <<endl;
     
     archivoEstudiante.close();
     indice.close();
}


void buscarEstudiante(int buscarId){
          ifstream indice("indice_est.dat", ios::binary);
          ifstream archivoEstudiante("estudiantes.dat", ios::binary);
          
          
          if(!archivoEstudiante || !indice){
                cout << "Ha ocurrido un error al abrir los archivos"<<endl;                   
          }
          
          bool encontrado = false;
          Indice index;
          
          while(indice.read(reinterpret_cast<char*>(&index), sizeof(Indice))){
                if(index.id == buscarId){
                    Estudiante estudiante;
                    encontrado = true;
                    
                    archivoEstudiante.seekg(index.pos * sizeof(Estudiante),ios::beg);
                    archivoEstudiante.read(reinterpret_cast<char*>(&estudiante), sizeof(Estudiante));
                    
                   if (archivoEstudiante) {
                       cout << "Datos del estudiante encontrado: " << endl;
                       cout << "ID: " << estudiante.id << endl;
                       cout << "Nombre: " << estudiante.nombre << endl;
                       cout << "Promedio: " << estudiante.promedio << endl;
                  }else{
                       cout << "Error al leer los datos del estudiante" << endl;
                       }

            break;
        }
}
          
          if(!encontrado){
            cout << "Estudiante no encontrado" << endl;
          }
          
          archivoEstudiante.close();
          indice.close();
     }


int main(){
    
    int opcion;
    int idBuscado;
    
    do{
        cout << "------------------- Bienvenido --------------------"<< endl;
        cout << "1. Agregar Estudiante "<< endl;
        cout << "2. Buscar Estudiante por Id " << endl;
        cout << "3. Salir" << endl;
    
        opcion = leerNumero();
    
    
       switch(opcion){
              
              case 1:
                   agregarEstudiante();
                   break;
              case 2:
                   cout << "Ingrese el Id del estudiante: " <<endl;
                   idBuscado = leerNumero();
                   buscarEstudiante(idBuscado);   
                   break;
              }
    }while(opcion != 3);
    
       return 0;
}
