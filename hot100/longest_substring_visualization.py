import matplotlib.pyplot as plt
import matplotlib.patches as patches
from matplotlib.widgets import Button, TextBox
import time
import copy

class LongestSubstringVisualizer:
    def __init__(self, s):
        self.initial_s = s # Store the initial string
        self.s = self.initial_s
        self.n = len(s)
        self.fig, self.ax = plt.subplots(figsize=(12, 7))
        plt.subplots_adjust(bottom=0.2) # 为按钮留出空间
        plt.rcParams['font.sans-serif'] = ['SimHei']
        plt.rcParams['axes.unicode_minus'] = False
        self.timer = None
        self.auto_run = False
        self.history = [] # 添加历史记录列表
        self.text_box = None # Placeholder for the TextBox widget
        self.reset()

    def reset(self, event=None, new_s=None):
        # Update string if a new one is provided
        if new_s is not None and new_s != self.s:
            self.s = new_s
            self.n = len(self.s)
            print(f"使用新字符串: '{self.s}'")
        elif new_s is None and self.s != self.initial_s: # Resetting without new input, revert to initial
             self.s = self.initial_s
             self.n = len(self.s)
             print(f"重置为初始字符串: '{self.s}'")

        self.char_set = set()
        self.left = 0
        self.right = -1 # 初始化右指针在开始之前
        self.max_length = 0
        self.current_step = 0
        self.action_log = "初始化"
        self.done = False
        self.history = [] # 重置时清空历史
        if self.timer:
            self.timer.stop()
            self.timer = None
        self.auto_run = False
        self._save_state() # 保存初始状态
        self.update_plot()

    def _save_state(self):
        """Helper method to save the current state."""
        state = {
            'char_set': copy.deepcopy(self.char_set),
            'left': self.left,
            'right': self.right,
            'max_length': self.max_length,
            'current_step': self.current_step,
            'action_log': self.action_log,
            'done': self.done
        }
        self.history.append(state)

    def update_plot(self):
        self.ax.clear()
        self.ax.set_xlim(-1, self.n)
        self.ax.set_ylim(-2, 3)
        self.ax.set_xticks(range(self.n))
        self.ax.set_xticklabels(list(self.s))
        self.ax.set_yticks([])
        title = f'步骤 {self.current_step}: {self.action_log}'
        if self.done:
            title += f' | 遍历完成，最终最大长度: {self.max_length}'
        self.ax.set_title(title)

        # 显示字符串
        for i, char in enumerate(self.s):
            self.ax.text(i, 1.5, char, ha='center', va='center', fontsize=16)

        # 显示滑动窗口
        if 0 <= self.left <= self.right < self.n:
            window_rect = patches.Rectangle((self.left - 0.5, 1.2), self.right - self.left + 1, 0.6,
                                            linewidth=1, edgecolor='r', facecolor='none', linestyle='--')
            self.ax.add_patch(window_rect)
            self.ax.text(self.left, 0.8, 'L', ha='center', va='center', color='blue', fontsize=14)
            self.ax.text(self.right, 0.8, 'R', ha='center', va='center', color='green', fontsize=14)
        elif self.right >= 0: # 处理刚开始移动R指针的情况
             self.ax.text(self.right, 0.8, 'R', ha='center', va='center', color='green', fontsize=14)

        # 显示当前窗口字符集合
        set_str = '{' + ', '.join(sorted(list(self.char_set))) + '}'
        self.ax.text(self.n / 2 - 0.5, 0, f'当前窗口字符: {set_str}', ha='center', va='center', fontsize=12)

        # 显示最大长度
        self.ax.text(self.n / 2 - 0.5, -1, f'最大长度: {self.max_length}', ha='center', va='center', fontsize=12)

        plt.draw() # 更新画布

    def next_step(self, event=None):
        if self.done:
            return

        # 保存进入此步骤之前的状态，以便回退
        # 注意：我们在状态改变 *之前* 保存，这样 prev_step 恢复的是上一步执行 *完成* 后的状态
        # 但为了简单起见，我们可以在步骤开始时保存，prev_step 恢复到上一步的 *开始* 状态
        # 这里选择在步骤开始时保存当前状态，prev_step将回退到这一步的开始
        # 如果历史记录不为空，并且当前状态与最后一个状态不同，则保存（避免重复保存相同状态）
        # 或者更简单：总是在 next_step 开始时保存状态，除了第一次（由 reset 保存）
        if self.current_step > 0:
             self._save_state()

        self.current_step += 1

        # 尝试移动右指针
        if self.right + 1 < self.n:
            self.right += 1
            current_char = self.s[self.right]
            self.action_log = f"右指针移动到索引 {self.right} ('{current_char}')"
            self.update_plot()
            time.sleep(0.1) # 短暂暂停以便观察指针移动

            # 检查重复
            while current_char in self.char_set:
                self.action_log = f"发现重复字符 '{current_char}'. 左指针右移, 移除 '{self.s[self.left]}'"
                self.char_set.remove(self.s[self.left])
                self.left += 1
                self.update_plot()
                time.sleep(0.5) # 暂停以便观察左指针移动

            # 添加新字符
            self.action_log = f"将 '{current_char}' 加入集合"
            self.char_set.add(current_char)
            self.update_plot()
            time.sleep(0.5) # 暂停以便观察集合变化

            # 更新最大长度
            new_length = self.right - self.left + 1
            if new_length > self.max_length:
                 self.action_log = f"更新最大长度: {new_length}"
                 self.max_length = new_length
            else:
                self.action_log = f"当前长度 {new_length}, 未超过最大长度 {self.max_length}"
            self.update_plot()

        else:
            # 已经遍历完所有字符
            self.action_log = f"遍历完成"
            self.done = True
            self._save_state() # 保存最终状态
            self.update_plot()
            if self.timer:
                self.timer.stop()
                self.auto_run = False

    def prev_step(self, event=None):
        """Go back to the previous state."""
        if len(self.history) <= 1: # 至少需要初始状态和当前状态才能回退
            print("无法回退，已在初始状态或只有一个状态")
            return

        # 如果正在自动运行，则停止
        if self.auto_run:
            self.toggle_auto(None)

        # 移除当前状态，获取上一个状态
        self.history.pop() # Remove current state
        if not self.history:
             print("历史记录为空，无法回退") # 理论上不应发生，因为上面有检查
             self.reset() # 回到初始状态以防万一
             return

        prev_state = self.history[-1] # Get the last state which is now the previous one

        # 恢复状态
        self.char_set = copy.deepcopy(prev_state['char_set'])
        self.left = prev_state['left']
        self.right = prev_state['right']
        self.max_length = prev_state['max_length']
        self.current_step = prev_state['current_step']
        self.action_log = prev_state['action_log']
        self.done = prev_state['done'] # 恢复完成状态也很重要

        print(f"回退到步骤 {self.current_step}")
        self.update_plot()

    def toggle_auto(self, event):
        if self.done:
            return
        if self.auto_run:
            if self.timer:
                self.timer.stop()
            self.auto_run = False
            print("自动运行已停止")
        else:
            self.auto_run = True
            print("自动运行已启动")
            # 创建并启动定时器
            self.timer = self.fig.canvas.new_timer(interval=1000) # 1秒间隔
            self.timer.add_callback(self.auto_step)
            self.timer.start()

    def auto_step(self):
        if not self.auto_run or self.done:
            if self.timer:
                self.timer.stop()
            return
        self.next_step()

    def submit_new_string(self, text):
        """Callback function for TextBox submission."""
        if self.auto_run:
            self.toggle_auto(None) # Stop auto run if active
        self.reset(new_s=text)

    def run(self):
        # 添加按钮 - 调整位置以容纳新按钮
        ax_prev = plt.axes([0.48, 0.05, 0.1, 0.075]) # 新增：上一步按钮位置
        ax_auto = plt.axes([0.59, 0.05, 0.1, 0.075]) # 自动/暂停按钮位置
        ax_reset = plt.axes([0.7, 0.05, 0.1, 0.075]) # 重置按钮位置
        ax_next = plt.axes([0.81, 0.05, 0.1, 0.075]) # 下一步按钮位置

        btn_prev = Button(ax_prev, '上一步') # 新增
        btn_reset = Button(ax_reset, '重置')
        btn_next = Button(ax_next, '下一步')
        btn_auto = Button(ax_auto, '自动/暂停')

        btn_prev.on_clicked(self.prev_step) # 新增
        btn_reset.on_clicked(self.reset)
        btn_next.on_clicked(self.next_step)
        btn_auto.on_clicked(self.toggle_auto)

        # Add TextBox for input
        ax_box = plt.axes([0.1, 0.05, 0.3, 0.075])
        self.text_box = TextBox(ax_box, '输入字符串:', initial=self.s)
        self.text_box.on_submit(self.submit_new_string)

        self.update_plot() # 初始绘图
        plt.show()

# 示例字符串
input_string = "abcabcbb"
vis = LongestSubstringVisualizer(input_string)
vis.run()