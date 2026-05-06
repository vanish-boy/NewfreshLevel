/*
 * 算法设计与分析 第3版 第4.9节 练习题 完整答案
 * 包含简答题答案和编程题C++实现
 */

#include <iostream>
#include <vector>
#include <algorithm>
#include <stack>
#include <map>
#include <climits>
using namespace std;

/*
=============================================================================
第一部分：简答题答案（第1、2、7题）
=============================================================================
*/

/*
【第1题】简述分治法求解问题的基本步骤。

答：
分治法求解问题的基本步骤分为三个阶段：

1. 分解（Divide）：将原问题分解为若干个规模较小的子问题，这些子问题相互独立且与原问题形式相同。

2. 解决（Conquer）：递归地求解各个子问题。若子问题规模足够小，则直接求解（通常作为递归终止条件）。

3. 合并（Merge）：将各个子问题的解合并为原问题的解。

分治法的核心思想是"分而治之"，通过将复杂问题分解为简单问题来降低求解难度。
其适用条件包括：
- 问题可以分解为若干个规模较小的相同问题
- 子问题的解可以合并为原问题的解
- 子问题之间相互独立（无重叠子问题）
- 存在递归终止条件

时间复杂度通常满足递推式：T(n) = aT(n/b) + f(n)，可用主定理分析。
*/

/*
【第2题】分治算法只能采用递归算法实现吗？如果认为是请解释原因；
        如果你认为不是请举出一个实例。

答：
不是。分治算法不一定只能用递归实现，也可以用迭代（非递归）方式实现。

实例1：二分查找的迭代实现
- 递归版本通过函数调用自身实现分治
- 迭代版本使用循环和变量跟踪搜索范围，无需递归

实例2：归并排序的迭代实现（自底向上）
- 递归版本：自顶向下分解数组
- 迭代版本：从大小为1的子数组开始，逐步合并成更大的有序数组
- 具体过程：
  第一轮：合并相邻的1个元素（size=1）
  第二轮：合并相邻的2个元素（size=2）
  第三轮：合并相邻的4个元素（size=4）
  ...直到整个数组有序

实例3：快速排序的迭代实现
- 使用显式栈模拟递归调用栈
- 手动管理待处理的子数组区间

关键区别：
- 递归实现：代码简洁直观，但可能有栈溢出风险
- 迭代实现：空间效率更高（O(1)或O(log n)额外空间），但代码较复杂

结论：分治是一种算法设计思想（策略），递归只是一种实现手段。
      同一分治思想可以用不同方式实现。
*/

/*
【第7题】如何理解快速排序的分治思想？

答：
快速排序的分治思想体现在以下三个步骤：

1. 分解（Partition）：
   - 选择一个基准元素（pivot），通常选第一个、最后一个或随机元素
   - 通过分区操作将数组重新排列：
     * 所有小于pivot的元素放在左边
     * 所有大于pivot的元素放在右边
     * pivot放在最终位置
   - 这样就将原问题分解为两个独立的子问题

2. 解决（Conquer）：
   - 递归地对左半部分（小于pivot的元素）进行快速排序
   - 递归地对右半部分（大于pivot的元素）进行快速排序
   - 基准情况：当子数组长度为0或1时，已经有序，无需处理

3. 合并（Merge）：
   - 快速排序是原地排序，不需要显式的合并步骤
   - 因为partition操作已经确保了pivot左边的元素都小于它，
     右边的元素都大于它，所以左右两部分分别有序后，
     整个数组自然就有序了

快速排序的核心优势：
- 分区操作保证了元素的相对顺序关系
- 平均时间复杂度O(n log n)
- 原地排序，空间复杂度O(log n)（递归栈）
- 实际应用中速度很快（缓存友好）

与归并排序的区别：
- 归并排序：先递归分解，再合并（合并是主要工作）
- 快速排序：先分区（主要工作），再递归处理子问题
- 快速排序不需要额外的合并空间
*/


/*
=============================================================================
第二部分：计算/过程描述题（第3-6题）
=============================================================================
*/

