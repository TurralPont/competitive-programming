#include <iostream>
#include <vector>
#include <algorithm>
#include <set>
#include <map>
#include <string>
#include <unordered_map>

using namespace std;

bool comp(const set<string> &a, const set<string> &b) {
  if (a.size() != b.size()) return a.size() > b.size();
  return lexicographical_compare(a.begin(), a.end(), b.begin(), b.end());
}

void BronKerbosch(set<int> &P, set<int> &R, set<int> &X, vector<vector<bool>> &Grafo, vector<set<string>> &cliques, int K, vector<string> &nombre) {
  if (P.empty() && X.empty()) {
    if (R.size() >= K) {
      set<string> clique;
      for (int u : R) clique.insert(nombre[u]);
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

    BronKerbosch(nP, nR, nX, Grafo, cliques, K, nombre);

    P.erase(v);
    X.insert(v);
  }
}

void solve() {
  int N, M, K;
  cin >> N >> M >> K;
  
  vector<vector<bool>> Grafo(N, vector<bool>(N, false));
  vector<string> nombre(N);
  unordered_map<string, int> idPersona;

  int PERSONA = 0;
  for (int i = 0; i < M; ++i) {
    string u, v;
    cin >> u >> v;

    if (!idPersona.count(u)) idPersona[u] = PERSONA, nombre[PERSONA++] = u;
    if (!idPersona.count(v)) idPersona[v] = PERSONA, nombre[PERSONA++] = v;

    int idU = idPersona[u], idV = idPersona[v];
    Grafo[idU][idV] = Grafo[idV][idU] = true;
  }

  vector<set<string>> cliques;
  set<int> P, R, X;
  for (int i = 0; i < N; ++i) P.insert(i);

  BronKerbosch(P, R, X, Grafo, cliques, K, nombre);

  sort(cliques.begin(), cliques.end(), comp);

  for (const auto &clique : cliques) {
    bool first = true;
    for (const auto &name : clique) {
      if (!first) cout << " ";
      cout << name;
      first = false;
    }
    cout << "\n";
  }
}

int main() {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);
  solve();
  return 0;
}
