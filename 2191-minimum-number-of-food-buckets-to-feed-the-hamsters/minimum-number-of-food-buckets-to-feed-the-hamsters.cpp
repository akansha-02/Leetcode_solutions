class Solution {
public:
    int minimumBuckets(string hamsters) {
        int n = hamsters.size();
        int count = 0;

        for (int i = 0; i < n; i++) {

            if (hamsters[i] == '.' || hamsters[i]=='B')
                continue;

            // Already fed by a bucket on the left
            if (i-1 >= 0 && hamsters[i - 1] == 'B')
                continue;

            // Place bucket on the right
            if (i + 1 < n && hamsters[i + 1] == '.') {
                hamsters[i + 1] = 'B';
                count++;
            }
            // Otherwise place bucket on the left
            else if (i-1 >= 0 && hamsters[i - 1] == '.') {
                hamsters[i - 1] = 'B';
                count++;
            }
            else {
                return -1;
            }
        }

        return count;
    }
};