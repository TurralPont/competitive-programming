#include <iostream>
#include <vector>
#include <string>
#include <queue>

using namespace std;

const int NUM_CHAR=26;

void solve(){
  int N; cin >> N;

  bool impossible=false;
  vector<vector<int> > Graph(NUM_CHAR);
  vector<int> inEdges(NUM_CHAR, 0);
  string prev; cin >> prev;
  for (int i=1; i<N; ++i){
    string act; cin >> act;

    bool eqPrefix=true;
    for (int i=0; i<min(prev.size(), act.size()); ++i){
      if (prev[i] != act[i]){
        int u = prev[i]-'a', v = act[i]-'a';

        Graph[u].push_back(v);
        inEdges[v]++;

        eqPrefix = false;
        break;
      }
    }

    if (prev.size() > act.size() && eqPrefix){
      impossible = true;
    }

    prev = act;
  }

  if (impossible){
    cout << "Impossible\n";
    return;
  } 

  queue<int> adyacentes;
  for (int i=0; i<NUM_CHAR; ++i){
    if (inEdges[i] == 0){
      adyacentes.push(i);
    }
  }

  vector<int> toposort;
  while (!adyacentes.empty()){
    int u = adyacentes.front(); adyacentes.pop();
    toposort.push_back(u);

    for (int v : Graph[u]){
      if (inEdges[v] == 0) continue;

      inEdges[v]--;
      if (inEdges[v] == 0){
        adyacentes.push(v);
      }
    }
  }

  if (toposort.size() != NUM_CHAR){
    cout << "Impossible\n";
    return;
  }

  for (int n : toposort) cout << (char)(n+'a');
  cout << '\n';
}

int main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  solve();
  return 0;
}