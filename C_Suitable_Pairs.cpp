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
   map<int,vector<int>> mp;
   for (int  i = 0; i < n ; i++)
   {
    cin>>v[i];
    mp[v[i]].push_back(i);
   }

   //finding the longest window ending at r
   vector<int> mxwindow(n,1);
   int r = 0, l =0;
   int diff =0;
   map<int,int> freq;
   while(r<n){
    freq[v[r]]++;
    if(freq[v[r]]==1) diff++;
    while(r-l+1>diff){
        freq[v[l]]--;
        if(freq[v[l]]==0){
            diff--;
            freq.erase(v[l]);
        }
        l++;
    }
    mxwindow[r] = r -l +1;
    r++;
   }

   ll ans =0;
   for(auto &val:mp){
    int sz = val.second.size();
    for(int i =1;i<sz;i++){
        //check for i-1
        int l = val.second[i-1]+1, r = val.second[i]-1;
        if(r-l+1<=mxwindow[r]) ans++;
        if(i-2>=0){
            l = val.second[i-2]+1;
            if(r-l+1<=mxwindow[r]) ans++;
        }
    }
   }
   cout<<ans<<endl;
   
}

int main() 
{ 
    ios::sync_with_stdio(0); 
    cin.tie(0); 
    int T; 
    cin >> T; 
    while (T--) { 
        solve(); 
    } 
    return 0; 
}
