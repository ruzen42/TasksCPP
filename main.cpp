#include <bits/stdc++.h>
using namespace std;

int 
aggressiveCows(vector<int>& stalls, int cows) 
{
    sort(stalls.begin(), stalls.end());
    int left = 0, right = stalls.back() - stalls.front();
    int result = 0;
    
    while (left <= right) 
    {
        int mid = left + (right - left) / 2;
        int count = 1;
        int last = stalls[0];
        
        for (int i = 1; i < stalls.size(); i++) 
        {
            if (stalls[i] - last >= mid)
            {
                count++;
                last = stalls[i];
            }
        }
        
        if (count >= cows) 
        {
            result = mid;
            left = mid + 1;
        }
        else 
        {
            right = mid - 1;
        }
    }
    return result;
}

long long 
maxRibbonLength(vector<int>& a, long long k) 
{
    long long left = 1, right = 0;
    for (int num : a) right = max(right, (long long)num);
    long long result = 0;
    
    while (left <= right) 
    {
        long long mid = left + (right - left) / 2;
        long long count = 0;
        
        for (int num : a) 
        {
            count += num / mid;
        }
        
        if (count >= k) 
        {
            result = mid;
            left = mid + 1;
        } 
        else 
        {
            right = mid - 1;
        }
    }
    return result;
}

long long 
countPairsWithDiff(vector<int>& nums, int diff) 
{
    long long count = 0;
    int j = 0;
    for (int i = 0; i < nums.size(); i++) 
    {
        while (j < nums.size() && nums[j] - nums[i] <= diff) 
        {
            j++;
        }
        count += j - i - 1;
    }
    return count;
}

int 
smallestDistancePair(vector<int>& nums, int k) 
{
    sort(nums.begin(), nums.end());
    int left = 0, right = nums.back() - nums[0], mid = 0;
    
    while (left < right) 
    {
        mid = left + (right - left) / 2;
        if (countPairsWithDiff(nums, mid) < k) 
        {
            left = mid + 1;
        } 
        else 
        {
            right = mid;
        }
    }
    return left;
}

bool 
searchRotatedWithDuplicates(
    vector<int>& nums, 
    int target) 
{
    int left = 0, right = nums.size() - 1;
    
    while (left <= right) 
    {
        int mid = left + (right - left) / 2;
        if (nums[mid] == target) return true;
        
        if (nums[left] == nums[mid] && nums[mid] == nums[right]) 
        {
            left++;
            right--;
        } 
        else if (nums[left] <= nums[mid]) 
        {
            if (nums[left] <= target && target < nums[mid]) 
            {
                right = mid - 1;
            }
            else 
            {
                left = mid + 1;
            }
        } 
        else 
        {
            if (nums[mid] < target && target <= nums[right]) 
            {
                left = mid + 1;
            } 
            else 
            {
                right = mid - 1;
            }
        }
    }
    return false;
}

int 
shipWithinDays(vector<int>& weights, int days) 
{
    int left = *max_element(weights.begin(), weights.end());
    int right = accumulate(weights.begin(), weights.end(), 0);
    
    while (left < right) 
    {
        int mid = left + (right - left) / 2;
        int current = 0, needed = 1;
        
        for (auto w : weights) 
        {
            if (current + w > mid) 
            {
                needed++;
                current = 0;
            }
            current += w;
        }
        
        if (needed <= days) 
        {
            right = mid;
        } 
        else 
        {
            left = mid + 1;
        }
    }
    return left;
}

int
findRadius(vector<int>& houses, vector<int>& heaters) 
{
    sort(heaters.begin(), heaters.end());
    int result = 0;
    
    for (int house : houses) 
    {
        auto it = lower_bound(heaters.begin(), heaters.end(), house);
        int dist = INT_MAX;
        
        if (it != heaters.end()) 
        {
            dist = *it - house;
        }
        if (it != heaters.begin()) 
        {
            dist = min(dist, house - *prev(it));
        }
        result = max(result, dist);
    }
    return result;
}

int 
findPeakElement(vector<int>& nums) 
{
    int left = 0, right = nums.size() - 1;
    
    while (left < right) 
    {
        int mid = left + (right - left) / 2;
        if (nums[mid] > nums[mid + 1]) 
        {
            right = mid;
        } 
        else 
        {
            left = mid + 1;
        }
    }
    return left;
}

long long mergeAndCount(vector<int>& arr, vector<int>& temp, int left, int mid, int right) {
    long long invCount = 0;
    int i = left, j = mid + 1, k = left;
    
    while (i <= mid && j <= right) {
        if (arr[i] <= arr[j]) {
            temp[k++] = arr[i++];
        } else {
            temp[k++] = arr[j++];
            invCount += mid - i + 1;
        }
    }
    
    while (i <= mid) temp[k++] = arr[i++];
    while (j <= right) temp[k++] = arr[j++];
    
    for (i = left; i <= right; i++) arr[i] = temp[i];
    return invCount;
}

long long mergeSortAndCount(vector<int>& arr, vector<int>& temp, int left, int right) {
    long long invCount = 0;
    if (left < right) {
        int mid = left + (right - left) / 2;
        invCount += mergeSortAndCount(arr, temp, left, mid);
        invCount += mergeSortAndCount(arr, temp, mid + 1, right);
        invCount += mergeAndCount(arr, temp, left, mid, right);
    }
    return invCount;
}

long long countInversions(vector<int>& arr) {
    vector<int> temp(arr.size());
    return mergeSortAndCount(arr, temp, 0, arr.size() - 1);
}

int minSwaps(vector<int> arr) {
    int n = arr.size();
    vector<pair<int, int>> arrPos(n);
    for (int i = 0; i < n; i++) {
        arrPos[i] = {arr[i], i};
    }
    sort(arrPos.begin(), arrPos.end());
    
    vector<bool> visited(n, false);
    int result = 0;
    
    for (int i = 0; i < n; i++) {
        if (visited[i] || arrPos[i].second == i) continue;
        
        int cycleSize = 0;
        int j = i;
        while (!visited[j]) {
            visited[j] = true;
            j = arrPos[j].second;
            cycleSize++;
        }
        if (cycleSize > 0) {
            result += cycleSize - 1;
        }
    }
    return result;
}

vector<int> 
mergeKSortedArrays(vector<vector<int>>& arrays) 
{
    using Element = pair<int, pair<int, int>>;
    priority_queue<Element, vector<Element>, greater<Element>> pq;
    
    for (int i = 0; i < arrays.size(); i++) 
    {
        if (!arrays[i].empty()) 
        {
            pq.push({arrays[i][0], {i, 0}});
        }
    }
    
    vector<int> result;
    while (!pq.empty()) 
    {
        auto current = pq.top();
        pq.pop();
        int value = current.first;
        int arrayIdx = current.second.first;
        int elementIdx = current.second.second;
        
        result.push_back(value);
        
        if (elementIdx + 1 < arrays[arrayIdx].size()) 
        {
            pq.push({arrays[arrayIdx][elementIdx + 1], {arrayIdx, elementIdx + 1}});
        }
    }
    return result;
}

int 
main()
{
  vector<int> v = {8, 78, 89, 6, 9, 7, 78};
  cout << minSwaps(v) << "\n";
  return 0;
}
