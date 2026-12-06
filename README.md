# questions

算法题草案、参考题解和可复现的验证代码。

| 编号 | 题目 | 内容 |
| --- | --- | --- |
| 001 | 叠乘后的最大子数组和 | [题面](problems/001-overlapping-interval-multiplication/PROBLEM.md) · [参考题解](problems/001-overlapping-interval-multiplication/EDITORIAL.md) · [C++17 实现](problems/001-overlapping-interval-multiplication/solution.cpp) |

## 首题规则

给定数组和固定整数 `x`，至多进行 `k` 次操作，每次将一个非空连续区间中的所有元素乘以 `x`。区间可以重叠，同一区间也可以重复选取。求操作后最大的连续子数组和，允许选择空子数组。

参考算法记录“已经开始的操作次数、当前仍覆盖该位置的操作次数”，时间复杂度为 `O(nk²)`，DP 额外空间为 `O(k²)`。完整论证见题解。

## 运行与验证

需要支持 C++17 的 GCC 或 Clang。进入首题目录：

```text
cd problems/001-overlapping-interval-multiplication
```

Linux / macOS：

```sh
mkdir -p bin
g++ -std=c++17 -O2 -Wall -Wextra solution.cpp -o bin/solution
./bin/solution < samples/sample.in
g++ -std=c++17 -O2 -Wall -Wextra tests/check.cpp -o bin/check
./bin/check
```

Windows PowerShell：

```powershell
New-Item -ItemType Directory -Force bin | Out-Null
g++ -std=c++17 -O2 -Wall -Wextra solution.cpp -o bin/solution.exe
Get-Content samples/sample.in | .\bin\solution.exe
g++ -std=c++17 -O2 -Wall -Wextra tests/check.cpp -o bin/check.exe
.\bin\check.exe
```

验证程序直接调用参考实现，与枚举操作区间的独立暴力算法比较，另有大数据边界检查。详见 [验证说明](problems/001-overlapping-interval-multiplication/tests/README.md)。

## 来源与定位

Macrocosine 在讨论 [Codeforces 1155D — Beautiful Array](https://codeforces.com/problemset/problem/1155/D) 时提出了“至多 k 次、允许重叠”的扩展，随后与 Codex 共同整理题面、算法和验证程序。

这是可公开讨论和继续打磨的题目草案；尚未证明其题意或算法具有首创性，也未声称参考算法是最优复杂度或题目已被任何比赛采用。

本仓库通过 GitHub 在 Windows 和 macOS 间同步，编译产物放入 `bin/`，不提交到仓库。

## 许可

题面、题解和代码均采用 [MIT License](LICENSE)。
