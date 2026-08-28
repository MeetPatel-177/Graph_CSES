/**
 *    author:  Meet
 *    created: 26.08.2026 00:51:42
**/
#include <bits/stdc++.h>
#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>

using namespace std;
using namespace __gnu_pbds;
template <typename T>
using ordered_set = tree<T,null_type,less<T>,rb_tree_tag,tree_order_statistics_node_update>;
// order_of_key(k) : no. of elements < k
// *find_by_order(i) : value at index i (0-based)

#define ll long long int
const ll INF = 4e18;
const ll M = 1e9 + 7;
//const ll M = 998244353;
#define PI acos(-1)

#define whole(x) (x).begin(), (x).end()

#define yes cout << "YES\n"
#define no cout << "NO\n"

int main() {
    ios_base::sync_with_stdio(false); cin.tie(0); cout.tie(0);
    
    ll n,m;
    cin >> n >> m;

    vector<vector<ll>> rev_adj(n+1);
    for(ll i=0; i<m; ++i) {
        ll u,v;
        cin >> u >> v;
        rev_adj[v].push_back(u);
    }

    ll FULL = (1LL << n) - 1;
    //dp[mask][ver] denotes the number of ways all the vertices in mask can be visited such that each node is visited exactly once and the last visited vertex is ver
    vector<vector<ll>> dp(FULL + 1, vector<ll>(n + 1, 0));

    //the path starting at 1 containing only 1 
    dp[1][1] = 1;

    for(ll mask=1; mask<=FULL; ++mask) {
        //mask doesn't contain 1 so it is of no use
        if(!(mask & 1)) continue;
        
        for(ll ver=1; ver<=n; ++ver) {
            //if ver is itself not belongs to the mask just continue
            if(!((mask >> (ver - 1)) & 1)) continue;
            //covering mask and ending at ver
            for(ll prev : rev_adj[ver]) {
                //means prev is itself not belongs to the mask so no meaning of coming from there
                if(!((mask >> (prev - 1)) & 1)) continue;
                //mask without ver
                ll mask_without_ver = mask ^ (1LL << (ver - 1));
                dp[mask][ver] += dp[mask_without_ver][prev];
                dp[mask][ver] %= M;
            }
        }
    }

    cout << dp[FULL][n] << "\n";
    return 0;
}