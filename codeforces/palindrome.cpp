#include <iostream>

using namespace std;

const char vocals[5] = {'a','e','i','o','u'};

void solve(){
  int N; cin >> N;
  int cadaUno = N/5;
  int res = N%5;
  for (int i=0; i<5; ++i){
    for (int j=0; j<cadaUno + (i<res); j++) cout << vocals[i];
  }
  cout << '\n';
}

int main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  int T; cin >> T;
  while(T--) solve();
}