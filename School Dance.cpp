/**
 *    author:  Meet
 *    created: 26.08.2026 22:29:57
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

ll bfs(ll s, ll e, vector<set<ll>>& adj, vector<vector<ll>>& cap, vector<ll>& par) {
    fill(whole(par), -1);
    par[s] = -2;

    queue<pair<ll,ll>> q;
    q.push({s, INF});

    while(!q.empty()) {
        auto [ver, flow] = q.front();
        q.pop();

        if(ver == e) return flow;

        for(ll child : adj[ver]) {
            if(par[child] == -1 && cap[ver][child] > 0) {
                par[child] = ver;
                ll newFlow = min(flow, cap[ver][child]);
                q.push({child, newFlow});
            }
        }
    }

    return 0;
}

int main() {
    ios_base::sync_with_stdio(false); cin.tie(0); cout.tie(0);
    
    ll n,m,k;
    cin >> n >> m >> k;

    //n boys and m girls
    //girlId = n + g

    vector<set<ll>> adj(n + m + 5);
    vector<vector<ll>> cap(n + m + 5, vector<ll>(n + m + 5, 0));

    //maximum number of pairings essentially becomes maximum flow with all edges 1 denotes each of the person can be used at most once

    //0 is source and n + m + 1 is sink 
    //all workers (boys) are connected with source and all jobs (girls) are connected with sink (now the maximum pairs is basically the maximum flow from source to sink with each of the edge has a capacity 1 which denotes that it can be used at most once)

    for(ll i=1; i<=n; ++i) {
        adj[0].insert(i);
        adj[i].insert(0);
        cap[0][i] = 1; //edge from source to the all boys
    }

    for(ll i=n+1; i<=n+m; ++i) {
        adj[i].insert(n+m+1);
        adj[n+m+1].insert(i);
        cap[i][n+m+1] = 1; //edge from every girl to the sink
    }

    for(ll i=0; i<k; ++i) {
        ll b,g;
        cin >> b >> g;

        g = n + g;
        adj[b].insert(g);
        adj[g].insert(b);
        cap[b][g] = 1; //edge from boy to girl 
    }

    vector<ll> par(n+m+5);
    ll flow = 0;
    while(1) {
        ll newFlow = bfs(0, n+m+1, adj, cap, par);
        if(newFlow == 0) break;
        flow += newFlow;

        ll curr = n + m + 1;
        while(curr != 0) {
            ll p = par[curr];
            cap[curr][p] += newFlow;
            cap[p][curr] -= newFlow;
            curr = p;
        }
    }

    cout << flow << "\n";

    for(ll boy=1; boy<=n; ++boy) {
        for(ll girl : adj[boy]) {
            if(girl != 0 && cap[boy][girl] == 0) {
                cout << boy << " " << girl - n << "\n";
            }
        }
    }

    return 0;
}