#include <iostream>
#include <stdio.h>

using namespace std;

int main (){
    
    int size;
    cout << "Ingrese el tamaño del arreglo: " << endl;
    cin >> size;

    int *arreglo = new int[size];
    for (int i = 0; i < size; i++){
        cout << "ingrese el valor para el arreglo No." << i << endl;
        cin >> arreglo[i];
    }

    int suma = 0;
    float prom;
    
    for (int i = 0; i < size; i++){ 
        cout << "El valor No." << i << " es: " << arreglo[i] << endl; 
    }

    for (int i = 0; i < size; i++){ 
 
        suma += arreglo[i];     
        prom = static_cast<float>(suma) / (i + 1); 
    }

    cout << "La suma es: " << suma << endl;
    cout << "El promedio es: " << prom << endl;

    delete[] arreglo; 
    arreglo = nullptr; 

    return 0;
}
