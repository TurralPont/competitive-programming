#include <iostream>
#include <vector>

using namespace std;

#define int long long

int ask(int x){
    cout << "? " << x << endl;

    int r; cin >> r;
    if (r == -1) exit(0);
    return r;
}

void say(vector<int> & index){
    cout << "! ";
    for (int i : index) cout << i << ' ';
    cout << endl;

    int r; cin >> r;
    if (r == -1) exit(0);
}

int tri(int n){
    return n*(n+1)/2;
}

void solve(int l, int r, int a, int b, vector<int> & res, int & K){
    if (K==0) return;

    if (l == r){
        res.push_back(l);
        --K;
        return;
    }

    int err = b-a;
    if (err <= 2*l){
        res.push_back(err);
        --K;
        return;
    } else if (2*err == r*(r+1) - (l-1)*l){
        for (int i=l; i<=r; ++i){
            res.push_back(i);
            --K;
        }
        return;
    }

    int m = (l+r)/2;
    int c = tri(m) - ask(m);

    if (a != c){
        solve(l, m, a, c, res, K);
    } 
    if (a+c != b){
        solve(m+1, r, c, b, res, K);
    }
}

void solve(){
    int N, K; cin >> N >> K;

    vector<int> res;
    int sum=0;
    for (int i=2; i<=N; i+=2){
        int r = ask(i);
        int err = tri(i)-r-sum;
        sum += err;

        if (err == i){
            res.push_back(i);
            --K;
        } else if (err == i-1){
            res.push_back(i-1);
            --K;
        } else if (err == 2*i-1){
            res.push_back(i);
            --K;
            res.push_back(i-1);
            --K;
        }
    }

    if (K){
        res.push_back(N);
    }

    say(res);
}

signed main(){
    //ios::sync_with_stdio(false);
    //cin.tie(NULL);

    int T; cin >> T;
    while (T--) solve();
    return 0;
}