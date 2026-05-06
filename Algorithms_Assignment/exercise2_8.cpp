/*
 * 算法设计与分析 第3版 第2.8节 练习题 完整答案
 * 主题：递归算法设计技术
 */

#include <iostream>
#include <vector>
#include <string>
using namespace std;

/*
=============================================================================
第一部分：简答题/分析题（第1-7题）
=============================================================================
*/

/*
【第1题】给出以下程序的执行结果。

void fun(int n, int &m) {
    if (n > 1) {
        n--; m--;
        printf("(1)n=%d,m=%d\n", n, m);
        fun(n, m);
        printf("(2)n=%d,m=%d\n", n, m);
    }
}
int main() {
    int n=4, m=4;
    fun(n, m);
    return 0;
}

答：执行结果如下

调用过程分析（关键：m是引用传递，n是值传递）：

main: n=4, m=4

fun(4,4): n>1成立
  n=3, m=3
  输出: (1)n=3,m=3          ← 第1行输出
  调用 fun(3,3)
    fun(3,3): n>1成立
      n=2, m=2
      输出: (1)n=2,m=2       ← 第2行输出
      调用 fun(2,2)
        fun(2,2): n>1成立
          n=1, m=1
          输出: (1)n=1,m=1    ← 第3行输出
          调用 fun(1,1)
            fun(1,1): n>1不成立，直接返回
          返回后输出: (2)n=1,m=1   ← 第4行输出
      返回后输出: (2)n=2,m=1     ← 第5行输出（注意m已被改为1）
  返回后输出: (2)n=3,m=1         ← 第6行输出
返回后输出: (2)n=4,m=1           ← 第7行输出

完整输出：
(1)n=3,m=3
(1)n=2,m=2
(1)n=1,m=1
(2)n=1,m=1
(2)n=2,m=1
(2)n=3,m=1
(2)n=4,m=1

要点：
- n是值传递：每次递归调用有自己的n副本，回溯时恢复原值
- m是引用传递：所有层共享同一个m，修改会影响所有层
*/

/*
【第2题】如何修改第1题中的递归算法fun使得m和n的输出结果相同？

答：

方法一：将n也改为引用传递
void fun(int &n, int &m) {
    if (n > 1) {
        n--; m--;
        printf("(1)n=%d,m=%d\n", n, m);
        fun(n, m);
        printf("(2)n=%d,m=%d\n", n, m);
    }
}
这样n和m都是引用传递，行为一致。

方法二：使用全局变量或静态变量
方法三：在printf时使用当前层的局部n值（但这样无法改变本质）

推荐方法一，最简洁直观。
*/

/*
【第3题】设有以下递归算法，分析fun(8)的返回值是多少。

int fun(int n) {
    if(n < 1) return 0;
    if(n <= 4) return 1;
    return fun(n-1)+fun(n-2)+fun(n-3)+fun(n-4);
}

答：

计算过程（类似四阶斐波那契/Tribonacci变种）：

基础情况：
fun(0) = 0, fun(1) = 1, fun(2) = 1, fun(3) = 1, fun(4) = 1

递推计算：
fun(5) = fun(4)+fun(3)+fun(2)+fun(1) = 1+1+1+1 = 4
fun(6) = fun(5)+fun(4)+fun(3)+fun(2) = 4+1+1+1 = 7
fun(7) = fun(6)+fun(5)+fun(4)+fun(3) = 7+4+1+1 = 13
fun(8) = fun(7)+fun(6)+fun(5)+fun(4) = 13+7+4+1 = 25

答：fun(8) = 25

注：此递归效率极低（指数级），可用动态规划优化到O(n)。
*/

/*
【第4题】分析以下递推式的计算结果。
T(1)=1
T(n)=T(n/2)+T(n/4)+n  当n>1时

答：

使用主定理或递归树分析法：

设 n = 2^k，令 S(k) = T(2^k)

S(0) = T(1) = 1
S(k) = S(k-1) + S(k-2) + 2^k

计算前几项：
S(0) = 1
S(1) = S(0) + S(-1) + 2 = 1 + 0 + 2 = 3 （假设S(<0)=0）
S(2) = S(1) + S(0) + 4 = 3 + 1 + 4 = 8
S(3) = S(2) + S(1) + 8 = 8 + 3 + 8 = 19
...

用主定理近似分析：
T(n) = T(n/2) + T(n/4) + n
这是一个分治递推式，a = 2个递归调用（但规模不同）

递归树分析：
第0层：工作量 = n
第1层：T(n/2)产生 n/2，T(n/4)产生 n/4，共 3n/4
第2层：约 9n/16
...
几何级数求和 ≈ n / (1 - 3/4) = 4n

更精确的分析可得：T(n) = O(n)
实际上 T(n) = Θ(n)
*/

