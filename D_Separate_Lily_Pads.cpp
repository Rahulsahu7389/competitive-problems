#include <bits/stdc++.h>
using namespace std;

#define FOR(a, c) for (int(a) = 0; (a) < (c); (a)++) 
#define FORLL(a, c) for (long long(a) = 0; (a) < (c); (a)++) 
#define FORR(a, b, c) for (int(a) = (b); (a) >= (c); (a)--) 
typedef long long int ll; 
typedef vector<int> vi; 
typedef pair<int, int> pi; 
#define all(a) a.begin(),a.end()
#define F first 
#define S second 
#define pb push_back 
#define pob pop_back 
ll MOD = 1e9 + 7;

// ======== DEBUG SYSTEM ========
bool DEBUG_MODE = true;  // toggle before submission

template<typename T> void _print(const T &x) { cerr << x; }
template<typename T1, typename T2> void _print(const pair<T1, T2> &p) { cerr << "{"; _print(p.first); cerr << ","; _print(p.second); cerr << "}"; }
template<typename T> void _print(const vector<T> &v) { cerr << "["; for (auto &i : v) { _print(i); cerr << " "; } cerr << "]"; }
template<typename T> void _print(const set<T> &s) { cerr << "{"; for (auto &i : s) { _print(i); cerr << " "; } cerr << "}"; }
template<typename T> void _print(const multiset<T> &s) { cerr << "{"; for (auto &i : s) { _print(i); cerr << " "; } cerr << "}"; }
template<typename K, typename V> void _print(const map<K, V> &m) { cerr << "{"; for (auto &p : m) { _print(p.first); cerr << "->"; _print(p.second); cerr << " "; } cerr << "}"; }
template<typename K, typename V> void _print(const unordered_map<K, V> &m) { cerr << "{"; for (auto &p : m) { _print(p.first); cerr << "->"; _print(p.second); cerr << " "; } cerr << "}"; }

// Variadic template for multiple args
void dbg_out() { cerr << "\n"; }
template<typename Head, typename... Tail>
void dbg_out(Head H, Tail... T) { _print(H); if(sizeof...(T)) cerr << " | "; dbg_out(T...); }

#define dbg(...) if(DEBUG_MODE){ cerr << "[" << __LINE__ << "] " << #__VA_ARGS__ << " = "; dbg_out(__VA_ARGS__); }

// ======== UTILITY FUNCTIONS ========
template<typename T>
T mod(T a){ return (a<0)? -a : a; }

template<typename T>
T power(T x,T n){
  T pro = 1;
  while(n!=0){
    if(n%2==1) pro *= x;
    x *= x;
    n /= 2;
  }
  return pro;
}

__int128 findmaxpow(__int128 a) {
    if (a == 0) return 0;
    return a & -a;
}

void solve(){
   //your code starts from here
   ll n;
   cin>>n;
   unordered_map<ll,int> v;
   for (ll  i = 0; i < n ; i++)
   {
    ll a;
    cin>>a;
    v[a]++;
   }
//    dbg(v)
   ll ans =0;
   set<pair<__int128,int>> pq;
   for(auto val:v){
    pq.insert({val.first,val.second});
   }
   while(!pq.empty()){
    auto it = (*pq.begin());
    pq.erase(pq.begin());
    if(it.second==1) continue;
    int cnt = it.second;
    __int128 x = it.first;
    __int128 p = findmaxpow(x);
    x = x + p;
    auto it1 = pq.lower_bound(make_pair(x,-1e19));
    if(it1==pq.end()){
        pq.insert({x,cnt-1});
    }
    else{
        if(it1->first == x){
            int ncnt = it1->second + cnt-1;
            pq.erase(it1);
            pq.insert({x,ncnt});
        }
        else{
            pq.insert({x,cnt-1});
        }
    }

    ans += cnt-1;
    dbg(it.first,ans)

   }
   cout<<ans<<endl;

   
}

int main() 
{ 
    ios::sync_with_stdio(0); 
    cin.tie(0); 
    ll T; 
    cin >> T; 
    while (T--) { 
        solve(); 
    } 
    return 0; 
}
