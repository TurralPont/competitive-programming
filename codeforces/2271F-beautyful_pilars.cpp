#include <iostream>
#include <vector>
#include <stack>

using namespace std;

#define int long long
#define pi pair<int,int>

bool isBeaty(vector<int> & a, int N){
    vector<int> right(N, -1);
    stack<pi> st;

    for (int i=N-1; i>=0; --i){
        int x = a[i];

        int nxt=i;
        while (!st.empty() && x >= st.top().first){
            if (st.top().first == x){
                right[i] = st.top().second;
                nxt = right[i];
            }
            st.pop();
        }
        st.push({x, nxt});
    }
    
    int ix=0;
    while (ix < N){
        if (right[ix] == -1){
            return false;
        }
        ix = right[ix]+1;
    }

    return true;
}

void solve(){
    int N; cin >> N;

    vector<int> a(N);
    for (int & x : a) cin >> x;

    if (isBeaty(a, N)){
        cout << "0\n";
        return;
    }

    int mx=0, p;
    for (int i=0; i<N; ++i){
        if (a[i] > mx){
            mx = a[i];
            p = i;
        }
    }

    int prev=a[0];
    a[0] = mx;
    if (isBeaty(a, N)){
        cout << "1\n1 " << mx << '\n';
        return;
    }
    a[0] = prev;

    prev = a[N-1];
    a[N-1] = mx;
    if (isBeaty(a, N)){
        cout << "1\n" << N << ' ' << mx << '\n';
        return;
    }
    a[N-1] = prev;

    a[p] = 1;
    if (isBeaty(a, N)){
        cout << "1\n" << p+1 << " 1\n";
        return;
    }

    cout << "2\n" << 1 << ' ' << mx << '\n' << N << ' ' << mx << '\n';
}

signed main(){
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    int T; cin >> T;
    while (T--) solve();
    return 0;
}