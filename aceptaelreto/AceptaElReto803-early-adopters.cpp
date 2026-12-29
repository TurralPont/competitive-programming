  #include <iostream>
  #include <vector>

  using namespace std;

  int getHeight(int nodes){
    int res = 0;
    int aux = 1;

    while(aux <= nodes){
      ++res;
      aux <<= 1;
    }

    return res;
  }

  void tree(int l, int r, const int K){
    if (l > r){
      return;
    } else if (l == r){
      cout << ' ' << l;
      return;
    } else if (l + 1 == r){
      cout << ' ' << l << ' ' << r;
      return;
    }

    int m = (l+r) / 2;
    while(m > l && getHeight(r - m + 1) <= K-1) --m; // r - ((m-1) + 1) + 1 = r - m + 1

    cout << ' ' << m;
    tree(l, m-1, K-1); tree(m+1, r, K-1);
  }

  void treeFirst(int l, int r, const int K){
    if (l > r){
      return;
    } else if (l == r){
      cout << l;
      return;
    } else if (l + 1 == r){
      cout << l << ' ' << r;
      return;
    }

    int m = (l+r) / 2;
    while(m > l && getHeight(r - m + 1) <= K-1) --m; // r - ((m-1) + 1) + 1 = r - m + 1

    cout << m;
    tree(l, m-1, K-1); tree(m+1, r, K-1);
  }

  void solve(){
    int N, K; cin >> N >> K;

    if (getHeight(N) > K){
      cout << "IMPOSIBLE\n";
      return;
    }

    treeFirst(1, N, K);
    cout << '\n';
  }

  signed main(){
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    int T; cin >> T;
    while(T--) solve();
    return 0;
  }