/*
【第3题】已知有序表为(3,5,7,8,11,15,17,22,23,27,29,33)，
        采用二分查找法查找27时所需的比较次数和比较的数。

答：

初始状态：low=0, high=11, mid=(0+11)/2=5
序列：[3,5,7,8,11,15,17,22,23,27,29,33]
索引： 0 1 2 3 4  5  6  7  8  9 10 11

第1次比较：mid=5, a[5]=15
           15 < 27，所以在右半部分查找
           low = mid+1 = 6

第2次比较：low=6, high=11, mid=(6+11)/2=8
           a[8]=23
           23 < 27，继续在右半部分查找
           low = mid+1 = 9

第3次比较：low=9, high=11, mid=(9+11)/2=10
           a[10]=29
           29 > 27，所以在左半部分查找
           high = mid-1 = 9

第4次比较：low=9, high=9, mid=9
           a[9]=27
           27 == 27，查找成功！

结果：共比较4次，依次比较的数为15, 23, 29, 27
*/

/*
【第4题】假设有14个硬币，编号为0~13，其中编号为12的硬币是假币
        （假币的重量比真币重），给出采用天平称量方法找出该假币的过程。

答：

采用三分法（类似伪币问题的分治算法）：

初始：14个硬币 [0,1,2,...,13]，假币编号12（较重）

第1次称量：
- 将14个硬币分成三组：A组[0-4](5个), B组[5-9](5个), C组[10-13](4个)
- 称量 A组 vs B组：两边都是真币，重量相等
- 结论：假币在C组[10,11,12,13]中

第2次称量：
- 将C组4个硬币分成：D组[10,11], E组[12], F组[13]
- 称量 D组[10,11] vs F组[13] + 一个真币（如0号）
- D组都是真币，F组有假币12（较重），所以右边重
- 或者更简单：称量 [10,11] vs [12,13]
- 左边轻右边重（因为12在右边且较重）

第3次称量：
- 在[12,13]中找假币
- 称量 12 vs 13（加一个真币平衡）
- 12号较重，确定12号为假币

或者更优化的方案：
第1次：[0-4](5个) vs [5-9](5个)，平衡，假币在[10-13]
第2次：[10,11] vs [12,13]，右重，假币在[12,13]
第3次：12 vs 13（各加一个真币使数量相等），12重，找到假币

结论：经过3次称量，确定12号硬币是假币。
*/

/*
【第5题】有一个递增有序序列{1,3,5,6,8,10,12}，
        给出查找k=2的插入点的过程。

答：

使用二分查找寻找插入位置：

序列：[1, 3, 5, 6, 8, 10, 12]
索引： 0  1  2  3  4  5   6
目标：k=2

第1次：low=0, high=6, mid=(0+6)/2=3
       a[3]=6 > 2，所以插入点在左半部分
       high = mid-1 = 2

第2次：low=0, high=2, mid=(0+2)/2=1
       a[1]=3 > 2，插入点还在左半部分
       high = mid-1 = 0

第3次：low=0, high=0, mid=0
       a[0]=1 < 2，插入点在右半部分
       low = mid+1 = 1

此时 low=1 > high=0，循环结束
插入点位置 = low = 1

验证：在位置1插入2后，序列变为[1,2,3,5,6,8,10,12]，仍然有序 ✓

结果：k=2应该插入到索引1的位置。
*/

/*
【第6题】有两个长度相同的递增序列a={1,5,8,10}, b={2,3,4,7}，
        给出求所有元素的中位数的过程。

答：

求两个等长有序序列中位数的方法（类似归并过程）：

a: [1, 5, 8, 10]
b: [2, 3, 4, 7]

方法一：归并法
合并后的有序序列：[1, 2, 3, 4, 5, 7, 8, 10]
总元素数 n = 8（偶数）
中位数 = (第4个元素 + 第5个元素) / 2
       = (4 + 5) / 2
       = 4.5

详细归并过程：
i=0, j=0: a[0]=1 < b[0]=2 → 取1，i=1
i=1, j=0: a[1]=5 > b[0]=2 → 取2，j=1
i=1, j=1: a[1]=5 > b[1]=3 → 取3，j=2
i=1, j=2: a[1]=5 > b[2]=4 → 取4，j=3  ← 第4个元素
i=1, j=3: a[1]=5 < b[3]=7 → 取5，i=2    ← 第5个元素
...（后续元素不影响中位数计算）

方法二：二分查找法（更高效，O(log n)）
对于偶数长度n=4，需要找到第n=4小和第n+1=5小的元素

最终答案：中位数为 4.5
*/


