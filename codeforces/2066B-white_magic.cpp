#include <iostream>
#include <vector>
#include <map>

using namespace std;

const int INF = 1e9+1;

struct UFDS {
    map<int,int> p;
    vector<int> vals;

    UFDS(int sz) : vals(sz) {}

    int find(int i){
        return (p[i] <= 0 ? i : p[i] = find(p[i]));
    }

    void merge(int i, int j){
        int x = find(i), y = find(j);
        if (x == y) return;

        if (x > y) swap(x,y); // the father is the greatest

        p[y] += p[x];
        p[x] = y;
    }

    void add(int num, int pos){
        merge(num, num+1);
        vals[pos] = find(0);
    }
};


void solve(){
    int N; cin >> N;

    vector<int> a(N);
    for (int & x : a) cin >> x;

    UFDS MEX(N);
    int res=0;
    for (int i=N-1; i>=0; --i){
        int x = a[i];
        MEX.add(x, i);

        if (x > 0) ++res;
    }

    if (a[0] == 0){
        cout << res+1 << '\n';
        return;
    }

    int mn=INF;
    for (int i=0; i+1<N; ++i){
        mn = min(mn, a[i]);

        if (mn < MEX.vals[i+1]){
            break;
        }

        if (a[i+1] == 0){
            res++;
            break;
        }
    }

    cout << res << '\n';
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    int T; cin >> T;
    while(T--) solve();
    return 0;
}