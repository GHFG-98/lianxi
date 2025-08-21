import matplotlib.pyplot as plt
import numpy as np
import random
import matplotlib.animation as animation
from matplotlib.colors import LinearSegmentedColormap
import matplotlib

# 设置matplotlib支持中文显示
matplotlib.rcParams['font.sans-serif'] = ['SimHei']  # 用来正常显示中文标签
matplotlib.rcParams['axes.unicode_minus'] = False  # 用来正常显示负号

# 创建自定义颜色映射
colors = [(0.8, 0.8, 0.8), (0.2, 0.8, 0.2), (0.8, 0.2, 0.2), (0.2, 0.2, 0.8)]
cmap_name = 'custom_cmap'
cm = LinearSegmentedColormap.from_list(cmap_name, colors, N=4)

# 全局变量，用于存储算法执行过程中的数组状态
history = []
history_pivots = []
history_ranges = []
history_titles = []
history_descriptions = []  # 添加详细描述

# 分区函数
# 分区函数
def partition(nums, left, right):
    # 选择枢轴（使用中间元素作为枢轴，而不是随机选择）
    pivot_idx = left + (right - left) // 2  # 选择中间元素作为枢轴
    pivot = nums[pivot_idx]
    
    # 记录当前状态
    current_state = nums.copy()
    history.append(current_state)
    history_pivots.append(pivot_idx)
    history_ranges.append((left, right))
    history_titles.append(f"选择枢轴: nums[{pivot_idx}] = {pivot}")
    history_descriptions.append(f"选择中间位置索引 {pivot_idx} 作为枢轴，枢轴值为 {pivot}\n\n接下来我们将围绕这个枢轴值对数组进行分区")
    
    # 将枢轴移到末尾
    nums[pivot_idx], nums[right] = nums[right], nums[pivot_idx]
    
    # 记录交换后的状态
    current_state = nums.copy()
    history.append(current_state)
    history_pivots.append(right)
    history_ranges.append((left, right))
    history_titles.append(f"将枢轴移到末尾: nums[{right}] = {pivot}")
    history_descriptions.append(f"将枢轴元素与数组末尾元素交换，这样做是为了暂时将枢轴移出分区过程\n\n这样在遍历数组时，枢轴不会参与比较和交换，直到最后再将其放回正确位置\n\n现在枢轴值 {pivot} 位于索引 {right} 处")
    
    store_idx = left
    for i in range(left, right):
        if nums[i] > pivot:  # 降序排列，大于枢轴的元素放左边
            nums[i], nums[store_idx] = nums[store_idx], nums[i]
            store_idx += 1
            
            # 记录每次交换后的状态
            current_state = nums.copy()
            history.append(current_state)
            history_pivots.append(right)
            history_ranges.append((left, right))
            history_titles.append(f"交换元素: nums[{i}]和nums[{store_idx-1}]")
            history_descriptions.append(f"当前元素 nums[{i}]={nums[i]} {'大于' if nums[i] > pivot else '小于等于'} 枢轴值 {pivot}\n\n将其与 nums[{store_idx-1}]={nums[store_idx-1]} 交换，并将存储索引加1\n\n这样做的目的是将大于枢轴的元素都移到左侧，小于等于枢轴的元素都移到右侧\n\n当前存储索引为: {store_idx}")
    
    # 将枢轴放到最终位置
    nums[store_idx], nums[right] = nums[right], nums[store_idx]
    
    # 记录最终状态
    current_state = nums.copy()
    history.append(current_state)
    history_pivots.append(store_idx)
    history_ranges.append((left, right))
    history_titles.append(f"枢轴归位: pivot_idx = {store_idx}")
    history_descriptions.append(f"分区完成，将枢轴元素从末尾放回到最终位置 {store_idx}\n\n此时枢轴左侧的所有元素都大于枢轴（降序排列），右侧的所有元素都小于等于枢轴\n\n这样枢轴元素就处于它在排序数组中的正确位置\n\n左侧索引范围: [{left}:{store_idx-1}]\n右侧索引范围: [{store_idx+1}:{right}]")
    
    return store_idx

