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

void solve(){
   //your code starts from here
   int n;
   cin>>n;
   vector<int> v(n);
   for (int  i = 0; i < n ; i++)
   {
    cin>>v[i];
   }
   vector<ll> pre(n);
   pre[0] = v[0];
   for (ll  i = 1; i < n ; i++)
   {
    pre[i] += pre[i-1] + v[i];
   }
   ll tot = pre[n-1]+1;
   map<int,int> mp;
   for(int i =0;i<n-1;i++) mp[pre[i]]++;
   ll suff = 0;
   ll ans =0;
   
   for(int i = n-1;i>=2;i--){//as you need atleast 3 elements for condition to be satisfied
    mp[pre[i-1]]--;
    suff += v[i];
  
    // if(mp[pre[i-1]]==0) mp.erase(pre[i-1]);
    if(suff+1==0){
        if(tot==0){
            ans += i-1;
        }
        continue;
    }
    // if(suff+1==0){
    //     dbg("yes");continue;
    // }
    if(llabs(tot)%llabs(suff+1)!=0) continue;
    // dbg("here")
    
    ll sum = tot/(suff + 1);
    sum = sum -1;
    if(mp.find(sum)!=mp.end()){
        ans += mp[sum];
        // dbg(i,mp[sum]+1,tot,suff+1)
    }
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
