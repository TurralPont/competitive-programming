#include <iostream>
#include <cmath>
using namespace std;

int ask(int x){
  cout << '?' << x << endl << flush;
  int rp;
  cin >> rp;
  return rp;
}
// Si n (preguntado) es mayor que x (pensado), se imprime 0, si es menor o igual se imprime 1
int main(){
  int T;
  cin >> T;
  while (T--){
    int max, min, res, half, times = 0;
    cin >> max >> min;
    while (0 < max - min){
      half = (max + min) / 2 +1;
      if (ask(half)){
        min = half;
      } else {
        max = half-1;
      }
      times += 1;
    }
    cout << '!' << min << endl << times << endl;
  }
  return 0;
}