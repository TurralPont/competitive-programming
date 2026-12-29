#include <iostream>
#include <vector>

using namespace std;

bool solve(){
  int N; cin >> N;
  if (N==0) return false;

  vector<int> precios(N);
  for (int & x : precios) cin >> x;

  vector<int> dp(N, 0); // actual, dp[i] -> mejor serie con p[i] como previo
  for (int i=0; i<N; ++i){ 
    int maxSerie=0;
    for (int j=0; j<i; ++j){
      if (precios[j] < precios[i]) maxSerie = max(maxSerie, dp[j]);
    }

    dp[i] = max(maxSerie + 1, dp[i]);
  }

  int maxSerie=0;
  for (int n : dp){
    maxSerie = max(maxSerie, n);
  }
  
  cout << maxSerie << '\n';
  return true;
}


int main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  while(solve());
  return 0;
}