/*
=============================================================================
第三部分：编程题C++实现（第8-18题）
=============================================================================
*/

/*
【第8题】给定一个有n(n≥2)个整数的序列，可能含有负整数，
        要求求出其中最大连续子序列的和。
        问题不能采用4.4.5节的最大连续子序列和的方法。
        
        解法：使用分治法（非Kadane算法）
        时间复杂度：O(n log n)
*/
int maxSubArray Divide(vector<int>& nums, int left, int right) {
    if (left == right) return nums[left];
    
    int mid = left + (right - left) / 2;
    
    int leftMax = maxSubArrayDivide(nums, left, mid);
    int rightMax = maxSubArrayDivide(nums, mid + 1, right);
    
    int leftBorderMax = INT_MIN, rightBorderMax = INT_MIN;
    int leftBorderSum = 0, rightBorderSum = 0;
    
    for (int i = mid; i >= left; i--) {
        leftBorderSum += nums[i];
        leftBorderMax = max(leftBorderMax, leftBorderSum);
    }
    
    for (int i = mid + 1; i <= right; i++) {
        rightBorderSum += nums[i];
        rightBorderMax = max(rightBorderMax, rightBorderSum);
    }
    
    int crossMax = leftBorderMax + rightBorderMax;
    
    return max(max(leftMax, rightMax), crossMax);
}

int maxSubArray(vector<int>& nums) {
    if (nums.empty()) return 0;
    return maxSubArrayDivide(nums, 0, nums.size() - 1);
}


/*
【第9题】有一个8×8的棋盘，编号为0~7，对一个特殊方格的位置是(5,6)，
        给出采用I形骨牌覆盖其余全部方格的一种方案。
        
        解法：棋盘覆盖问题（分治法经典应用）
        使用L形骨牌（由3个小方格组成）覆盖棋盘
*/
class ChessBoardCover {
private:
    int** board;
    int size;
    int tileCount = 0;
    
    void cover(int tr, int tc, int dr, int dc, int size) {
        if (size == 1) return;
        
        int t = ++tileCount;
        int s = size / 2;
        
        if (dr < tr + s && dc < tc + s) {
            cover(tr, tc, dr, dc, s);
        } else {
            board[tr + s - 1][tc + s - 1] = t;
            cover(tr, tc, tr + s - 1, tc + s - 1, s);
        }
        
        if (dr < tr + s && dc >= tc + s) {
            cover(tr, tc + s, dr, dc, s);
        } else {
            board[tr + s - 1][tc + s] = t;
            cover(tr, tc + s, tr + s - 1, tc + s, s);
        }
        
        if (dr >= tr + s && dc < tc + s) {
            cover(tr + s, tc, dr, dc, s);
        } else {
            board[tr + s][tc + s - 1] = t;
            cover(tr + s, tc, tr + s, tc + s - 1, s);
        }
        
        if (dr >= tr + s && dc >= tc + s) {
            cover(tr + s, tc + s, dr, dc, s);
        } else {
            board[tr + s][tc + s] = t;
            cover(tr + s, tc + s, tr + s, tc + s, s);
        }
    }

public:
    void solve(int specialRow, int specialCol, int boardSize = 8) {
        size = boardSize;
        board = new int*[size];
        for (int i = 0; i < size; i++) {
            board[i] = new int[size]();
        }
        board[specialRow][specialCol] = -1;
        
        cover(0, 0, specialRow, specialCol, size);
        
        cout << "棋盘覆盖方案（特殊方格标记为-1，其他数字表示骨牌编号）：" << endl;
        for (int i = 0; i < size; i++) {
            for (int j = 0; j < size; j++) {
                cout << board[i][j] << "\t";
            }
            cout << endl;
        }
        
        for (int i = 0; i < size; i++) delete[] board[i];
        delete[] board;
    }
};


