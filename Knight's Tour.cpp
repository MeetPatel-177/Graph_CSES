/**
 *    author:  Meet
 *    created: 26.08.2026 01:23:56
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

vector<pair<ll,ll>> dirs = {{-2,-1},{-2,1},{2,-1},{2,1},{-1,-2},{-1,2},{1,-2},{1,2}};

bool isValid(ll x, ll y) {
    return x >= 0 && x < 8 && y >= 0 && y < 8;
}

ll findOnward(ll x, ll y, vector<vector<ll>>& value) {
    ll onward = 0;
    for(auto& [dx, dy] : dirs) {
        ll nx = x + dx, ny = y + dy;
        if(isValid(nx, ny) && value[nx][ny] == 0) ++onward;
    }
    return onward;
}

bool dfs(ll x, ll y, vector<vector<ll>>& value, ll cnt) {
    value[x][y] = cnt;

    if(cnt == 64) return true;

    ll mini = 10;
    vector<tuple<ll,ll,ll>> nextMoves;

    for(auto& [dx, dy] : dirs) {
        ll nx = x + dx, ny = y + dy;
        if(isValid(nx, ny) && value[nx][ny] == 0) {
            //find the onward count of (nx, ny)
            ll onward = findOnward(nx, ny, value);
            nextMoves.push_back({onward, nx, ny});
        }
    }

    //now always explore the minimum onward nextMove available because those are the dangerous squares as assume we don't go there and after that we got trapped into the other positions and we never go there so we basically force to go there first as other cells give me more room to go ahead

    //but eventually we are considering each of the nextMoves as there may be case where even going to minimum onward wouldn't give us the correct result but we prefer to go to minimum onward first to find answer quickly rather than exploring randomly that is the main idea
    sort(whole(nextMoves));
    for(auto& [onward, nx, ny] : nextMoves) {
        if(dfs(nx, ny, value, cnt + 1)) return true;
    }

    //backtrack (as we are just trying the dfs from there)
    value[x][y] = 0;

    return false;
}

int main() {
    ios_base::sync_with_stdio(false); cin.tie(0); cout.tie(0);
    
    ll x,y;
    cin >> x >> y;

    --x,--y;

    vector<vector<ll>> value(8, vector<ll>(8, 0));
    dfs(y, x, value, 1);

    for(ll i=0; i<8; ++i) {
        for(ll j=0; j<8; ++j) cout << value[i][j] << " ";
        cout << "\n";
    }
    return 0;
}