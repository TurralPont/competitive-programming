#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

#define pi pair<int,int>

struct fenwick_tree {
    int N;
    vector<int> BIT;
    
    fenwick_tree(int sz, int val) : N(sz) {
        BIT.assign(N+1, 0);
        for (int i=1; i<=N; ++i){
            BIT[i] += val;

            int j = (i | (i+1));
            if (j <= N){
                BIT[j] += BIT[i];
            }
        }
    }

    void update(int pos, int val){
        while (pos <= N){
            BIT[pos] += val;

            pos = (pos | (pos+1));
        }
    }

    int get(int pos){
        int res=0;
        while (pos >= 0){
            res += BIT[pos];
            pos = (pos & (pos+1))-1;
        }
        return res;
    }

    int get(int l, int r){
        return get(r) - get(l-1);
    }
};

int find(vector<int>& p, int v){ // UFDS
    return (p[v] == v ? v : p[v] = find(p, p[v]));
}

void solve(){ // greedy logic === i think it works, proof? no
    int M, X; cin >> M >> X;

    vector<pi> c(M);
    for (int i = 0; i < M; ++i) {
        cin >> c[i].first;
        c[i].second = i;
    }
    sort(c.begin(), c.end());

    vector<int> p(M), salary(M, X);
    for (int i = 0; i < M; ++i) p[i] = i;

    int res = 0;
    fenwick_tree Money(M, X);
    for (auto [x, ix] : c) {
        if (x > Money.get(ix)) continue;
        ++res;

        int j = find(p, ix); // leftmost index with some salary left
        while (j > 0 && x > 0) {
            int m = min(salary[j], x);

            salary[j] -= m;
            x -= m;
            Money.update(j, -m);

            if (salary[j] == 0) {
                p[j] = j-1;
                j = find(p, j-1);
            }
        }
    }

    cout << res << '\n';
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    int T; cin >> T;
    while (T--) solve();
    return 0;
}