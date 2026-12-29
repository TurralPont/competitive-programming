#include <iostream>
#include <vector>
#include <math.h>

using namespace std;

void setPower(int i, int val, vector<int> & cnt, vector<int> & nxt, int S, int N){
  int j = i + val;
  if (j >= N || j / S != i / S){
    nxt[i] = j;
    cnt[i] = 1;
  } else {
    nxt[i] = nxt[j];
    cnt[i] = cnt[j] + 1;
  }
}

void solve(){
  int N, Q; cin >> N >> Q;
  
  vector<int> a(N);
  for (int & x : a) cin >> x;
  
  // T(N) = N + Q * N / S + Q * S + SN = Q*sqrt(x) + N
  int S = sqrt(N)+1;
  vector<int> nxt(N), cnt(N);
  for (int i=N-1; i>=0; --i){
    setPower(i, a[i], cnt, nxt, S, N);
  }
  
  while (Q--){
    int t; cin >> t;
    
    if (t == 0){
      int pos, val; cin >> pos >> val;
      --pos;
      
      a[pos] = val;
      for (int i=pos; i >= pos - pos%S; --i){
        setPower(i, a[i], cnt, nxt, S, N);
      }
    } else if (t == 1){
      int pos; cin >> pos;
      --pos;
      
      int prevPos, res = 0;;
      
      while (pos < N){
        res += cnt[pos];
        prevPos = pos;
        pos = nxt[pos];
      }
      
      while (prevPos + a[prevPos] < N){
        prevPos += a[prevPos];
      }
      
      cout << prevPos+1 << ' ' << res << '\n';
    }
  }
}

int main() {
  ios::sync_with_stdio(false);
  cin.tie(NULL);
  
  solve();
  return 0;
}