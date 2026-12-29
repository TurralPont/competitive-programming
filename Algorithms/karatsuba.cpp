#include <iostream>
#include <vector>
#include <cmath>

using namespace std; // should use vector<int> for stroing individual digits

#define ll long long

int log10ceil(ll x)
{
  int n = 0;
  while (x >= 1)
  {
    x /= 10;
    n++;
  }
  return n;
}

ll multiplicate(ll x, ll y, ll n)
{
  if (n == 1)
  {
    return x * y;
  }
  else
  {
    int len = (n + 1) / 2;
    ll a = x * pow(10, -len),
       b = x - a * pow(10, len),
       c = y * pow(10, -len),
       d = y - c * pow(10, len),
       p = a + b, q = c + d,
       ac = multiplicate(a, c, len),
       bd = multiplicate(b, d, len),
       pq = multiplicate(p, q, len),
       adbc = pq - ac - bd;
    return pow(10, len * 2) * ac + pow(10, len) * adbc + bd;
  }
}
// 14,74
int main()
{
  int a, b; cin >> a >> b;
  cout << multiplicate(a, b, max(log10ceil(a), log10ceil(b))) << endl;
  return 0;
}
