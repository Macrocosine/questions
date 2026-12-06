# 验证程序

`check.cpp` 直接包含实际的 `../solution.cpp`，不会另写一份 DP 充当待测程序。

独立暴力算法枚举每次操作的所有非空区间，直接修改数组，并在每层计算普通最大子数组和。因此枚举的是至多 `k` 次操作，覆盖区间重叠、嵌套和重复的情况。

检查内容：

- 10 组固定回归，覆盖负乘数、零乘数、空答案、重复区间、`k=0`、`k>n` 等情况；
- 2400 组完整小规模枚举：`n=1..4`，数组元素来自 `{-2,0,3}`，`x∈{-2,-1,0,1,2}`，`k=0..3`；
- 200 组随机对拍：`mt19937` 种子为 `20261206`，`n=1..6`，`k=0..4`，`x=-3..3`，元素为 `-9..9`；
- 两组大数据边界：`n=100000,k=8`，分别验证正乘数下的 `10^17` 和负乘数下的 `10^16` 答案。

从本题目录运行：

```sh
mkdir -p bin
g++ -std=c++17 -O2 -Wall -Wextra tests/check.cpp -o bin/check
./bin/check
```

Windows PowerShell 对应命令：

```powershell
New-Item -ItemType Directory -Force bin | Out-Null
g++ -std=c++17 -O2 -Wall -Wextra tests/check.cpp -o bin/check.exe
.\bin\check.exe
```

若发现不一致，程序输出输入数组、参数、暴力答案和参考实现答案，并以非零状态退出。全部通过后输出测试计数。

样例输入与输出另存于 `samples/`。这是题目草案的验证工具，不是正式评测平台的数据包或输入校验器。
