#include <iostream>
#include <fstream>
#include <string>
using namespace std;

//Declaramos las funciones
void crearProducto(const string& productos);
void listarProductos(const string& productos);
void buscarProducto(const string& productos, const string& codigoBuscado);
void editarProducto(const string& productos, const string& codigoBuscado, int precioNuevo);
void eliminarProducto(const string& productos, const string& codigoBuscado);

int main(){
    //Declaramos nuestras variables que nos servirán para pasar como parámetros en nuestras funciones
    string productos = "productos.txt";
    int opcion;
    string codigoBuscado; 
    int precioNuevo;
    
    do{
        //Definimos un menú simple que será manejado a través de una condición en un bucle
        cout << "-----------MENU---------\n";
        cout << "1. Agregar un Producto\n";
        cout << "2. Listar Todos los Productos\n";
        cout << "3. Buscar Producto por Codigo\n";
        cout << "4. Modificar precio de un producto\n";
        cout << "5. Eliminar un Producto\n";
        cout << "6. Salir\n";
        cin >> opcion;
        cin.ignore(); 
        //Definimos nuestras funciones en cada caso del switch
        switch (opcion){
            case 1: 
                crearProducto(productos);
                break;
            case 2:
                 listarProductos(productos);
                break;
            case 3:
                 cout << "Por favor, Ingrese el Codigo del Producto\n";
                 getline(cin, codigoBuscado);
                 buscarProducto(productos, codigoBuscado);          
                break;
            case 4:
                 cout << "Por favor, Ingrese el Codigo del Producto para Modificar su Precio\n";
                 getline(cin, codigoBuscado);
                 cout << "Por favor, Ingrese el Nuevo precio\n";
                 cin >> precioNuevo;
                 editarProducto(productos, codigoBuscado, precioNuevo);
                break;
            case 5:
                 cout << "Por favor, Ingrese el Codigo del Producto\n";
                 getline(cin, codigoBuscado);
                 eliminarProducto(productos, codigoBuscado);    
                break;
            case 6:
                cout << "Saliendo...\n";
                break;
            default:
                cout << "Por favor, seleccione una opción valida\n";
        }

    } while(opcion != 6); 
           
    return 0;
}
//Creamos nuestra primera función para crear producto, la cual necesitará de un parámetro (necesitamos el nombre del archivo txt)
void crearProducto(const string& productos){
     //Creamos nuestro archivo que almacenará todos nuestros productos, a su ves también creamos una variable para poder leerlo
    ofstream productoEscritura(productos.c_str(), ios::app);
    ifstream productoLectura(productos.c_str());
     
     //Manejamos el posible error en caso no se haya creado el archivo
    if (!productoLectura){
        cerr << "Ha ocurrido un error al abrir el archivo\n";
        return; 
    }
    
    if (!productoEscritura){
        cerr << "Ha ocurrido un error al abrir el archivo\n";
        return; 
    }
    
    //Definimos las variables que servirán para los campos de cada producto, también manejamos una para que almacene todos los datos 
    // y también una lógica para manejar el estado de los productos
    string codigoProducto;
    int precio;
    string nombreProducto;
    bool existe = false;
    string datos;
     
     // Ingresamos los valores en las variables, todavía no ha pasado al archivo
    cout << "Ingrese el codigo del Producto: ";
    getline(cin, codigoProducto);

    cout << "Ingrese el Nombre del Producto: ";
    getline(cin, nombreProducto);

    cout << "Ingrese el Precio del Producto: ";
    cin >> precio;
     
     //Iniciamos un bucle para leer el archivo y una variable para que almacene lo que encuentre)
    while(getline(productoLectura, datos)){
           //En esta primera parte se buscará el codigo que se ingresó anteriormente, en dado caso encuentre una coincidencia no lo ingresa
          if(datos.find("Codigo: " + codigoProducto) != string::npos){
               existe = true;
               cout << "Código Repetido, por favor ingresar otro\n";
          break;
    } 
}
    //En dado caso no haya coincidencias en el bloque anterior, se pasará ahora sí a ingresar los datos al archivo
    if (!existe){
       productoEscritura << "Codigo: " << codigoProducto << endl;
       productoEscritura << "Nombre Producto: " << nombreProducto << endl;
       productoEscritura << "Precio Producto: " << precio << endl; 
       productoEscritura << "----------------------" << endl;
       cout << "Producto agregado correctamente.\n";
    }

    productoEscritura.close();
    productoLectura.close();
  
}
// Creamos nuestra segunda funcion, también necesitará un parámetro para trabajar el txt
void listarProductos(const string& productos){
     //No editaremos en este caso, solo será lectura para mostrar los datos
         ifstream productoLectura(productos.c_str());
         //Manejamos el error
         if(!productoLectura){
            cerr << "No hay ningun registro en el archivo\n";
            return;                 
         }
         //Volvemos a crear una variable que almacenará todo lo que encuentre en el archivo
         string datos;
         cout << "-----------Productos-----------"<<endl;
         //Bucle para recorrer todo lo del archivo, después se muestran los datos encontrados a través de la variable datos
         while(getline(productoLectura,datos)){
              cout << datos <<endl;
         }
         
         productoLectura.close();
     }
     
     //Mismo caso que el anterior, creamos nuestra funcion, solo que esta vez necesitará de dos parámetros porque es una búsqueda específica
