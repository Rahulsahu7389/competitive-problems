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
ll getsum(int i ,ll cnt,string &s,vector<int>&suff,ll k)
{
    ll cost = 0;
    int cst =0;
    if(s[i]!='w') cost++;
    if(cnt ==0){
        cst++;//for one index
        cost++;
    }
    if(suff[i+1]==0) cost++;
    // dbg(cost)
    if(cost>k) return 0LL;
    ll leftcost = k - cost;
    ll extra = min(i-cnt-cst,leftcost);
    // dbg(leftcost,extra,cnt);
    ll len = 2LL + extra + cnt + cst;
    return len;
}

void solve(){
   //your code starts from here
   ll n,k;
   cin>>n>>k;
   string s;
   cin>>s;
   ll cnt = 0;//cnt no of o prev to it
   vector<int> suff(n);//count the number of l present in right side
   if(s[n-1]=='l') suff[n-1] =1;
   for (int  i=n-2;i>=0;i--)
   {
    if(s[i]=='l') suff[i] = suff[i+1] + 1;
    else suff[i] = suff[i+1];
   }
//    dbg(suff)

   ll ans = -1;
   if(s[0]=='o') cnt++;
   for (int  i = 1; i < n -1 ; i++)
   {
    ll sum = getsum(i,cnt,s,suff,k);
    // dbg(i,sum)
    ans = max(ans,sum);
    if(s[i]=='o') cnt++;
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
