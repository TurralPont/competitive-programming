#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

#define pi pair<int,int>
#define pii pair<pi, int>

bool isPossible(int lvl, int final, vector<pii> & ascensores){
  int maxima = 0;
  for (int i=0; i<ascensores.size(); ++i){
    if (ascensores[i].first.first <= maxima){
      if (ascensores[i].second <= lvl)
        maxima = max(maxima, ascensores[i].first.second);
    } else {
      break;
    }
  }

  return maxima == final;
}

bool solve(){
  int N; cin >> N;
  if (!cin) return false;

  int maxPlanta=-1;
  int maxLvl=0;

  vector<pii> ascensores(N);
  for (int i=0; i<N; ++i){
    int a, b, n; cin >> a >> b >> n;
    ascensores[i] = pii(pi(a,b), n);
    maxPlanta=max(maxPlanta, b);
    maxLvl=max(maxLvl, n);
  }
  sort(ascensores.begin(), ascensores.end());
  
  int l = 0, r = maxLvl;
  int mid;
  while(l+1 < r){
    mid = (l+r) / 2;

    if (isPossible(mid, maxPlanta, ascensores)){
      r = mid;
    } else {
      l = mid;
    }
  } 

  cout << r << '\n';
  return true;
}

int main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  while(solve());
  return 0;
}