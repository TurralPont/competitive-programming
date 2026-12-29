#include <iostream>
#include <vector>
#include <algorithm>
#include <map>

using namespace std;

#define int long long
#define pi pair<int,int>

// bloody hell

bool isValid(vector<int> & a, int N){
    map<int, bool> visited;
    int ix=0;
    while (ix < N){
        int x = a[ix];

        if (visited[x]) return false;
        while (ix < N && a[ix] == x){
            ++ix;
        }

        visited[x] = true;
    }

    return true;
}

bool isValid(vector<int> & a, int N, int i, int j){
    if (i > j) swap(i,j);
    if (j >= N || i < 0) return false;

    vector<int> aux1=a;
    swap(aux1[i], aux1[j]);

    return isValid(aux1, N);
}

void solve(){
    int N; cin >> N;

    vector<int> arr(N);
    for (int & x : arr) cin >> x;

    vector<pi> blocks;
    vector<pi> ints;
    map<int,vector<int> > biy;
    int ix=0;
    while (ix < N){
        int x = arr[ix];
        int d=0;
        while (ix < N && arr[ix] == x){
            ++d;
            ++ix;
        }

        blocks.push_back(pi(x, d));
        ints.push_back(pi(ix-d, ix-1));
        biy[x].push_back(blocks.size()-1);
    }
    
    int bad=-1;
    int M;
    for (auto [x, v] : biy){
        if (v.size() > 1){
            bad = x;
            M = v.size();
            break;
        }
    }

    if (bad == -1){
        cout << "YES\n";
        return;
    } else if (M > 3) {
        cout << "NO\n";
        return;
    } else if (M == 2){
        int a = biy[bad][0], b = biy[bad][1];

        auto [l1, r1] = ints[a];
        auto [l2, r2] = ints[b];
        
        
        if (isValid(arr, N, l1, l2-1) || isValid(arr, N, l1, r2+1) ||
        isValid(arr, N, r2, l1-1) || isValid(arr, N, r2, r1+1)) {
            cout << "YES\n";
            return;
        }

        cout << "NO\n";
    } else {
        int a = biy[bad][0], b = biy[bad][1], c = biy[bad][2];

        auto [l1, r1] = ints[a];
        auto [l2, r2] = ints[b];
        auto [l3, r3] = ints[c];

        if (isValid(arr, N, l1, r2+1) || isValid(arr, N, r3, r1+1)){
            cout << "YES\n";
            return;
        }

        cout << "NO\n";
    }
}

signed main(){
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    int T; cin >> T;
    while(T--) solve();
    return 0;
}