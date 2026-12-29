#include <iostream>
using namespace std;

#define int long long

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

int extended_gcd(int a, int b, int &x, int &y) {
  if (b == 0) {
    x = 1; y = 0;
    return a;
  }
  int x1, y1;
  int d = extended_gcd(b, a % b, x1, y1);
  x = y1;
  y = x1 - (a / b) * y1;
  return d;
}

bool hasSol(int n, int A, int B, int a, int b) {
  int x0, y0;
  int d = extended_gcd(a, b, x0, y0);

  if (n % d != 0) return false;

  x0 *= n / d;
  y0 *= n / d;

  int dx = b / d;
  int dy = a / d;

  int k1_low = ceil_div(-x0, dx);
  int k1_high = floor_div(A - x0, dx);
  int k2_low = ceil_div(y0 - B, dy);
  int k2_high = floor_div(y0, dy);

  int k_low = max(k1_low, k2_low);
  int k_high = min(k1_high, k2_high);

  return k_low <= k_high;
}

void solve() {
  int N, A, B, C;
  cin >> N >> A >> B >> C; 

  // N' = N-6z
  // 4x + 5y = N'
  // 4x = N' (mod 5) 
  // 4x = N - 6z (mod5) -> 4x = N-z (mod 5) -> disminuye de 1 en 1. Causa un ciclo cada 5 sumas a z
  // lcm(4,5) = 20 
  // miramos 20 y 20 para posibles combinaciones

  int maxZ = min(C, N/6);
  bool res = false;
  for (int z=0; z<=min(maxZ, (int)19) && !res; ++z){ 
    res = hasSol(N - 6*z, A, B, 4, 5);
  }
  for (int z = maxZ; z >= max(maxZ - 20,(int)0) && !res; --z){
    res = hasSol(N - 6*z, A, B, 4, 5);
  }

  cout << (res ? "SI\n" : "NO\n");
} 

signed main() {
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  int T; cin >> T;
  while (T--) solve();
  return 0;
}
