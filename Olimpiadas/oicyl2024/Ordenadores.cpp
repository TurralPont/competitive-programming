#include <iostream>
#include <string>
#include <queue>

using namespace std;

int main(){
  int dia; cin >> dia;
  int T; cin >> T;
  cout << "ACTUALIZAR\n";
  queue<string> retirar;

  while(T--){
    string num, aux;
    int anyo;
    cin >> num >> aux >> anyo >> aux >> aux >> aux >> aux;

    if (dia - anyo < 3){
      cout << num << '\n';
    } else {
      retirar.push(num);
    }
  }
  cout << "RETIRAR\n";
  while(!retirar.empty()){
    cout << retirar.front() << '\n';
    retirar.pop();
  }
}