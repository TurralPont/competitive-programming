#include <iostream>
#include <cmath>

using namespace std;

#define int long long

bool solve(){
  int N; cin >> N;
  if (!cin) return false;

  int sq = sqrt(N);
  cout << (sq * sq != N ? "APAGADA\n" : "ENCENDIDA\n");

  return true;
}

int main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  while(solve());
  return 0;
}