/*
【第5题】分析以下递推式的计算结果。
T(1)=1
T(n)=5T(n/2)+(n·log₂n)²  当n>1时

答：

应用主定理（Master Theorem）：
T(n) = aT(n/b) + f(n)
其中 a=5, b=2, f(n) = (n·log₂n)² = n²·(log₂n)²

计算 n^(log_b a) = n^(log₂5) ≈ n^2.3219

比较 f(n) 与 n^(log_b a)：
f(n) = n²·(log₂n)²
n^(log₂5) ≈ n^2.3219

因为 n^2.3219 比 n²·(log₂n)² 增长更快（多项式 vs 多项式×对数平方）
所以属于主定理情况1：f(n) = O(n^(log_b a - ε))，对某个ε>0

结论：T(n) = Θ(n^(log₂5)) = Θ(n^2.3219...)
即 T(n) ≈ Θ(n^2.32)
*/

/*
【第6题】分析以下递推式的计算结果。
T(1)=1
T(n)=9T(n/3)+n  当n>1时

答：

应用主定理：
a = 9, b = 3, f(n) = n

计算 n^(log_b a) = n^(log₃9) = n²

比较 f(n) = n 与 n²：
f(n) = O(n^(2-ε))，取ε=1

属于主定理情况1：
T(n) = Θ(n^(log_b a)) = Θ(n²)

或者更详细地验证情况1条件：
f(n) = n = O(n^(2-1)) = O(n) ✓

最终结果：T(n) = Θ(n²)
*/

/*
【第7题】分析例2.19中求斐波那契数列第n项的时间复杂度。

答：

例2.19中求斐波那契数列的朴素递归算法：

int fib(int n) {
    if (n <= 1) return n;
    return fib(n-1) + fib(n-2);
}

时间复杂度分析：

该递归形成一颗二叉树，每个节点产生两个子节点（除叶节点外）
总节点数约为 2^n 级别（更精确地是与斐波那契数本身相关）

递推关系：T(n) = T(n-1) + T(n-2) + O(1)
解得：T(n) = Θ(φ^n)，其中 φ = (1+√5)/2 ≈ 1.618（黄金比例）

即时间复杂度为 **O(φ^n) ≈ O(1.618^n)**，是指数级复杂度。

原因：存在大量重复子问题计算。例如fib(5)需要计算fib(3)两次，
fib(4)也需要计算fib(3)，造成大量冗余计算。

改进方案：
1. 记忆化递归（Memoization）：O(n)时间，O(n)空间
2. 动态规划（迭代）：O(n)时间，O(1)空间
3. 矩阵快速幂：O(log n)时间
4. 通项公式（Binet公式）：O(1)时间（需注意精度）
*/


/*
=============================================================================
第二部分：编程题C++实现（第8-15题）
=============================================================================
*/

/*
【第8题】设计一个递归算法，不使用 * 运算符实现两个正整数的相乘，
         可以使用加号、减号或者位移运算符，但用尽可能少的运算符。

解法一：基于加法的递归（俄罗斯农夫乘法思想）
*/
int multiplyRecursive(int a, int b) {
    if (a == 0 || b == 0) return 0;
    if (a == 1) return b;
    if (b == 1) return a;

    if (a < b) return multiplyRecursive(b, a);

    int half = multiplyRecursive(a >> 1, b);

    if (a % 2 == 0) {
        return half + half;
    } else {
        return half + half + b;
    }
}


/*
【第9题】有一个不带头结点的单链表L，
         设计一个算法删除第一个值为x的结点。

数据结构定义：
*/
struct ListNode {
    int val;
    ListNode* next;
    ListNode(int x) : val(x), next(nullptr) {}
};

ListNode* deleteFirstX(ListNode* head, int x) {
    if (head == nullptr) return nullptr;

    if (head->val == x) {
        ListNode* temp = head->next;
        delete head;
        return temp;
    }

    deleteFirstXHelper(head, x);
    return head;
}

void deleteFirstXHelper(ListNode* prev, int x) {
    if (prev->next == nullptr) return;

    if (prev->next->val == x) {
        ListNode* temp = prev->next;
        prev->next = temp->next;
        delete temp;
        return;
    }

    deleteFirstXHelper(prev->next, x);
}


