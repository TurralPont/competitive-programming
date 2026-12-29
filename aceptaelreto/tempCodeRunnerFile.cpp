#include <iostream>
#include <vector>
#include <algorithm>
#include <cmath>

using namespace std;

#define int long long

const int IZQ = -1, DCHA = +1;

struct Vec {
  int x, y;

  Vec(int _x = 0, int _y = 0) : x(_x), y(_y) {};
};

Vec operator+(Vec a, Vec b){
  return Vec(a.x + b.x, a.y + b.y);
}

Vec operator-(Vec a, Vec b){
  return Vec(a.x - b.x, a.y - b.y);
}

int operator^(Vec a, Vec b){
  return a.x * b.y - a.y * b.x;
}

int norm2(Vec a){
  return a.x * a.x + a.y * a.y;
}

int sign(int num){
  return (num > 0 ? 1 : (num < 0 ? -1 : 0));
}

int orient(Vec a, Vec b){
  return sign(a ^ b);
}

int orient(Vec a, Vec b, Vec c){
  return orient(b - a, c - a);
}

bool left(Vec a, Vec b, Vec c){
  return orient(a, b, c) == IZQ;
} // giro antihorario: A->B->C

bool right(Vec a, Vec b, Vec c){
  return orient(a, b, c) == DCHA;
} // giro horario: A->B->C

Vec p0;
bool comp(Vec a, Vec b){ // cuando a va antes que b?
  int res = orient(p0, a, b);
  if (res == 0){
    return norm2(a - p0) < norm2(b - p0);
  }
  return res == DCHA;
}

bool solve(){
  int N; cin >> N;
  if (N == 0) return false;

  vector<Vec> points(N);
  for (int i = 0; i < N; ++i){
    int x, y; cin >> x >> y;
    points[i] = Vec(x, y);
  }

  p0 = points[0];
  for (Vec v : points){
    if (v.y < p0.y || (v.y == p0.y && v.x < p0.x)){
      p0 = v;
    }
  }

  sort(points.begin(), points.end(), comp);

  int last = N - 1;
  while (last > 0 && orient(p0, points[last - 1], points[last]) == 0){
    --last;
  }
  reverse(points.begin() + last, points.end());

  vector<Vec> cH;
  for (Vec p : points){
    while (cH.size() >= 2 && right(cH[cH.size()-2], cH.back(), p)){
      cH.pop_back();
    }
    cH.push_back(p);
  }

  int sum = 0;
  int M = cH.size();
  for (int i = 0; i < M; ++i){
    sum += cH[i].x * cH[(i+1)%M].y;
    sum -= cH[i].y * cH[(i+1)%M].x;
  }

  sum = abs(sum);
  cout << sum / 2 << (sum % 2 == 0 ? "\n" : ".5\n");

  return true;
}

signed main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  while (solve());
  return 0;
}