/*
【第10题】设计一个分治法求数组a中（长度为n）的第二大的元素。
         时间复杂度：O(n)
*/
pair<int, int> findTopTwo(vector<int>& a, int left, int right) {
    if (left == right) return {a[left], INT_MIN};
    if (right - left == 1) {
        if (a[left] >= a[right]) return {a[left], a[right]};
        else return {a[right], a[left]};
    }
    
    int mid = left + (right - left) / 2;
    auto leftResult = findTopTwo(a, left, mid);
    auto rightResult = findTopTwo(a, mid + 1, right);
    
    vector<int> candidates = {leftResult.first, leftResult.second,
                              rightResult.first, rightResult.second};
    sort(candidates.begin(), candidates.end(), greater<int>());
    
    return {candidates[0], candidates[1]};
}

int findSecondLargest(vector<int>& a) {
    if (a.size() < 2) return INT_MIN;
    auto result = findTopTwo(a, 0, a.size() - 1);
    return result.second;
}


/*
【第11题】设计一个分治法求数组a中元素出现次数第二多的次数。
         
         解法：使用分治+哈希表统计频率，再找第二大频率
*/
map<int, int> countFrequency(vector<int>& a, int left, int right) {
    map<int, int> freq;
    if (left == right) {
        freq[a[left]] = 1;
        return freq;
    }
    if (right - left == 1) {
        freq[a[left]]++;
        freq[a[right]]++;
        return freq;
    }
    
    int mid = left + (right - left) / 2;
    auto leftFreq = countFrequency(a, left, mid);
    auto rightFreq = countFrequency(a, mid + 1, right);
    
    for (auto& p : rightFreq) {
        leftFreq[p.first] += p.second;
    }
    return leftFreq;
}

int findSecondMostFrequent(vector<int>& a) {
    if (a.empty()) return 0;
    
    map<int, int> freq = countFrequency(a, 0, a.size() - 1);
    
    vector<pair<int, int>> freqVec(freq.begin(), freq.end());
    sort(freqVec.begin(), freqVec.end(),
         [](const pair<int,int>& a, const pair<int,int>& b) {
             return a.second > b.second;
         });
    
    if (freqVec.size() >= 2) {
        return freqVec[1].second;
    }
    return 0;
}


/*
【第12题】给定一个含n个整数的序列a，设计一个分治法求前k(1≤k≤n)个
         最小的元素，返回结果的顺序任意。
         
         解法：基于快速选择的分治算法（类似QuickSelect）
         平均时间复杂度：O(n)，最坏O(n²)
*/
vector<int> findKSmallest(vector<int>& a, int k) {
    if (k >= (int)a.size()) return a;
    
    vector<int> result = a;
    quickSelect(result, 0, result.size() - 1, k);
    return vector<int>(result.begin(), result.begin() + k);
}

void quickSelect(vector<int>& a, int left, int right, int k) {
    if (left >= right) return;
    
    int pivotIndex = partition(a, left, right);
    
    if (pivotIndex == k - 1) {
        return;
    } else if (pivotIndex > k - 1) {
        quickSelect(a, left, pivotIndex - 1, k);
    } else {
        quickSelect(a, pivotIndex + 1, right, k);
    }
}

int partition(vector<int>& a, int left, int right) {
    int pivot = a[right];
    int i = left;
    for (int j = left; j < right; j++) {
        if (a[j] <= pivot) {
            swap(a[i], a[j]);
            i++;
        }
    }
    swap(a[i], a[right]);
    return i;
}


/*
【第13题】给定一个整数序列a，设计一个算法判断其中是否存在两个不同的
         元素之和等于给定的整数k。
         
         解法1：分治法（排序+双指针）O(n log n)
         解法2：哈希表法 O(n)
*/
bool hasPairWithSumDivide(vector<int>& a, int k) {
    if (a.size() < 2) return false;
    
    vector<int> sortedA = a;
    sort(sortedA.begin(), sortedA.end());
    
    return hasPairWithSumHelper(sortedA, 0, sortedA.size() - 1, k);
}

bool hasPairWithSumHelper(vector<int>& a, int left, int right, int k) {
    while (left < right) {
        int sum = a[left] + a[right];
        if (sum == k) {
            return true;
        } else if (sum < k) {
            left++;
        } else {
            right--;
        }
    }
    return false;
}

