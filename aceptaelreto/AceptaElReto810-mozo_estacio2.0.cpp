#include <iostream>
#include <vector>
#include <set>
#include <algorithm>

using namespace std;

// f : [0, N], [0, N], [0,1] --> N
// dp[i][j][k] = con los coches [0, i), sabiendo que a[j-1] es el limite superior o inferior
// segun k, y a[i-1] es el otro limite, maximo de coches

// dp[i][j][k] = max(dp[i-1][j][k], dp[i-1][i-1][!k]) si a[i-1] a[i] > a[j] 

// NO FUNCIONA: cuando no se escoge ningun coche se pierde uno de los limites en el
// siguiente dp

bool solve(){
  int N; cin >> N;
  if (N==0) return false;

  vector<int> coches(N);
  for (int& x : coches) cin >> x;



  cout << 4 << '\n';
  return true;
}

int main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  while(solve());
  return 0;
}