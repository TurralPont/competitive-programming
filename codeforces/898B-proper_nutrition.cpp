#include <iostream>

using namespace std;

#define int long long

// Identidad de Bézout -> ax + by = gcd(a,b). a, b ∈ Z

int euclides_extendido(int a, int b, int &x, int &y) {
  if (b == 0) {
    x = 1;
    y = 0;
    return a;
  }

  int x1, y1;
  int d = euclides_extendido(b, a % b, x1, y1);
  x = y1;
  y = x1 - (a / b) * y1;

  return d;
}

int ceil_div(int a, int b) {
  if (b < 0) b = -b, a = -a;
  if (a >= 0) return (a + b - 1) / b;
  else return a / b;
}

int floor_div(int a, int b) {
  if (b < 0) b = -b, a = -a;
  if (a >= 0) return a / b;
  else return (a - b + 1) / b;
}

void solve() {
  int N, A, B;
  cin >> N >> A >> B;

  int x, y;
  int d = euclides_extendido(A, B, x, y);

  if (N % d != 0) {
    cout << "NO\n";
    return;
  }

  x *= N / d; // escalamos la ecuacion
  y *= N / d;

  /*
  d = gcd(a,b)

  x = x' + k * b/d
  y = y' - k * a/d 

  x, y >= 0 => x' + k * b/d, y' - k * a/d >= 0
  -x' * d/b <= k <= y' * d/a
  */

  int k1 = ceil_div(-x, B / d);
  int k2 = floor_div(y, A / d);

  if (k1 > k2) {
    cout << "NO\n";
    return;
  }

  int k = k1;

  int X = x + k * (B / d);
  int Y = y - k * (A / d);

  if (X < 0 || Y < 0) {
    cout << "NO\n";
    return;
  }

  cout << "YES\n";
  cout << X << " " << Y << "\n";
}

signed main() {
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  solve();
  return 0;
}
