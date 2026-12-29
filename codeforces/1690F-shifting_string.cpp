#include <iostream>
#include <vector>
#include <string> 

using namespace std;

#define int long long

int gcd(int a, int b){
    if (b == 0) return a;

    return gcd(b, a%b);
}

int lcm(int a, int b){
    int g = gcd(a,b);

    if (a < b) swap(a,b);
    return (a/g) * b;
}

int minCompress(string & s){ // size of substring t which t*k = s where k \in Naturals
    int N = s.size(); // could be done with Knuth-Morris-Pratt but too broing tbh

    for (int k=1; k<N; ++k){
        if (N % k != 0) continue;

        bool bad=false;
        for (int i=0; i<k; ++i){
            for (int j=i+k; j<N; j+=k){
                if (s[i] != s[j]){
                    bad = true;
                    break;
                }
            }

            if (bad) break;
        }

        if (!bad){
            return k;
        }
    }

    return N;
}

void solve(){
    int N; cin >> N;

    string s; cin >> s;
    vector<int> nxt(N);
    for (int i=0; i<N; ++i){
        int x; cin >> x;
        nxt[i] = x-1;
    }

    vector<bool> visited(N, false);
    int res=1;
    for (int i=0; i<N; ++i){
        if (visited[i]) continue;
        visited[i] = true;

        string act;
        act.push_back(s[i]);
        int j = nxt[i];
        while (j != i){
            visited[j] = true;
            act.push_back(s[j]);
            j = nxt[j];
        }

        int t = minCompress(act);
        res = lcm(res, t);
    }

    cout << res << '\n';
}

signed main(){
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    int T; cin >> T;
    while (T--) solve();
    return 0;
}