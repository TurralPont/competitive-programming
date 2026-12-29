// i didn't participate
#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

const int INF = 1e6;

struct Material
{
  int s, p, id;

  Material(int _S, int _P, int _id) : s(_S), p(_P), id(_id) {}
};

bool operator<(Material a, Material b){
  return a.s >= b.s;
}

vector<int> count(int N, vector<int> S, vector<int> P) {
  vector<int> C(N, -1);
  int T = N;
  vector<Material> materials(N, Material(0,0,0));
  for (int i=0; i<N; ++i){
    materials[i] = Material(S[i], P[i], i);
  }
  sort(materials.begin(), materials.end());

  Material min=materials[0], up = Material(min.s, INF+1, -1);
  for (int i=1; i<N; ++i){
    Material actual = materials[i];

    if (actual.p < min.p){
      up = min;
      min = actual;
    } else if (actual.p > up.p){
      --T;
      C[actual.id]++;
    } else {
      C[actual.id]++;
      C[min.id]++;
      --T;

      up = actual;
    }
  }
  for (int & x : C) x += T;

  return C;
}

int main() {
  ios_base::sync_with_stdio(false);

  int N;
  cin >> N;

  vector<int> S(N), P(N);
  for (int i = 0; i < N; i++) {
    cin >> S[i] >> P[i];
  }

  vector<int> C = count(N, S, P);
  for (int i = 0; i < N; i++) {
    cout << C[i] << " \n"[i+1==N];
  }

  return 0;
}
