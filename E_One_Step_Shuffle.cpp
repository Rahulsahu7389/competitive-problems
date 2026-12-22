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

ll ab(ll a){
    return llabs(a);
}

vector<vector<ll>> dp;
ll fun(int i ,int swapped,vector<ll>&v,ll n){
    if(i>=n) return 0;
    if(dp[swapped][i]!=-1) return dp[swapped][i];
    ll ans = 1e16;

    ll notswap;
    if(swapped==0){
        notswap = llabs(v[i]-v[i-1]) + fun(i+1,0,v,n);
    }
    else if(swapped ==1 && i-2>=0){
        notswap = llabs(v[i]-v[i-2]) + fun(i+1,2,v,n);
        
    }
    else if(swapped ==2 && i-3>=0){
        notswap = llabs(v[i]-v[i-1]) + fun(i+1,0,v,n);

    }
    
    ans = min(ans,notswap);


    ll swapping = 1e15;
    if(swapped==0){
        if(i==1){
            swapping = ab(v[i]-v[i-1]) + fun(i+1,1,v,n);
        }
        else{
            ll a1 = v[i-2] , a2 = v[i-1] , a3 = v[i];
            swapping = ab(a3 - a2) + ab(a3 - a1) - ab(a2 -a1) + fun(i+1,1,v,n);
        }
    }
    if(swapped==2){
        ll a1 = v[i-3] , a2 = v[i-1] , a3 = v[i];
        swapping = ab(a3 - a2) + ab(a3 - a1) - ab(a2 -a1) + fun(i+1,1,v,n);
        
    }
    ans = min(ans,swapping);
    return dp[swapped][i]=ans;


}

void solve(){
   //your code starts from here
   ll n;
   cin>>n;
   vector<ll> v(n);
   for (ll  i = 0; i < n ; i++)
   {
    cin>>v[i];
   }
   dp.assign(3,vector<ll>(n+1,-1));
   ll ans = fun(1,0,v,n);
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
