#include <iostream>

using namespace std;

// It can only be 0, 1 or 2

void solve(){
  int N; cin >> N; 
  bool firstZeros=true;
  bool secondZeroProcess=false;
  bool secondZeroSucces = false;
  for (int i=0; i<N; ++i){
    int num; cin >> num;
    if (num > 0 && firstZeros) firstZeros = false;
    else if (num == 0 && !firstZeros){
      secondZeroProcess=true;
    } 

    if (num > 0 && secondZeroProcess) secondZeroSucces = true;
  }
  
  cout << (firstZeros ? "0\n" : (secondZeroSucces ? "2\n" : "1\n"));
}

int main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  int T; cin >> T;
  while(T--) solve();
}