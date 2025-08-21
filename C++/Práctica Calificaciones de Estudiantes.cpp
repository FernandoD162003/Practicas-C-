#include <iostream>
using namespace std;

int main(){
    
    int cantEstudiantes;
    cout << "Ingrese la Cantidad de Estudiantes: " << endl;
    cin >> cantEstudiantes;
    
    float* calificaciones = new float[cantEstudiantes];
    
    cout << "Ahora, ingrese la calificaciones de los estudiantes: " << endl;
    
    for(int i = 0; i < cantEstudiantes; i++){
            cout << "Estudiante NO. " <<  i+1 << " :";
            cin >> calificaciones[i];
    }
    
    float notaMin = calificaciones[0];
    float notaMax = calificaciones [0];
    
    for(int i = 1; i < cantEstudiantes; i++){
            if(calificaciones[i] < notaMin){
              notaMin = calificaciones [i];
    }
            if(calificaciones[i] > notaMax){
              notaMax = calificaciones [i];
            }
    
    
    }
    
    cout << "Calificacion minima: " << notaMin << endl;
    cout << "Calificacion maxima: " << notaMax << endl;
    
    delete[] calificaciones;
    
    return 0;
    
    
}