bool hasPairWithSumHash(vector<int>& a, int k) {
    map<int, int> seen;
    for (int num : a) {
        if (seen.count(k - num)) {
            return true;
        }
        seen[num]++;
    }
    return false;
}


/*
【第14题】设有n个互不相同的整数，按递增顺序存放在数组a[0..n-1]中，
         若存在一个下标i(0≤i<n)，使得a[i]=i，设计一个算法以
         O(log n)时间找到这个下标i。
         
         解法：二分查找（利用单调性）
*/
int findFixedPoint(vector<int>& a) {
    int left = 0, right = a.size() - 1;
    
    while (left <= right) {
        int mid = left + (right - left) / 2;
        
        if (a[mid] == mid) {
            return mid;
        } else if (a[mid] < mid) {
            left = mid + 1;
        } else {
            right = mid - 1;
        }
    }
    
    return -1;
}


/*
【第15题】假设递增有序整数数组a中的元素个数为3^m(m>0)，
         模仿二分查找过程设计一个三分查找算法，分析其时间复杂度。
         
         解法：将数组分为三部分进行查找
*/
int ternarySearch(vector<int>& a, int target) {
    return ternarySearchHelper(a, 0, a.size() - 1, target);
}

int ternarySearchHelper(vector<int>& a, int left, int right, int target) {
    if (left > right) return -1;
    
    int third = (right - left) / 3;
    int mid1 = left + third;
    int mid2 = right - third;
    
    if (a[mid1] == target) return mid1;
    if (a[mid2] == target) return mid2;
    
    if (target < a[mid1]) {
        return ternarySearchHelper(a, left, mid1 - 1, target);
    } else if (target > a[mid2]) {
        return ternarySearchHelper(a, mid2 + 1, right, target);
    } else {
        return ternarySearchHelper(a, mid1 + 1, mid2 - 1, target);
    }
}

/*
时间复杂度分析：
每次将搜索范围缩小为原来的1/3
T(n) = T(n/3) + O(1)
根据主定理：T(n) = O(log₃n) = O(log n)

虽然比二分查找的理论比较次数略多，但时间复杂度同阶。
*/


/*
【第16题】给定一个整数序列a，设计一个分治法求最大连续子序列，
         当存在多个最大连续子序列时返回任意一个。
         
         解法：扩展第8题，同时记录子序列的起止位置
*/
struct SubarrayResult {
    int sum;
    int start;
    int end;
};

SubarrayResult maxSubArrayWithIndicesDivide(vector<int>& nums, int left, int right) {
    if (left == right) return {nums[left], left, left};
    
    int mid = left + (right - left) / 2;
    
    SubarrayResult leftResult = maxSubArrayWithIndicesDivide(nums, left, mid);
    SubarrayResult rightResult = maxSubArrayWithIndicesDivide(nums, mid + 1, right);
    
    int leftBorderMax = INT_MIN, leftBorderIdx = mid;
    int rightBorderMax = INT_MIN, rightBorderIdx = mid + 1;
    int leftBorderSum = 0, rightBorderSum = 0;
    
    for (int i = mid; i >= left; i--) {
        leftBorderSum += nums[i];
        if (leftBorderSum > leftBorderMax) {
            leftBorderMax = leftBorderSum;
            leftBorderIdx = i;
        }
    }
    
    for (int i = mid + 1; i <= right; i++) {
        rightBorderSum += nums[i];
        if (rightBorderSum > rightBorderMax) {
            rightBorderMax = rightBorderSum;
            rightBorderIdx = i;
        }
    }
    
    SubarrayResult crossResult = {leftBorderMax + rightBorderMax, 
                                   leftBorderIdx, rightBorderIdx};
    
    if (leftResult.sum >= rightResult.sum && leftResult.sum >= crossResult.sum) {
        return leftResult;
    } else if (rightResult.sum >= leftResult.sum && rightResult.sum >= crossResult.sum) {
        return rightResult;
    } else {
        return crossResult;
    }
}

SubarrayResult maxSubArrayWithIndices(vector<int>& nums) {
    if (nums.empty()) return {0, -1, -1};
    return maxSubArrayWithIndicesDivide(nums, 0, nums.size() - 1);
}


