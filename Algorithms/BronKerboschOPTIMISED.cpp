#include <iostream>
#include <vector>
#include <algorithm>
#include <set>
#include <map>
#include <string>
#include <unordered_map>

using namespace std;

bool comp(vector<int> a, vector<int> b){
  return a.size() > b.size();
}

void BronKerbosch(set<int> &P, set<int> &R, set<int> &X, vector<vector<bool> > &Grafo, vector<vector<int> > &cliques, int K) {
  if (P.empty() && X.empty()) {
    if (R.size() >= K) {
      vector<int> clique;
      for (int u : R) clique.push_back(u);
      cliques.push_back(clique);
    }
    return;
  }

  int pivot = -1, maxDegree = -1;
  set<int> Px = P;
  Px.insert(X.begin(), X.end());
  for (int u : Px) {
    int degree = 0;
    for (int v : P) if (Grafo[u][v]) degree++;
    if (degree > maxDegree) {
      maxDegree = degree;
      pivot = u;
    }
  }

  set<int> candidates;
  for (int v : P) if (!Grafo[pivot][v]) candidates.insert(v);

  for (int v : candidates) {
    set<int> nR = R, nP, nX;
    nR.insert(v);
    for (int u : P) if (Grafo[v][u]) nP.insert(u);
    for (int u : X) if (Grafo[v][u]) nX.insert(u);

    BronKerbosch(nP, nR, nX, Grafo, cliques, K);

    P.erase(v);
    X.insert(v);
  }
}

void solve() {
  int N, M, K;
  cin >> N >> M >> K;
  
  vector<vector<bool> > Grafo(N, vector<bool>(N, false));

  for (int i = 0;; ++i) {
    int u, v;
    cin >> u >> v;
    if (u == 0 && v == 0) break;
    Grafo[u][v] = Grafo[v][u] = true;
  }

  vector<vector<int> > cliques;
  set<int> P, R, X;
  for (int i = 0; i < N; ++i) P.insert(i);

  BronKerbosch(P, R, X, Grafo, cliques, K);

  sort(cliques.begin(), cliques.end(), comp);

  for (vector<int> &clique : cliques) {
    for (const auto &name : clique) {
      cout << name << ' ';
    }
    cout << "\n";

    for (int i=0; i<clique.size(); ++i){ // comrpobamos que este bien (innecesario)
      for (int j=i+1; j<clique.size(); ++j){
        if (!Grafo[clique[i]][clique[j]]){
          cout << "ERROR\n";
          cout << "CLIQUE: " << clique[i] << ' ' << clique[j] << '\n';
        }
      }
    }
  }
}

int main() {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);
  solve();
  return 0;
}