# 快速选择算法
def quickSelect(nums, left, right, k):
    if left <= right:
        pivot_idx = partition(nums, left, right)
        
        if pivot_idx == k:
            # 记录找到目标的状态
            current_state = nums.copy()
            history.append(current_state)
            history_pivots.append(pivot_idx)
            history_ranges.append((left, right))
            history_titles.append(f"找到第{k+1}大元素: {nums[pivot_idx]}")
            history_descriptions.append(f"枢轴位置 {pivot_idx} 正好等于目标位置 {k}\n\n因此 {nums[pivot_idx]} 就是第 {k+1} 大元素\n\n由于我们使用降序排列，第k+1大的元素正好在索引k的位置\n\n算法执行完毕！")
            return nums[pivot_idx]
        elif pivot_idx > k:
            # 记录在左半部分继续查找的状态
            current_state = nums.copy()
            history.append(current_state)
            history_pivots.append(pivot_idx)
            history_ranges.append((left, pivot_idx-1))
            history_titles.append(f"在左半部分继续查找第{k+1}大元素")
            history_descriptions.append(f"枢轴位置 {pivot_idx} 大于目标位置 {k}\n\n在左半部分 [{left}:{pivot_idx-1}] 继续查找\n\n由于使用降序排列，更大的元素在左侧\n\n目标是找到第 {k+1} 大的元素，它应该位于索引 {k} 处")
            return quickSelect(nums, left, pivot_idx - 1, k)
        else:
            # 记录在右半部分继续查找的状态
            current_state = nums.copy()
            history.append(current_state)
            history_pivots.append(pivot_idx)
            history_ranges.append((pivot_idx+1, right))
            history_titles.append(f"在右半部分继续查找第{k+1}大元素")
            history_descriptions.append(f"枢轴位置 {pivot_idx} 小于目标位置 {k}\n\n在右半部分 [{pivot_idx+1}:{right}] 继续查找\n\n由于使用降序排列，较小的元素在右侧\n\n目标是找到第 {k+1} 大的元素，它应该位于索引 {k} 处")
            return quickSelect(nums, pivot_idx + 1, right, k)
    return -1

# 创建交互式可视化函数
# 创建交互式可视化函数
def create_interactive_visualization(nums, k):
    # 重置历史记录
    global history, history_pivots, history_ranges, history_titles, history_descriptions
    history = []
    history_pivots = []
    history_ranges = []
    history_titles = []
    history_descriptions = []
    
    # 记录初始状态
    history.append(nums.copy())
    history_pivots.append(-1)  # 初始状态没有枢轴
    history_ranges.append((0, len(nums)-1))
    history_titles.append(f"初始数组: 寻找第{k}大元素")
    history_descriptions.append(f"开始在数组 {nums} 中寻找第 {k} 大的元素。\n\n注意我们使用降序排列（大元素在前），所以第 {k} 大元素将位于索引 {k-1} 处。\n\n数组中包含 {len(nums)} 个元素，其中有重复元素。")
    
    # 运行算法
    nums_copy = nums.copy()
    result = quickSelect(nums_copy, 0, len(nums_copy)-1, k-1)
    
    # 创建图形
    global fig, ax, text, current_frame, prev_button, next_button, max_frame
    fig, (ax, text_ax) = plt.subplots(2, 1, figsize=(14, 10), gridspec_kw={'height_ratios': [3, 1]})
    plt.subplots_adjust(bottom=0.2)
    
    # 当前帧索引
    current_frame = [0]
    max_frame = len(history) - 1
    
    # 创建条形图
    bars = ax.bar(range(len(nums)), nums, color='gray')
    
    # 设置坐标轴
    ax.set_xlim(-1, len(nums))
    ax.set_ylim(-1, max(nums) * 1.3)
    ax.set_xticks(range(len(nums)))
    ax.set_title(history_titles[0], fontsize=14, fontweight='bold')
    
    # 文本区域用于显示详细描述
    text_ax.axis('off')
    text = text_ax.text(0.5, 0.5, history_descriptions[0], 
                      ha='center', va='center', fontsize=13, linespacing=1.5,
                      bbox=dict(boxstyle='round', facecolor='wheat', alpha=0.7, pad=1.0))
    
    # 创建按钮
    ax_prev = plt.axes([0.25, 0.05, 0.15, 0.075])
    ax_next = plt.axes([0.6, 0.05, 0.15, 0.075])
    
    prev_button = plt.Button(ax_prev, '上一步 ◀', color='lightgoldenrodyellow')
    next_button = plt.Button(ax_next, '▶ 下一步', color='lightgoldenrodyellow')
    
    def on_prev(event):
        if current_frame[0] > 0:
            update_frame(current_frame[0] - 1)
    
    def on_next(event):
        if current_frame[0] < max_frame:
            update_frame(current_frame[0] + 1)
    
    prev_button.on_clicked(on_prev)
    next_button.on_clicked(on_next)
    
    # 初始化显示
    update_frame(0)
    
    return fig, result

