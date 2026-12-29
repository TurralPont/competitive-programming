#include <iostream>
#include <vector>

using namespace std;

int log2_floor(int n){
  return 31 - __builtin_clz(n);
}

int log2_ceil(int n){
  return log2_floor(n) + (__builtin_popcount(n) != 1);
}

int dfs1(int x, int p, int & K, vector<int> & G, vector<int> & loopSize, vector<int> & disc, vector<int> & visited, vector<int> & ixLoop){
  if (visited[x] == 1) return -1;

  if (visited[x] == -1){
    int d = disc[p] - disc[x] + 1;
    loopSize[x] = d;
    ixLoop[x] = 0;

    return (p != x ? d : -1);
  }
  visited[x] = -1;

  disc[x] = K; ++K;

  int res = dfs1(G[x], x, K, G, loopSize, disc, visited, ixLoop);
  if (loopSize[x] == -1){
    loopSize[x] = res;
    if (res != -1) ixLoop[x] = ixLoop[G[x]]+1;
  } else {
    res = -1;
  }

  visited[x] = 1;
  return res;
}

int dfs2(int x, vector<int> & G, vector<int> & distToLoop, vector<int> & loopSize){
  if (loopSize[x] != -1) return 0;

  if (distToLoop[x] != -1){
    return distToLoop[x];
  }

  int res = dfs2(G[x], G, distToLoop, loopSize) + 1;

  return distToLoop[x] = res;
}

int getKth(int x, int k, vector<vector<int> > & p){
  while (k > 0){
    int lgk = log2_floor(k);
    
    k -= (1 << lgk);
    x = p[x][lgk];
  }
  return x;
}

void solve(){
  int N, Q; cin >> N >> Q;

  int lg2_N = log2_ceil(N);
  vector<vector<int> > p(N+1, vector<int>(lg2_N+1, -1));

  vector<int> G(N+1);
  for (int i=1; i<=N; ++i){
    int x; cin >> x;
    p[i][0] = x;
    G[i] = x;
  }
  
  for (int k=1; k<=lg2_N; ++k){
    for (int i=1; i<=N; ++i){
      p[i][k] = p[p[i][k-1]][k-1];
    }
  }

  vector<int> loopSize(N+1, -1), disc(N+1, -1), visited(N+1, 0), loopIx(N+1, -1);
  int id = 0;
  for (int i=1; i<=N; ++i){
    dfs1(i, -1, id, G, loopSize, disc, visited, loopIx);
  }
  
  vector<int> distToLoop(N+1, -1);
  for (int i=1; i<=N; ++i){
    dfs2(i, G, distToLoop, loopSize);
  }

  while (Q--){
    int a, b; cin >> a >> b;

    bool loopA = loopSize[a] > 0, loopB = loopSize[b] > 0;
    if (loopA && !loopB){
      cout << "-1\n";
      continue;
    }

    if (!loopA && !loopB){
      if (distToLoop[a] < distToLoop[b]){
        cout << "-1\n";
        continue;
      }

      int d = distToLoop[a] - distToLoop[b];

      cout << (getKth(a, d, p) == b ? d : -1) << '\n';
      continue;
    }

    int d=0;

    if (!loopA){
      d = distToLoop[a];
      a = getKth(a, d, p);
    }

    if (loopSize[a] != loopSize[b]){
      cout << "-1\n";
      continue;
    }

    int sz = loopSize[a];
    int dLoop = (loopIx[a] - loopIx[b] + sz) % sz; 

    cout << (getKth(a, dLoop, p) == b ? d+dLoop : -1) << '\n';
  }
}

int main(){
  ios::sync_with_stdio(false);
  cin.tie(NULL);

  solve();
  return 0;
}