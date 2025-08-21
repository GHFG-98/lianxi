# 输入处理：n表示字符串数量，m表示每个字符串的长度
n, m = map(int, input().split())
# 读取n个字符串
lst = input().split()

# 初始化统计数组：
# one[i] 记录第i个字符串中'1'的数量
one = [0] * n
# con[i] 记录第i个字符串中最长连续'1'的长度
con = [0] * n
# zero[i] 记录第i个字符串中所有'0'的位置
zero = [[] for _ in range(n)]

for i in range(n):
    s = lst[i]  # 获取第i个字符串
    # 遍历字符串的每个字符
    for j in range(m):
        if s[j] == '1':
            one[i] += 1  # 统计'1'的数量
        else:
            zero[i].append(j)  # 记录'0'的位置

    # 计算最长连续'1'的长度
    j = 0
    while j < m:
        if s[j] == '0':
            j += 1
            continue  # 跳过'0'
        # 找到连续'1'的结束位置
        k = j + 1
        while k < m and s[k] == '1':
            k += 1
        # 更新最大连续长度
        con[i] = max(con[i], k - j)
        j = k

# 创建索引列表并排序
# 排序规则：
# 1. '1'的数量降序
# 2. 最长连续'1'长度降序
# 3. '0'的位置升序
# 4. 原始索引升序
a = list(range(n))
a.sort(key=lambda x: (-one[x], -con[x], [-z for z in zero[x]], x))

# 输出排序后的结果(索引从1开始)
print(*[x + 1 for x in a])