# 更新函数
# 更新函数
def update_frame(frame_idx):
    global ax, text, current_frame, prev_button, next_button, max_frame, k, fig
    
    ax.clear()
    current_nums = history[frame_idx]
    current_pivot = history_pivots[frame_idx]
    current_range = history_ranges[frame_idx]
    
    # 创建颜色列表
    colors = ['lightgray'] * len(current_nums)  # 默认颜色改为浅灰色，更柔和
    
    # 设置当前范围内的颜色
    for i in range(current_range[0], current_range[1] + 1):
        colors[i] = 'lightblue'
    
    # 设置枢轴的颜色
    if current_pivot >= 0:
        colors[current_pivot] = 'red'
    
    # 如果是最后一帧，标记找到的元素
    if frame_idx == len(history) - 1 and "找到第" in history_titles[frame_idx]:
        k_idx = k - 1
        colors[k_idx] = 'green'
    
    # 创建条形图
    bars = ax.bar(range(len(current_nums)), current_nums, color=colors)
    
    # 在条形上方显示数值
    for i, v in enumerate(current_nums):
        ax.text(i, v + 0.1, str(v), ha='center', fontsize=12, fontweight='bold')
        # 在条形下方显示索引
        ax.text(i, -0.5, f"[{i}]", ha='center', fontsize=10)
    
    # 添加索引标记
    if "交换元素" in history_titles[frame_idx]:
        # 提取交换的索引
        title_parts = history_titles[frame_idx].split(":")[1].strip()
        indices = [int(s) for s in title_parts.replace("nums[", "").replace("]", "").split("和")]
        for idx in indices:
            if 0 <= idx < len(current_nums):
                # 在交换的元素上添加箭头标记
                ax.annotate('⬇', xy=(idx, current_nums[idx]+1), xytext=(idx, current_nums[idx]+2),
                           arrowprops=dict(facecolor='black', shrink=0.05),
                           ha='center', va='bottom', fontsize=16)
    
    # 设置坐标轴
    ax.set_xlim(-1, len(current_nums))
    ax.set_ylim(-1, max(current_nums) * 1.3)  # 增加上边界，为箭头留出空间
    ax.set_xticks(range(len(current_nums)))
    ax.set_title(history_titles[frame_idx], fontsize=14, fontweight='bold')
    
    # 添加图例
    from matplotlib.patches import Patch
    legend_elements = [
        Patch(facecolor='lightblue', label='当前处理范围'),
        Patch(facecolor='red', label='枢轴元素'),
        Patch(facecolor='green', label='目标元素(第K大)')
    ]
    ax.legend(handles=legend_elements, loc='upper right')
    
    # 更新文本描述
    text.set_text(history_descriptions[frame_idx])
    
    # 添加步骤计数
    ax.text(0.02, 0.98, f"步骤 {frame_idx+1}/{len(history)}", 
            transform=ax.transAxes, fontsize=12,
            verticalalignment='top', bbox=dict(boxstyle='round', facecolor='wheat', alpha=0.5))
    
    # 更新当前帧索引
    current_frame[0] = frame_idx
    
    # 更新按钮状态
    prev_button.set_active(frame_idx > 0)
    next_button.set_active(frame_idx < max_frame)
    
    fig.canvas.draw_idle()

# 主函数
def main():
    # 设置随机种子，使结果可重现
    random.seed(42)
    
    # 创建示例数组和k值
    # 更多样化的数组，包含重复元素和更大范围的数字
    nums = [9, 3, 7, 5, 6, 4, 8, 2, 5, 10]
    k = 3  # 寻找第3大的元素
    
    print(f"数组: {nums}")
    print(f"寻找第{k}大元素")
    
    # 创建交互式可视化
    fig, result = create_interactive_visualization(nums, k)
    
    print(f"第{k}大元素是: {result}")
    
    # 显示图形
    plt.tight_layout()
    plt.show()

if __name__ == "__main__":
    main()