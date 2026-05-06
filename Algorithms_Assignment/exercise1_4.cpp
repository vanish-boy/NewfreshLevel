/*
 * 算法设计与分析 第3版 第1.4节 练习题 完整答案
 */

#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <map>
#include <queue>
using namespace std;

/*
=============================================================================
第一部分：简答题/设计题
=============================================================================
*/

/*
【第10题】采用 vector<string> 类型的容器 strs 存放一系列的单词，
         按字典序从大到小输出所有单词出现的次数。

答：
解题步骤：
1. 使用 map<string, int> 统计每个单词的出现频率（遍历vector一次）
2. 将map中的键值对提取到 vector<pair<string,int>> 中
3. 按字典序从大到小排序（降序）
4. 遍历输出

时间复杂度分析：
- 统计频率：O(n)
- 排序：O(m log m)，其中m为不同单词的数量
- 总体：O(n + m log m)

空间复杂度：O(m)
*/


/*
【第11题】设计一种好的数据结构，尽可能高效地实现以下功能：
         (1) 插入若干个整数序列；
         (2) 获得该序列的中位数。

答：

方案一：使用两个堆（最优方案）
数据结构：一个最大堆(存较小的一半数) + 一个最小堆(存较大的一半数)

实现原理：
- 最大堆 maxHeap：存储序列中较小的那一半元素，堆顶是这部分的最大值
- 最小堆 minHeap：存储序列中较大的那一半元素，堆顶是这部分的最小值
- 保持两个堆的大小平衡（差值不超过1）
- 中位数 = 较大堆的堆顶（奇数个元素）或两堆顶的平均值（偶数个）

插入操作 O(log n)：
1. 若maxHeap为空或num <= maxHeap.top()，插入maxHeap
2. 否则插入minHeap
3. 平衡两个堆的大小（若差>1，将多的一边堆顶移到另一边）

获取中位数 O(1)：
- 奇数个：返回元素较多的那个堆的堆顶
- 偶数个：返回两个堆顶的平均值

总空间复杂度：O(n)

方案二：有序数组 + 二分查找插入
- 使用 vector + sort 或 multiset
- 插入：O(n)（数组）或 O(log n)（平衡二叉树）
- 获取中位数：O(1)

推荐方案一（双堆法），因为插入和查询都更高效。
*/


/*
=============================================================================
第二部分：编程题C++实现
=============================================================================
*/

/*
【第10题】统计单词出现次数并按字典序从大到小输出
*/
void countWordsByDictOrder(vector<string>& strs) {
    map<string, int> wordCount;
    
    for (const string& word : strs) {
        wordCount[word]++;
    }
    
    vector<pair<string, int>> sortedWords(wordCount.begin(), wordCount.end());
    
    sort(sortedWords.begin(), sortedWords.end(),
         [](const pair<string,int>& a, const pair<string,int>& b) {
             return a.first > b.first;
         });
    
    cout << "【第10题】单词出现次数（字典序降序）：" << endl;
    for (auto& p : sortedWords) {
        cout << p.first << ": " << p.second << "次" << endl;
    }
    cout << endl;
}


/*
【第11题】使用双堆法高效维护中位数
*/
class MedianFinder {
private:
    priority_queue<int> maxHeap;
    priority_queue<int, vector<int>, greater<int>> minHeap;

public:
    void insert(int num) {
        if (maxHeap.empty() || num <= maxHeap.top()) {
            maxHeap.push(num);
        } else {
            minHeap.push(num);
        }
        
        if (maxHeap.size() > minHeap.size() + 1) {
            minHeap.push(maxHeap.top());
            maxHeap.pop();
        } else if (minHeap.size() > maxHeap.size()) {
            maxHeap.push(minHeap.top());
            minHeap.pop();
        }
    }

    double getMedian() {
        if (maxHeap.size() == minHeap.size()) {
            return (maxHeap.top() + minHeap.top()) / 2.0;
        }
        return maxHeap.top();
    }

    void insertSequence(vector<int>& nums) {
        for (int num : nums) {
            insert(num);
        }
    }
};


/*
=============================================================================
第三部分：测试主程序
=============================================================================

int main() {
    cout << "=========================================" << endl;
    cout << "  算法设计与分析 第1.4节 练习题测试程序" << endl;
    cout << "=========================================\n" << endl;
    
    // 测试第10题
    cout << "【第10题】单词频率统计" << endl;
    vector<string> words = {"apple", "banana", "apple", "orange", 
                            "banana", "apple", "grape", "banana"};
    cout << "原始单词序列: ";
    for (string& w : words) cout << w << " ";
    cout << endl << endl;
    
    countWordsByDictOrder(words);
    
    // 测试第11题
    cout << "【第11题】双堆法求中位数" << endl;
    MedianFinder mf;
    
    vector<int> seq1 = {1, 2, 3};
    mf.insertSequence(seq1);
    cout << "序列{1,2,3}的中位数: " << mf.getMedian() 
         << " (预期: 2)" << endl;
    
    MedianFinder mf2;
    vector<int> seq2 = {1, 2, 3, 4};
    mf2.insertSequence(seq2);
    cout << "序列{1,2,3,4}的中位数: " << mf2.getMedian() 
         << " (预期: 2.5)" << endl;
    
    MedianFinder mf3;
    vector<int> seq3 = {5, 2, 8, 1, 9, 3};
    mf3.insertSequence(seq3);
    cout << "序列{5,2,8,1,9,3}的中位数: " << mf3.getMedian()
         << " (预期: 4)" << endl;
    
    cout << "\n=========================================" << endl;
    cout << "  所有测试完成！" << endl;
    cout << "=========================================" << endl;
    
    return 0;
}
*/
