#include <iostream>
#include <vector>
#include <algorithm>
#include <map>
#include <string>

using namespace std;

const int INF = 1e9;

void solve(){
  int N, Q; cin >> N >> Q;

  map<string, int> id;
  id["BG"] = 0;
  id["BR"] = 1;
  id["BY"] = 2;
  id["GR"] = 3;
  id["GY"] = 4;
  id["RY"] = 5;

  vector<string> portals(N+1);
  for (int i=0; i<N; ++i){
    string s; cin >> s;
    portals[i+1] = s;
  }

  vector<vector<int> > izq(N+1), dcha(N+2);
  izq[0] = dcha[N+1] = vector<int>(6, -1);
  for (int i=1; i<=N; ++i){
    vector<int> act = izq[i-1];
    act[id[portals[i]]]=i;

    izq[i] = act;
  }
  for (int i=N; i>=1; --i){
    vector<int> act = dcha[i+1];
    act[id[portals[i]]]=i;

    dcha[i] = act;
  }

  while (Q--){
    int u, v; cin >> u >> v;
    if (u > v) swap(u,v);

    int mn = INF;
    for (int a=0; a<2; ++a){
      for (int b=0; b<2; ++b){
        string s = portals[u];
        s[a] = portals[v][b];
        sort(s.begin(), s.end());

        int l = izq[u][id[s]];
        int r = dcha[u][id[s]];

        int op1=INF, op2=INF;
        if (l != -1){
          op1 = abs(u - l) + abs(v - l);
        } 
        if (r != -1){
          op2 = abs(u - r) + abs(v - r);
        }
        mn = min(mn, min(op1, op2));
      }
    }

    cout << (mn >= INF ? -1 : mn) << '\n';
  }
}

int main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  int T; cin >> T;
  while (T--) solve();
  return 0;
}