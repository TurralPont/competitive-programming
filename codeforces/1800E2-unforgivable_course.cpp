#include <iostream>
#include <vector>
#include <string>

using namespace std;

struct UFDS {
    int N;
    vector<int> p;
    vector<vector<int> > cnt;

    UFDS(int sz) : N(sz), p(N, -1), cnt(N, vector<int>(26, 0)) {}

    void addChar(int i, int c, int val){
        int x = find(i);
        cnt[x][c] += val;
    }

    int cntChar(int i, int c){
        int x = find(i);
        return cnt[x][c];
    }

    int find(int i){
        return p[i] < 0 ? i : p[i] = find(p[i]);
    }

    bool related(int i, int j){
        return find(i) == find(j);
    }

    void merge(int i, int j){
        int x = find(i), y = find(j);

        if (x == y) return;

        if (p[y] > p[x]) swap(x,y);

        p[y] += p[x];
        p[x] = y;
        for (int i=0; i<26; ++i){
            cnt[y][i] += cnt[x][i];
        }
    }
};

void solve(){
    int N, K; cin >> N >> K;

    string s1, s2; cin >> s1 >> s2;

    UFDS swaps(N);
    vector<int> cnt(26, 0);
    for (int i=0; i<N; ++i){
        int c1 = s1[i]-'a';
        swaps.addChar(i, c1, +1);
    }
    
    for (int i=0; i<N; ++i){
        if (i+K < N){
            swaps.merge(i, i+K);
        }
        if (i+K+1 < N){
            swaps.merge(i, i+K+1);
        }
    }

    for (int i=0; i<N; ++i){
        int c2 = s2[i]-'a';

        if (swaps.cntChar(i, c2) == 0){
            cout << "NO\n";
            return;
        }
        swaps.addChar(i, c2, -1);
    }

    cout << "YES\n";
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    int T; cin >> T;
    while(T--) solve();
    return 0;
}