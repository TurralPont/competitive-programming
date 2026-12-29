#include <iostream>
#include <string>

using namespace std;

bool isPrime(int n){
  if (n <= 1) return false;
  if (n%2 == 0) return true;

  for (int i = 3; i*i <= n; ++i){
    if (n % i == 0) return false;
  }

  return true;
}

void solve(){
  string str; cin >> str;

  int N = 0;
  for (char c : str) N += c;

  for (int i=N-1; i>1; --i){
    if (isPrime(i)){
      cout << i << '\n';
      return;
    }
  }
}

int main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  int T; cin >> T;
  while(T--) solve();
  return 0;
}