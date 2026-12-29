#include <iostream>
#include <vector>

using namespace std;

struct Vec {
  int x, y;

  Vec(int _x = 0, int _y = 0) : x(_x), y(_y) {}

};

Vec operator-(Vec a, Vec b){
  return Vec(a.x - b.x, a.y - b.y);
}

int operator^(Vec a, Vec b){ // cross product
  return a.x * b.y - a.y * b.x;
}

int sign(int n){
  if (n > 0) return +1;
  if (n < 0) return -1;
  return 0;
}

const int IZQ = 1, DCHA = -1;

int dir(Vec a, Vec b){
  return sign(a ^ b);
}

int dir(Vec a, Vec b, Vec c){
  return dir(b-a, b-c);
}

const Vec center = Vec(0,0);

bool solve(){
  int N, M; cin >> N >> M;
  if (N==0 && M == 0) return false;

  vector<Vec> mejillones(N);
  for (int i=0; i<N; ++i){
    int x, y; cin >> x >> y;
    mejillones[i] = Vec(x,y);
  }
  vector<Vec> gambas(M);
  for (int i=0; i<M; ++i){
    int x, y; cin >> x >> y;
    gambas[i] = Vec(x,y);
  }

  if (N % 2 != 0 || M % 2 != 0) {
    cout << "NO\n";
    return true;
  }

  for (int i=0; i<N; ++i){
    Vec act = mejillones[i];

    int izq = 0, dcha = 0;
    for (int j=0; j<N; ++j){
      if (j==i) continue;

      Vec sec = mejillones[j];
      if (dir(act, center, sec) == IZQ){
        ++izq;
      } else {
        ++dcha;
      }
    }
    if (abs(izq - dcha) > 1) continue; // el actual es comodin

    izq = 0; dcha = 0;
    for (int j=0; j<M; ++j){
      Vec sec = gambas[j];
      if (dir(act, center, sec) == IZQ){
        ++izq;
      } else {
        ++dcha;
      }
    }
    if (izq == dcha){
      cout << "SI\n";
      return true;
    }
  }

  for (int i=0; i<M; ++i){
    Vec act = gambas[i];

    int izq = 0, dcha = 0;
    for (int j=0; j<M; ++j){
      if (j==i) continue;

      Vec sec = gambas[j];
      if (dir(act, center, sec) == IZQ){
        ++izq;
      } else {
        ++dcha;
      }
    }
    if (abs(izq - dcha) > 1) continue; // el actual es comodin

    izq = 0; dcha = 0;
    for (int j=0; j<N; ++j){
      Vec sec = mejillones[j];
      if (dir(act, center, sec) == IZQ){
        ++izq;
      } else {
        ++dcha;
      }
    }
    if (izq == dcha){
      cout << "SI\n";
      return true;
    }
  }

  cout << "NO\n";
  return true;
}

int main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  while(solve());
  return 0;
}