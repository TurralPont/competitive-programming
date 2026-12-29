#include <iostream>
#include <string> 

using namespace std; // los apuntes son para un amigo aprendiendo 

int main(){
  string clave; getline(cin, clave);

  string mensaje; getline(cin, mensaje); // se lee la linea
  int ixClave=0, laps=0; // ixClave --> index de la clave; laps --> vueltas a la clave, que hay que sumar
  while(cin){ // mientras haya entrada
    for (int i=0; i<mensaje.size(); ++i){
      cout << (mensaje[i] ^ ((clave[ixClave]+laps) % 256)) << ' '; // se hace el XOR con la clave, mas laps y por si se pasa del limite

      ixClave++;
      if (ixClave == clave.size()){ // si da la vuelta se reinicia
        laps++;
        ixClave=0;
      }
    }
    cout << '\n';
    getline(cin, mensaje); // se lee otra linea
  } 

  return 0;
}