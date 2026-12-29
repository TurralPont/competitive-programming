#include <iostream> 
#include <vector>
#include <string>

using namespace std;

#define int long long

struct RSQ2 {
  int N, M, K;
  vector<string> a;
  vector<vector<int> > sums;

  RSQ2(int _N, int _M, int _K, vector<string> snow) : N(_N), M(_M), K(_K) {
    a = snow;
    sums.assign(N, vector<int>(M));

    init();
  }

  void init(){
    sums[N-1][M-1] = a[N-1][M-1] - '0';

    for (int i=N-2; i>=0; --i){
      sums[i][M-1] = sums[i+1][M-1] + a[i][M-1] - '0';
    }
    for (int i=M-2; i>=0; --i){
      sums[N-1][i] = sums[N-1][i+1] + a[N-1][i] - '0';
    }

    for (int i=N-2; i>=0; --i){
      for (int j=M-2; j>=0; --j){
        sums[i][j] = sums[i+1][j] + sums[i][j+1] - sums[i+1][j+1] + a[i][j] - '0';
      }
    }
  }

  int get(int i, int j){
    return sums[i][j] - (i+K < N ? sums[i+K][j] : 0) - (j+K < M ? sums[i][j+K] : 0) +(i+K < N && j+K < M ? sums[i+K][j+K] : 0);
  }
};

int gcd(int a, int b){
  if (b == 0) return a;

  return gcd(b, a%b);
}

void solve(){
  int N, M, K; cin >> N >> M >> K;
 
  vector<vector<int> > a(N, vector<int>(M));
  for (int i=0; i<N; ++i){
    for (int j=0; j<M; ++j){
      cin >> a[i][j];
    }
  }

  vector<string> snow(N);
  for (string & str : snow) cin >> str;

  int A=0, B=0;
  for (int i=0; i<N; ++i){
    for (int j=0; j<M; ++j){
      if (snow[i][j] == '0'){
        A += a[i][j];
      } else {
        B += a[i][j];
      }
    }
  }

  if (A == B){
    cout << "YES\n";
    return;
  }

  RSQ2 Sum(N, M, K, snow);

  int g=-1;
  for (int i=0; i+K <= N; ++i){
    for (int j=0; j+K <= M; ++j){
      int s = abs(K*K - 2*Sum.get(i,j));

      if (s != 0){
        if (g == -1){
          g = s;
        } else {
          g = gcd(g, s);
        }
      }
    }
  }

  if (g == -1){
    cout << "NO\n";
    return;
  }

  cout << (abs(A-B) % g == 0 ? "YES\n" : "NO\n");
}

signed main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  int T; cin >> T;
  while(T--) solve();
}