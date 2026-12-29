#include <iostream>
#include <vector>
#include <map>

using namespace std;

#define int long long

const int MAX_N = 2e5+67;
const int INF = 1e18;

vector<int> primes;
vector<int> mindiv;

void criba(int N){
   mindiv.assign(N+67, -1);
   for (int i=2; i<=N; ++i){
       if (mindiv[i] == -1){
           mindiv[i] = i;
           primes.push_back(i);
       }

       for (int j : primes){
           if (j > mindiv[i] || i*j > N) break;

           mindiv[i*j] = j;
       }
   }
}

void solve(){
   int N; cin >> N;

   vector<int> a(N), b(N);
   for (int & x : a) cin >> x;
   for (int & x : b) cin >> x;

   map<int, int> cnt;
   for (int x : a){
       while (x > 1){
           int p = mindiv[x];
           cnt[p]++;
          
           if (cnt[p] >= 2) {
               cout << "0\n";
               return;
           }

           while (x % p == 0) x /= p;
       }
   }

   int res=INF;
   if (cnt[2] > 0){
       for (int i=0; i<N; ++i){
           if (a[i]%2 == 1){
               res = min(res, b[i]);
           }
       }
   } else {
       int mn1=INF, mn2=INF;
       for (int i=0; i<N; ++i){
           if (b[i] <= mn1){
               mn2 = mn1;
               mn1 = b[i];
           } else if (b[i] < mn2){
               mn2 = b[i];
           }
       }

       res = min(res, mn1+mn2);
   }

   int mnIx, mn=INF;
   for (int i=0; i<N; ++i){
       if (b[i] < mn){
           mnIx = i;
           mn = b[i];
       }
   }

   for (int p : primes){
       if (cnt[p] == 0 || a[mnIx] % p == 0) continue;

       res = min(res, (p - a[mnIx]%p) * b[mnIx]);
   }

   cout << res << '\n';
}

signed main() {
   ios::sync_with_stdio(false);
   cin.tie(NULL);

   criba(MAX_N);

   int T; cin >> T;
   while (T--) solve();
   return 0;
}

/* 3
10
1 1 3 5 7 11 13 169 1 1
1 1 1 1 1 1 1 100000 100000 10000 1000
5
5 6 7 13 11
1000000 3432 10000 10000 10000
4
7 3 5 11
104 1234 11 24
*/