/*
【第17题】寻找旋转排序数组的最小值(LetCode153★)
         假设一个按升序排好序的数组在某一个下标处发生了旋转，
         称之为旋转排序数组。例如，数组{0,1,2,4,5,6,7}可能变成
         {4,5,6,7,0,1,2}。假设数组中不存在重复元素，设计一个
         算法找出其中最小的元素。
         
         解法：二分查找 O(log n)
*/
int findMinInRotatedSortedArray(vector<int>& nums) {
    int left = 0, right = nums.size() - 1;
    
    while (left < right) {
        int mid = left + (right - left) / 2;
        
        if (nums[mid] > nums[right]) {
            left = mid + 1;
        } else {
            right = mid;
        }
    }
    
    return nums[left];
}


/*
【第18题】求逆序对数(LetCode315★★)
         在数组a中的两个数字如果前面一个数字大于后面的数字，
         则这两个数字组成一个逆序对。例如，{a[7]>a[4]}且i<j，
         则{a[i],a[j]}构成一个逆序对。给定一个数组A，设计一个
         算法求出这个数组中逆序对的个数。
         例如，A={4,3,2,1}，逆序对为6个。
         
         解法：基于归并排序的分治法 O(n log n)
*/
long long mergeAndCount(vector<int>& nums, int left, int mid, int right) {
    vector<int> temp(right - left + 1);
    int i = left, j = mid + 1, k = 0;
    long long count = 0;
    
    while (i <= mid && j <= right) {
        if (nums[i] <= nums[j]) {
            temp[k++] = nums[i++];
        } else {
            temp[k++] = nums[j++];
            count += (mid - i + 1);
        }
    }
    
    while (i <= mid) temp[k++] = nums[i++];
    while (j <= right) temp[k++] = nums[j++];
    
    for (int idx = 0; idx < k; idx++) {
        nums[left + idx] = temp[idx];
    }
    
    return count;
}

long long mergeSortAndCount(vector<int>& nums, int left, int right) {
    long long count = 0;
    if (left < right) {
        int mid = left + (right - left) / 2;
        count += mergeSortAndCount(nums, left, mid);
        count += mergeSortAndCount(nums, mid + 1, right);
        count += mergeAndCount(nums, left, mid, right);
    }
    return count;
}

long long findInversePairs(vector<int>& nums) {
    if (nums.empty()) return 0;
    return mergeSortAndCount(nums, 0, nums.size() - 1);
}


