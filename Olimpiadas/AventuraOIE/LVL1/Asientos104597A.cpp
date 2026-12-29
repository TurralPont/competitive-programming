#include <iostream>
 
using namespace std;
 
void solve(){
  int F, C, N; cin >> F >> C >> N;
 
  if (C == 1){
    cout << "AMBOS\n";
    return;
  }
 
  if (N % C == 0){
    cout << (N / C % 2 == 0 ? "VENTANA\n" : "PASILLO\n");
  } else if ((N-1) % C == 0){
    cout << ((N-1) / C % 2 == 0 ? "VENTANA\n" : "PASILLO\n");
  } else {
    cout << ":(\n";
  }
}
 
int main(){
  int T; cin >> T;
  while(T--) solve();
  return 0;
}