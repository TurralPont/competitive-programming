#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

#define pi pair<int,int>

bool solve(){
  int N; cin >> N; 
  if (N==0) return false;

  vector<pi> movies(N);
  for (int i=0; i<N; ++i){
    int h, m, d; char aux;
    cin >> h >> aux >> m >> d;
    movies[i] = pi(h*60 + m, d);
  }
  sort(movies.begin(), movies.end());

  vector<int> dp(N+1, 0); // dp[i] --> maximo tiempo a partir de la i pelicula
  // dp[i] = min(dp[i+1], dp[ni] + d[i])
  for (int i=N-1; i>=0; --i){
    int notSeeing = dp[i+1];

    int nT = movies[i].first + movies[i].second + 10;
    int seeing= movies[i].second;
    for (int j=i+1; j<N; ++j){
      if (movies[j].first >= nT){
        seeing += dp[j];
        break;
      }
    }

    dp[i] = max(seeing, notSeeing);
  }

  cout << dp[0] << '\n';
  return true;
}

int main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  while(solve());
  return 0;
}