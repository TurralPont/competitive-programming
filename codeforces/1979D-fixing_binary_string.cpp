#include <iostream>
#include <vector>
#include <string>

using namespace std;

#define int long long

int sign(int n){
  return (n < 0 ? -1 : 1);
}

int rest(int n, int k){
  return (n > k ? n-k : n);
}

void solve(){
  int N, K; cin >> N >> K; 

  string s; cin >> s;

  vector<int> apps;
  int i=0; int m=1;
  while(i<N){
    int actual=1; char c = s[i];
    ++i;

    while(i < N && s[i] == c) ++i, ++actual;
    apps.push_back(actual * m);
    m *= -1;
  } 

  int M = apps.size();
  vector<int> newApps;
  int pVec=-1;
  for (int i=0; i<M; ++i){
    int mod = abs(apps[i]), m = sign(apps[i]); // module / multiplicator

    if (mod == K) continue;

    if (mod > 2*K){
      cout << "-1\n"; 
      return;
    }
    
    pVec = i;
    if (mod > K) newApps.push_back(K*m);
    for (int j=i+1; j<M; ++j){
      newApps.push_back(apps[j]);
    }
    
    if (sign(newApps.back()) == m){
      newApps.back() += rest(mod, K)*m;
    } else {
      newApps.push_back(rest(mod, K)*m);
    }

    for (int j=i-1; j>=0; --j){
      newApps.push_back(apps[j]);
    }

    break;
  }

  if (pVec == -1){
    cout << N << '\n';
    return;
  }

  for (int i=0; i<newApps.size(); ++i){
    if (abs(newApps[i]) != K || (i > 0 && sign(newApps[i-1]) == sign(newApps[i]))){
      cout << "-1\n"; 
      return;
    }
  }

  int p=0;
  for (int i=0; i<pVec; ++i){
    p += abs(apps[i]);
  }
  p += rest(abs(apps[pVec]), K);

  cout << p << '\n';
}

signed main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  int T; cin >> T;
  while (T--) solve();
  return 0;
}