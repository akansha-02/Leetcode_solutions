class Solution {
public:
    const int MOD = 1e9 + 7;
    long long solve(int dice,int faces,int target,vector<vector<long long>>& dp){

        //base case
        if(target<0)
            return 0;
        if(target==0 && dice!= 0)
            return 0;
        if(dice==0 && target!=0)
            return 0;
        if(dice==0 && target==0)
            return 1;
        if(dp[dice][target]!=-1)
            return dp[dice][target];

        long long ans=0;
        for(int i=1;i<=faces;i++){
            ans=(ans+solve(dice-1,faces,target-i,dp))%MOD;
        }
        return dp[dice][target]=ans;
    }
    int numRollsToTarget(int n, int k, int target) {
        vector<vector<long long>> dp(n+1,vector<long long>(target+1,-1));
        return solve(n,k,target,dp);
    }
};