/*
【第10题】有一个不带头结点的单链表L，
          设计一个算法删除所有值为x的结点。
*/
ListNode* deleteAllX(ListNode* head, int x) {
    while (head != nullptr && head->val == x) {
        ListNode* temp = head;
        head = head->next;
        delete temp;
    }

    if (head == nullptr) return nullptr;

    deleteAllXHelper(head, x);
    return head;
}

void deleteAllXHelper(ListNode* prev, int x) {
    if (prev->next == nullptr) return;

    if (prev->next->val == x) {
        ListNode* temp = prev->next;
        prev->next = temp->next;
        delete temp;
        deleteAllXHelper(prev, x);
    } else {
        deleteAllXHelper(prev->next, x);
    }
}


/*
【第11题】假设二叉树采用二叉链存储结构存放，结点值为int类型，
          设计一个递归算法求二叉树r中所有叶子结点值之和。
*/
struct TreeNode {
    int val;
    TreeNode* left;
    TreeNode* right;
    TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
};

int sumLeafNodes(TreeNode* root) {
    if (root == nullptr) return 0;

    if (root->left == nullptr && root->right == nullptr) {
        return root->val;
    }

    return sumLeafNodes(root->left) + sumLeafNodes(root->right);
}


/*
【第12题】二叉树展开为链表(LeetCode114★)
          给定一棵二叉树，设计一个算法原地将它展开为一个单链表。
          要求：展开后的单链表同样使用TreeNode的右指针right表示。
*/
void flatten(TreeNode* root) {
    if (root == nullptr) return;

    flatten(root->left);
    flatten(root->right);

    if (root->left != nullptr) {
        TreeNode* rightmost = root->left;
        while (rightmost->right != nullptr) {
            rightmost = rightmost->right;
        }

        rightmost->right = root->right;
        root->right = root->left;
        root->left = nullptr;
    }
}


/*
【第13题】某数列为{aᵢ|i≥1}，首项a₁=0，
          后续奇数项和偶数项的计算公式分别为：
            a_{2n} = a_{2n-1} + 2
            a_{2n+1} = a_{2n-1} + a_{2n-1}
          设计求数列第n项的递归算法。

数列展开：
a₁ = 0
a₂ = a₁ + 2 = 2
a₃ = a₁ + a₁ = 0
a₄ = a₃ + 2 = 2
a₅ = a₃ + a₃ = 0
a₆ = a₅ + 2 = 2
...

规律：奇数项全为0，偶数项全为2
*/
int sequence(int n) {
    if (n == 1) return 0;

    if (n % 2 == 0) {
        return sequence(n - 1) + 2;
    } else {
        return sequence(n - 2) + sequence(n - 2);
    }
}

int sequenceOptimized(int n) {
    if (n == 1) return 0;
    if (n % 2 == 0) return 2;
    return 0;
}


/*
【第14题】假设一元买一瓶水，两个空瓶换一瓶水，三个瓶盖换一瓶水，
          设计一个算法求n元最多可以得到多少瓶水。

递归思路：
每轮喝完水后得到空瓶和瓶盖，继续兑换
*/
int maxBottles(int money, int emptyBottles = 0, int caps = 0) {
    int total = money;
    int eb = money + emptyBottles;
    int c = money + caps;

    int newFromEB = eb / 2;
    int newFromC = c / 3;
    int newBottles = newFromEB + newFromC;

    if (newBottles == 0) return total;

    return total + maxBottles(newBottles,
                              eb % 2,
                              c % 3);
}


/*
【第15题】从n个不同的球中任意取出m个（不放回，并且0≤m≤n<100），
          设计一个递归算法求有多少种不同取法。

即求组合数 C(n,m)
递推关系：C(n,m) = C(n-1,m-1) + C(n-1,m)
边界条件：C(n,0) = C(n,n) = 1
*/
long long combination(int n, int m) {
    if (m == 0 || m == n) return 1;
    if (m > n) return 0;
    return combination(n - 1, m - 1) + combination(n - 1, m);
}

long long combinationDP(int n, int m) {
    vector<vector<long long>> c(n + 1, vector<long long>(m + 1, 0));

    for (int i = 0; i <= n; i++) {
        for (int j = 0; j <= min(i, m); j++) {
            if (j == 0 || j == i) {
                c[i][j] = 1;
            } else {
                c[i][j] = c[i - 1][j - 1] + c[i - 1][j];
            }
        }
    }
    return c[n][m];
}


