#include <iostream>

using namespace std;

int main(){
  int km, coste;
  long long total = 0;

  while(cin >> coste >> km){
    total += (coste / 100) *km;
  }

  cout << total * 170 << '\n';
  return 0;
}