void buscarProducto(const string& productos, const string& codigoBuscado){
     //Abrimos nuestro archivo
     ifstream leerProducto(productos.c_str());
     
     
     //Manejamos el error
     if(!leerProducto){
         cerr << "Hubo un error al Abrir el Archivo\n";
          return;
      }
      
      string datos;
      bool existe = false;
      //Volvemos a crear un bucle para recorrer el archivo
      while(getline(leerProducto,datos)){
          if(datos.find("Codigo: " + codigoBuscado) != string::npos){
             existe = true;
             //Cuando encuentra la coincidencia del codigo, guardamos la primera iteración para que guarde el código
             cout << datos << endl;
             //Hacemos un for para leer cada linea necesaria
             for(int i = 0; i<2; i++){
                 getline(leerProducto, datos);
                 cout << datos<< endl;
               }       
          }
      }
      //Manejamos el error
      if(!existe){
       cerr << "El producto que esta buscando no existe\n";
       return;
      }
      
      leerProducto.close();
     }
     
     //Volvemos a crear otra funcion, ahora se necesitará de 3 parámetros, los mismo que antes pero ahora el campo que vamos a editar
void editarProducto (const string& productos, const string& codigoBuscado, int precioNuevo){
      //Esta vez necesitaremos de un archivo temporal para editar y tengamos la persistencia de datos, lo creamos y abrimos el que teníamos              
     ifstream leerProducto(productos.c_str());
     ofstream escribirTemporal("temp.txt");
    
    
    //Manejamos los errores
      if(!escribirTemporal){
          cerr << "Error al abrir el archivo\n";
          return;
      }
     
     if(!leerProducto){
      cerr << "Error al leer el archivo\n";
      return;
     }
     
     string datos;
     bool existe = false;
     //Realizamos el bucle para evaluar cada linea del archivo
     while(getline(leerProducto, datos)){
         // guardamos los datos en el archivo nuevo
         escribirTemporal << datos << endl;
         
         //A través de esta condición, se evaluará lo mismo, encontrar el código para sustituir valores
         if(datos.find("Codigo: " + codigoBuscado) != string::npos){
             existe = true;
             // guardamos el mismo  nombre 
            getline(leerProducto, datos);
            escribirTemporal << datos << endl;
            //Cambiamos el valor del producto
            getline(leerProducto, datos);
            escribirTemporal << "Precio Producto: " << precioNuevo << endl;
        }
     }
     
     escribirTemporal.close();
     leerProducto.close();
     
     //Evaluamos que se haya editado el producto, eso se verá a través de la variable existe, la cual solo cambia de estado cuando se encuntra)
     if(existe){
        //Como se copiaron los nuevos datos en el archivo, necesitamos eliminar el anterior y ponerle el mismo nombre al nuevo para que no haya conflicto con las demás funciones
        remove(productos.c_str());
        rename("temp.txt", productos.c_str());
         cout << "Producto editado correctamente\n";
         //En dado caso la variable nunca cambió de estado, solo se eliminará el archivo temporal
    } else {
        remove("temp.txt");
        cout << "Producto no encontrado\n";
    }
}

//Volvemos a crear una función que necesitará de dos parámetros
void eliminarProducto (const string& productos, const string& codigoBuscado){
     //Necesitamos crear otro archivo temporal que guardará los datos que no se van a borrar
      ofstream escribirTemporal("temp.txt");
      ifstream leerProducto(productos.c_str());
      //Evaluamos el posible error
      if(!leerProducto || !escribirTemporal){
        cerr << "Ha ocurrido un error al intentar abrir los archivos\n";
        return;
       }
      
      string datos;
      bool existe = false;
      //Asi mismo necesitamos de un último bucle para encontrar el que queremos eliminar, una vez encontrado se leerán las sigueintes líneas solo para omitirlas en el nuevo
      // Como es un bucle, cada vez que no lo encuentre pasará al else, el cual ingresará en el archivo nuevo los mismo datos que tengamos
      while(getline(leerProducto,datos)){
           if(datos.find("Codigo: " + codigoBuscado) != string::npos){
               existe = true;
               for(int i=0; i<3; i++){
                       getline(leerProducto,datos);
               }
           }  else {
                   escribirTemporal << datos << endl;
              }        
      }
      
      leerProducto.close();
      escribirTemporal.close();
      //Hacemos lo mismo, eliminamos el archivo que tiene los datos antiguos y al nuevo le ponemos el mismo nombre
      if(existe){
         remove(productos.c_str());
         rename("temp.txt", productos.c_str());
         cout << "Producto Eliminado\n";
           
      }else{
            remove("temp.txt");
            cout << "Producto No Encontrado\n";
      }
     }

     
    

     
