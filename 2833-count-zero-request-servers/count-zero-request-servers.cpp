class Solution {
public:

    static bool cmp(const vector<int>& a, const vector<int>& b) {
        return a[1] < b[1];
    }   

    vector<int> countServers(int n, vector<vector<int>>& logs, int x, vector<int>& queries) {
        int m = logs.size();
        int q = queries.size();
        vector<int>ans(q);
        vector<pair<int,int>>query;
        for(int i = 0; i<q; i++){
            query.push_back({queries[i], i});
        }
        sort(query.begin(), query.end());
        sort(logs.begin(), logs.end(), cmp);
        unordered_map<int,int>freq;
        int l = 0, r = 0;
        for(auto [time, idx]: query){
            int start = time - x;
            int end = time;
            while(r < m && logs[r][1] <= end){
                freq[logs[r][0]]++;
                r++;
            }
            while(l < r && logs[l][1] < start){
                freq[logs[l][0]]--;
                if(freq[logs[l][0]] <= 0){
                    freq.erase(logs[l][0]);
                }
                l++;
            }
            ans[idx] = n - freq.size();
        }
        return ans;
    }
};