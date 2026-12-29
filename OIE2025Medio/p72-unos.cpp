#include <iostream>

using namespace std; 

bool solve(){
  int N; cin >> N;
  if (!cin) return false;

  if (N==1){
    cout << "1\n";
    return true;
  }

  int mt = 10 % N;
  int mod = 11%N;
  int ix = 2;
  while  (mod!=0){
    ix++;
    mod = (mod * mt + 1) % N;
  }

  cout << ix << '\n';
  return true;
}

int main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  while (solve());
  return 0;
}