/*
=============================================================================
第三部分：测试主程序
=============================================================================

int main() {
    cout << "=========================================" << endl;
    cout << "  算法设计与分析 第2.8节 练习题测试程序" << endl;
    cout << "=========================================\n" << endl;

    // 测试第8题：不用乘号的乘法
    cout << "【第8题】不用*运算符的乘法" << endl;
    cout << "6 × 7 = " << multiplyRecursive(6, 7) << endl;
    cout << "12 × 11 = " << multiplyRecursive(12, 11) << endl;
    cout << "0 × 5 = " << multiplyRecursive(0, 5) << endl;
    cout << endl;

    // 测试第9题：删除第一个值为x的结点
    cout << "【第9题】删除单链表中第一个值为x的结点" << endl;
    ListNode* head9 = new ListNode(1);
    head9->next = new ListNode(2);
    head9->next->next = new ListNode(3);
    head9->next->next->next = new ListNode(2);
    head9->next->next->next->next = new ListNode(4);
    cout << "原始链表: 1->2->3->2->4" << endl;
    cout << "删除第一个2后: ";
    head9 = deleteFirstX(head9, 2);
    ListNode* p = head9;
    while (p) { cout << p->val; if(p->next) cout << "->"; p = p->next; }
    cout << endl << endl;

    // 测试第10题：删除所有值为x的结点
    cout << "【第10题】删除单链表中所有值为x的结点" << endl;
    ListNode* head10 = new ListNode(1);
    head10->next = new ListNode(2);
    head10->next->next = new ListNode(2);
    head10->next->next->next = new ListNode(3);
    head10->next->next->next->next = new ListNode(2);
    head10->next->next->next->next->next = new ListNode(4);
    cout << "原始链表: 1->2->2->3->2->4" << endl;
    cout << "删除所有2后: ";
    head10 = deleteAllX(head10, 2);
    p = head10;
    while (p) { cout << p->val; if(p->next) cout << "->"; p = p->next; }
    cout << endl << endl;

    // 测试第11题：求二叉树叶子结点值之和
    cout << "【第11题】二叉树叶子结点值之和" << endl;
    /*
         1
        / \
       2   3
      / \   \
     4   5   6
    叶子结点: 4, 5, 6 → 和 = 15
    */
    TreeNode* root11 = new TreeNode(1);
    root11->left = new TreeNode(2);
    root11->right = new TreeNode(3);
    root11->left->left = new TreeNode(4);
    root11->left->right = new TreeNode(5);
    root11->right->right = new TreeNode(6);
    cout << "叶子结点和: " << sumLeafNodes(root11) << " (预期: 15)" << endl;
    cout << endl;

    // 测试第12题：二叉树展开为链表
    cout << "【第12题】二叉树展开为链表(LeetCode114)" << endl;
    /*
         1
        / \
       2   5
      / \   \
     3   4   6
    展开后: 1->2->3->4->5->6
    */
    TreeNode* root12 = new TreeNode(1);
    root12->left = new TreeNode(2);
    root12->right = new TreeNode(5);
    root12->left->left = new TreeNode(3);
    root12->left->right = new TreeNode(4);
    root12->right->right = new TreeNode(6);
    flatten(root12);
    cout << "展开后的链表: ";
    TreeNode* q = root12;
    while (q) { cout << q->val; if(q->right) cout << "->"; q = q->right; }
    cout << " (预期: 1->2->3->4->5->6)" << endl;
    cout << endl;

    // 测试第13题：特殊数列
    cout << "【第13题】特殊数列第n项" << endl;
    cout << "a[1]=" << sequence(1) << ", a[2]=" << sequence(2)
         << ", a[3]=" << sequence(3) << ", a[4]=" << sequence(4)
         << ", a[5]=" << sequence(5) << ", a[6]=" << sequence(6) << endl;
    cout << "(规律: 奇数项=0, 偶数项=2)\n" << endl;

    // 测试第14题：换水瓶问题
    cout << "【第14题】换水瓶问题" << endl;
    cout << "10元最多喝水: " << maxBottles(10) << " 瓶" << endl;
    cout << "20元最多喝水: " << maxBottles(20) << " 瓶" << endl;
    cout << "5元最多喝水: " << maxBottles(5) << " 瓶\n" << endl;

    // 测试第15题：组合数
    cout << "【第15题】组合数C(n,m)" << endl;
    cout << "C(5,2) = " << combination(5, 2) << " (预期: 10)" << endl;
    cout << "C(10,3) = " << combination(10, 3) << " (预期: 120)" << endl;
    cout << "C(6,0) = " << combination(6, 0) << " (预期: 1)" << endl;
    cout << "C(6,6) = " << combination(6, 6) << " (预期: 1)" << endl;

    cout << "\n=========================================" << endl;
    cout << "  所有测试完成！" << endl;
    cout << "=========================================" << endl;

    return 0;
}
*/
