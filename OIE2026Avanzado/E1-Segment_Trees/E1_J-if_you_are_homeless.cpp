#include <iostream>
#include <vector>

using namespace std; // saw the main idea of the solution

#define int long long
#define pi pair<int,int>

const int INF = 3e18;
const int MAX_A = 1e5+1;

int log2_ceil(int n){
  return 63  - __builtin_clzll(n) + (__builtin_popcountll(n) != 1);
}

inline int L(int node){
  return node * 2;
}
inline int R(int node){
  return node * 2 + 1;
}

struct segment_tree {
  int N, numEl;
  vector<int> stSum, stCount; // sum, count

  segment_tree(int n) : numEl(n){
    N = (1 << log2_ceil(numEl));

    stSum.assign(2*N, 0);
    stCount.assign(2*N, 0);
  }

  void update(int pos, bool add){
    int sign = (add ? +1 : -1);

    int val = pos*sign;

    pos += N;
    stSum[pos] += val;
    stCount[pos] += sign;

    for (int i=pos/2; i>=1; i/=2){
      stSum[i] = stSum[L(i)] + stSum[R(i)];
      stCount[i] = stCount[L(i)] + stCount[R(i)];
    }
  }

  int querySum(int node, int l, int r, int a, int b){
    if (b < l || r < a) return 0;

    if (a <= l && r <= b) {
      return stSum[node];
    }

    int m = (l+r)/2;
    int res=0;
    if (a <= m){
      res += querySum(L(node), l, m, a, b);
    } 
    if (b >= m+1){
      res += querySum(R(node), m+1, r, a, b);
    }

    return res;
  }

  int querySum(int a, int b){
    return querySum(1, 0, N-1, a, b);
  }

  int queryCount(int node, int l, int r, int a, int b){
    if (b < l || r < a) return 0;

    if (a <= l && r <= b) {
      return stCount[node];
    }

    int m = (l+r)/2;
    int res=0;
    if (a <= m){
      res += queryCount(L(node), l, m, a, b);
    } 
    if (b >= m+1){
      res += queryCount(R(node), m+1, r, a, b);
    }

    return res;
  }

  int queryCount(int a, int b){
    return queryCount(1, 0, N-1, a, b);
  }

  int walk(int node, int l, int r, int x){
    if (l==r){
      return l;
    }

    int m = (l+r)/2;
    if (stCount[L(node)] <= x){
      return walk(R(node), m+1, r, x - stCount[L(node)]);
    } else {
      return walk(L(node), l, m, x);
    }
  }

  int walk(int mid){ // hw/2
    return walk(1, 0, N-1, mid);
  }
};

void solve(){
  int N, M; cin >> N >> M;
  int H, W; cin >> H >> W;

  vector<vector<int> > a(N, vector<int>(M));
  for (int i=0; i<N; ++i){
    for (int j=0; j<M; ++j){
      cin >> a[i][j];
    }
  }

  segment_tree Seg(MAX_A+1);
  
  int mid = H*W/2;
  int res = INF;
   
  for (int i=0; i+H <= N; ++i){
    for (int j=0; j+W <= M; ++j){
      if (j == 0){
        for (int ni = i; ni < i+H; ++ni){
          for (int nj = j; nj < j+W; ++nj){
            Seg.update(a[ni][nj], true);
          }
        } 
      } else {
        for (int ni = i; ni < i+H; ++ni){
          Seg.update(a[ni][j-1], false);
          Seg.update(a[ni][j+W-1], true);
        }
      }

      int x = Seg.walk(mid);
      int cnt = Seg.queryCount(0, x);

      int actual = x*cnt - Seg.querySum(0, x) + Seg.querySum(x+1, MAX_A) - (H*W-cnt)*x;
      res = min(actual, res);
      
      if (j+W == M){
        for (int ni = i; ni < i+H; ++ni){
          for (int nj = j; nj < j+W; ++nj){
            Seg.update(a[ni][nj], false);
          }
        }
      }
    }
  }

  cout << res << '\n';
}

signed main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  solve();
  return 0;
}