/*
=============================================================================
第四部分：测试主程序
=============================================================================
*/
int main() {
    cout << "=========================================" << endl;
    cout << "  算法设计与分析 第4.9节 练习题测试程序" << endl;
    cout << "=========================================\n" << endl;
    
    // 测试第8题：最大连续子序列和（分治法）
    cout << "【第8题】最大连续子序列和（分治法）" << endl;
    vector<int> test8 = {-2, 1, -3, 4, -1, 2, 1, -5, 4};
    cout << "序列: ";
    for (int x : test8) cout << x << " ";
    cout << endl;
    cout << "最大连续子序列和: " << maxSubArray(test8) << endl;
    cout << "预期结果: 6 (子序列[4,-1,2,1])\n" << endl;
    
    // 测试第9题：棋盘覆盖
    cout << "【第9题】棋盘覆盖（特殊方格(5,6)）" << endl;
    ChessBoardCover cb;
    cb.solve(5, 6);
    cout << endl;
    
    // 测试第10题：第二大元素
    cout << "【第10题】求第二大元素" << endl;
    vector<int> test10 = {3, 1, 4, 1, 5, 9, 2, 6};
    cout << "序列: ";
    for (int x : test10) cout << x << " ";
    cout << endl;
    cout << "第二大元素: " << findSecondLargest(test10) << endl;
    cout << "预期结果: 6\n" << endl;
    
    // 测试第11题：出现次数第二多的次数
    cout << "【第11题】出现次数第二多的次数" << endl;
    vector<int> test11 = {1, 2, 2, 3, 3, 3, 4, 4, 4, 4};
    cout << "序列: ";
    for (int x : test11) cout << x << " ";
    cout << endl;
    cout << "第二多出现次数: " << findSecondMostFrequent(test11) << endl;
    cout << "预期结果: 3 (4出现4次，3出现3次)\n" << endl;
    
    // 测试第12题：前k个最小元素
    cout << "【第12题】前k个最小元素" << endl;
    vector<int> test12 = {7, 10, 4, 3, 20, 15};
    int k = 3;
    cout << "序列: ";
    for (int x : test12) cout << x << " ";
    cout << endl;
    cout << "前" << k << "个最小元素: ";
    vector<int> result12 = findKSmallest(test12, k);
    for (int x : result12) cout << x << " ";
    cout << endl;
    cout << endl;
    
    // 测试第13题：两数之和等于k
    cout << "【第13题】是否存在两数之和等于k" << endl;
    vector<int> test13 = {1, 4, 45, 6, 10, -8};
    int target13 = 16;
    cout << "序列: ";
    for (int x : test13) cout << x << " ";
    cout << endl;
    cout << "目标和=" << target13 << ", 是否存在: " 
         << (hasPairWithSumHash(test13, target13) ? "是" : "否") << endl;
    cout << "(6+10=16)\n" << endl;
    
    // 测试第14题：查找固定点
    cout << "【第14题】查找满足a[i]=i的下标" << endl;
    vector<int> test14 = {-10, -5, 0, 3, 7};
    cout << "序列: ";
    for (int x : test14) cout << x << " ";
    cout << endl;
    int fixedPoint = findFixedPoint(test14);
    if (fixedPoint != -1) {
        cout << "找到固定点: a[" << fixedPoint << "] = " << test14[fixedPoint] << endl;
    } else {
        cout << "未找到固定点" << endl;
    }
    cout << endl;
    
    // 测试第15题：三分查找
    cout << "【第15题】三分查找" << endl;
    vector<int> test15 = {1, 3, 5, 7, 9, 11, 13, 15, 17, 19, 21, 23, 25, 27};
    int target15 = 13;
    cout << "序列: ";
    for (int x : test15) cout << x << " ";
    cout << endl;
    cout << "查找" << target15 << ": 位置" << ternarySearch(test15, target15) << endl;
    cout << endl;
    
    // 测试第16题：最大连续子序列（带起止位置）
    cout << "【第16题】最大连续子序列（带起止位置）" << endl;
    vector<int> test16 = {-2, 1, -3, 4, -1, 2, 1, -5, 4};
    SubarrayResult result16 = maxSubArrayWithIndices(test16);
    cout << "序列: ";
    for (int x : test16) cout << x << " ";
    cout << endl;
    cout << "最大和: " << result16.sum 
         << ", 起止位置: [" << result16.start << "," << result16.end << "]" << endl;
    cout << "子序列: ";
    for (int i = result16.start; i <= result16.end; i++) cout << test16[i] << " ";
    cout << endl << endl;
    
    // 测试第17题：旋转数组找最小值
    cout << "【第17题】旋转排序数组找最小值" << endl;
    vector<int> test17 = {4, 5, 6, 7, 0, 1, 2};
    cout << "序列: ";
    for (int x : test17) cout << x << " ";
    cout << endl;
    cout << "最小值: " << findMinInRotatedSortedArray(test17) << endl;
    cout << endl;
    
    // 测试第18题：逆序对计数
    cout << "【第18题】逆序对计数" << endl;
    vector<int> test18_1 = {4, 3, 2, 1};
    vector<int> test18_2 = {1, 2, 3, 4};
    vector<int> test18_3 = {2, 4, 1, 3, 5};
    
    cout << "序列{4,3,2,1}逆序对数: " << findInversePairs(test18_1) << " (预期: 6)" << endl;
    cout << "序列{1,2,3,4}逆序对数: " << findInversePairs(test18_2) << " (预期: 0)" << endl;
    cout << "序列{2,4,1,3,5}逆序对数: " << findInversePairs(test18_3) << " (预期: 3)" << endl;
    
    cout << "\n=========================================" << endl;
    cout << "  所有测试完成！" << endl;
    cout << "=========================================" << endl;
    
    return 0;
}
