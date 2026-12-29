#include <iostream>
#include <vector>
#include <string>

using namespace std;

#define int long long

int ask(int n){
    cout << "? 1 1 " << n << endl;

    int res; cin >> res;
    return res;
}

int ask(int l, int r){
    cout << "? 1 " << r-l+1;
    for (int i=l; i<=r; ++i){
        cout << ' ' << i;
    }
    cout << endl;

    int res; cin >> res;
    return res;
}

void tog(int n){
    cout << "? 2 " << n << endl;
}

void answer(vector<int> & res, int N){
    cout << "!";
    for (int i=1; i<=N; ++i){
        cout << ' ' << res[i];
    }
    cout << endl;
}

void solveRT1(int N, int f1){
    vector<int> res(N+1);
    res[1] = f1;

    for (int i=2; i<=N; ++i){
        res[i] = ask(i) - f1;
    }

    answer(res, N);
}

int containsRoot(int l, int r){
    int k = r-l+1;

    int f0 = ask(l, r);
    tog(1);
    int f1 = ask(l,r);

    return abs(f0-f1) == 2*(k-1);
}

int getRoot(int l, int r){
    if (l == r) return l;

    int m = (l+r)/2;
    if (containsRoot(l, m)){
        return getRoot(l,m);
    } else {
        return getRoot(m+1, r);
    }
}

void solve(){
    int N; cin >> N;

    for (int i=0; i<N-1; ++i){
        int u,v; cin >> u >> v; // we dont care
    }

    int f1 = ask(1);
    if ((f1+2) % 2 == 1){
        solveRT1(N, f1);
        return;
    }

    if (N == 2){
        int f2 = ask(2);
        cout << "! " << f1-f2 << ' ' << f2 << endl;
        return;
    }

    int rt=getRoot(2, N);
    int f1r = ask(1), fr = ask(rt);
    
    vector<int> res(N+1);
    res[1] = f1r-fr; res[rt] = fr;
    for (int i=2; i<=N; ++i){
        if (i == rt) continue;

        res[i] = ask(i) - f1r;
    } 

    answer(res, N);
}

signed main(){
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    int T; cin >> T;
    while (T--) solve();
    return 0;
}