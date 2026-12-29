#include <iostream>
#include <vector>

using namespace std;

#define int long long

const int INF = 1e18;

int gcd(int a, int b){
  if (b == 0) return a;

  return gcd(b, a%b);
}

int lcm(int a, int b){
  return (a / gcd(a,b)) * b;
}

int N, K, m, M;
vector<int> coins;

void backTracking(int pos, int MCM, int count){
  if (MCM > M || m == N || count > 4) return;

  if (count == 4){
    int aux = (int)(K / MCM) * MCM;

    if (aux > m && aux <= K){
      m = aux;
    }
    aux += MCM;
    if (aux < M && aux >= K){
      M = aux;
    }

    return;
  }

  for (int i=pos+1; i<N; ++i){
    backTracking(i, lcm(MCM, coins[i]), count + 1);
  }
}

bool solve(){
  cin >> K >> N; 
  if (!cin) return false;

  m=0; M=INF;
  coins = vector<int>(N);
  for (int & x : coins) cin >> x;

  backTracking(-1, 1, 0);
  if (m == K) M = m;

  cout << m << ' ' << M << '\n';
  return true;
}

signed main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  while(solve());
  return 0;
}