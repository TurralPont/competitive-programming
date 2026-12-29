#include <iostream>
#include <vector>
#include <set>

using namespace std;

const int MAX_A = 2e5+67;

struct UDFS {
    int N;
    vector<int> p, cnt, mx;

    UDFS(vector<int> a, int sz) : N(sz), p(sz+1, 0), cnt(sz+1, 0), mx(sz+1, 0) {
        for (int x : a){
            p[x] = -1;
            mx[x]++;
            cnt[x]++;
        };
    }

    int find(int i){
        return (p[i] < 0 ? i : p[i] = find(p[i]));
    }

    void merge(int i, int j){
        int x = find(i), y = find(j);
        if (x == y) return;

        if (p[x] < p[y]) swap(x, y);

        mx[y] = max(mx[x], mx[y]);
        cnt[y] += cnt[x];
        p[y] += p[x];
        p[x] = y;
    }

    int getSum(){
        int res=0;
        for (int i=1; i<N; ++i){
            if (p[i] < 0) res += cnt[i] - mx[i];
        }
        return res;
    }
};


void solve(){
    int N, Q; cin >> N >> Q;

    vector<int> a(N);
    for (int & x : a) cin >> x;

    UDFS DSU(a, MAX_A);

    vector<int> last(MAX_A, -1);
    for (int i=0; i<N; ++i){
        last[a[i]] = i;
    }


    int j=0;
    for (int i=1; i<N; ++i){
        while (j<i && last[a[j]] <= i) ++j;

        int x = a[i], y = a[j];
        DSU.merge(x,y);
    }

    int res = DSU.getSum();
    cout << res << '\n';
}

int main(){

    solve();
    return 0;
}