#include <iostream>

using namespace std;

const int TOTAL_VAL = 1*3 + 2*3;

int getValue(char c){
  if (c == '?'){
    return 0;
  } else {
    return c - 'A';
  }
}

void solve(){
  int sum = 0;
  for (int i=0; i<9; ++i){
    char c; cin >> c;
    sum += getValue(c);
  }

  cout << (char)(TOTAL_VAL - sum + 'A') << '\n';
}

int main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  int T; cin >> T;
  while(T--) solve();
  return 0;
}