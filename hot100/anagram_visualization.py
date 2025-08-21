import tkinter as tk
from tkinter import ttk, font, messagebox, scrolledtext
from collections import Counter
import time

class AnagramVisualizer:
    def __init__(self, master):
        self.master = master
        master.title("字母异位词查找可视化 (滑动窗口)")
        master.geometry("800x600")

        # --- 样式 --- 
        self.style = ttk.Style()
        self.style.theme_use('clam') # 使用一个现代主题
        self.default_font = font.nametofont("TkDefaultFont")
        self.default_font.configure(size=11)
        self.bold_font = font.Font(family=self.default_font['family'], size=11, weight='bold')
        self.code_font = font.Font(family="Courier New", size=12)
        self.highlight_font = font.Font(family="Courier New", size=12, weight='bold')

        self.style.configure('TLabel', font=self.default_font)
        self.style.configure('TButton', font=self.default_font, padding=5)
        self.style.configure('TEntry', font=self.default_font, padding=5)

        # --- 状态变量 --- 
        self.s = ""
        self.p = ""
        self.s_len = 0
        self.p_len = 0
        self.p_count = Counter()
        self.s_count = Counter()
        self.results = [] 
        self.steps = [] # 存储每一步的状态
        self.current_step_index = -1
        self.is_running = False
        self.auto_play_id = None

        # --- 界面布局 --- 
        # 输入区
        input_frame = ttk.Frame(master, padding="10")
        input_frame.pack(fill=tk.X)

        ttk.Label(input_frame, text="主字符串 (s):").grid(row=0, column=0, padx=5, pady=5, sticky=tk.W)
        self.s_entry = ttk.Entry(input_frame, width=40)
        self.s_entry.grid(row=0, column=1, padx=5, pady=5, sticky=tk.EW)
        self.s_entry.insert(0, "cbaebabacd") # 默认值

        ttk.Label(input_frame, text="模式字符串 (p):").grid(row=1, column=0, padx=5, pady=5, sticky=tk.W)
        self.p_entry = ttk.Entry(input_frame, width=40)
        self.p_entry.grid(row=1, column=1, padx=5, pady=5, sticky=tk.EW)
        self.p_entry.insert(0, "abc") # 默认值

        input_frame.columnconfigure(1, weight=1)

        # 控制按钮区
        control_frame = ttk.Frame(master, padding="10")
        control_frame.pack(fill=tk.X)

        self.reset_button = ttk.Button(control_frame, text="重置/开始", command=self.reset_algorithm)
        self.reset_button.pack(side=tk.LEFT, padx=5)

        self.prev_button = ttk.Button(control_frame, text="上一步", command=self.prev_step, state=tk.DISABLED)
        self.prev_button.pack(side=tk.LEFT, padx=5)

        self.next_button = ttk.Button(control_frame, text="下一步", command=self.next_step, state=tk.DISABLED)
        self.next_button.pack(side=tk.LEFT, padx=5)

        self.auto_button = ttk.Button(control_frame, text="自动执行", command=self.toggle_auto_play, state=tk.DISABLED)
        self.auto_button.pack(side=tk.LEFT, padx=5)

        # 可视化显示区
        display_frame = ttk.Frame(master, padding="10")
        display_frame.pack(fill=tk.BOTH, expand=True)

        # 主字符串显示
        ttk.Label(display_frame, text="主字符串 (s) 及滑动窗口:", font=self.bold_font).pack(anchor=tk.W, pady=(0, 5))
        self.s_display = tk.Text(display_frame, height=3, wrap=tk.NONE, font=self.code_font, relief=tk.SOLID, borderwidth=1)
        self.s_display.pack(fill=tk.X)
        self.s_display.tag_configure("highlight", background="yellow", font=self.highlight_font)
        self.s_display.tag_configure("normal", font=self.code_font)
        self.s_display.configure(state=tk.DISABLED)

        # 字符计数显示
        count_frame = ttk.Frame(display_frame, padding=(0, 10, 0, 0))
        count_frame.pack(fill=tk.X)

        ttk.Label(count_frame, text="模式 P 字符计数:", font=self.bold_font).grid(row=0, column=0, sticky=tk.NW, padx=(0, 20))
        self.p_count_display = scrolledtext.ScrolledText(count_frame, height=5, width=30, wrap=tk.WORD, font=self.code_font, relief=tk.SOLID, borderwidth=1)
        self.p_count_display.grid(row=1, column=0, sticky=tk.NSEW, padx=(0, 20))
        self.p_count_display.configure(state=tk.DISABLED)

        ttk.Label(count_frame, text="当前窗口 S 字符计数:", font=self.bold_font).grid(row=0, column=1, sticky=tk.NW)
        self.s_count_display = scrolledtext.ScrolledText(count_frame, height=5, width=30, wrap=tk.WORD, font=self.code_font, relief=tk.SOLID, borderwidth=1)
        self.s_count_display.grid(row=1, column=1, sticky=tk.NSEW)
        self.s_count_display.configure(state=tk.DISABLED)

        count_frame.columnconfigure(0, weight=1)
        count_frame.columnconfigure(1, weight=1)

        # 状态/结果显示
        status_frame = ttk.Frame(display_frame, padding=(0, 10, 0, 0))
        status_frame.pack(fill=tk.BOTH, expand=True)

        ttk.Label(status_frame, text="状态信息:", font=self.bold_font).pack(anchor=tk.W)
        self.status_label = ttk.Label(status_frame, text="请点击 '重置/开始'", wraplength=750, justify=tk.LEFT)
        self.status_label.pack(anchor=tk.W, pady=5)

        ttk.Label(status_frame, text="找到的索引:", font=self.bold_font).pack(anchor=tk.W)
        self.result_display = scrolledtext.ScrolledText(status_frame, height=4, wrap=tk.WORD, font=self.code_font, relief=tk.SOLID, borderwidth=1)
        self.result_display.pack(fill=tk.X)
        self.result_display.configure(state=tk.DISABLED)

    def reset_algorithm(self):
        if self.auto_play_id:
            self.master.after_cancel(self.auto_play_id)
            self.auto_play_id = None
            self.auto_button.config(text="自动执行")
            self.is_running = False

        self.s = self.s_entry.get()
        self.p = self.p_entry.get()
        self.s_len = len(self.s)
        self.p_len = len(self.p)

        if not self.s or not self.p:
            messagebox.showerror("错误", "主字符串和模式字符串不能为空")
            return
        if self.s_len < self.p_len:
            messagebox.showinfo("提示", "主字符串长度小于模式字符串，无法找到字母异位词")
            self.clear_visualization()
            self._update_button_states()
            return

        self.p_count = Counter(self.p)
        self.s_count = Counter()
        self.results = []
        self.steps = []
        self.current_step_index = -1

        # --- 生成步骤 --- 
        # 初始状态
        self.steps.append({
            'window_start': -1, 
            'window_end': -1,
            's_count': Counter(),
            'status': f"初始化: 模式 P 长度 = {self.p_len}, 主字符串 S 长度 = {self.s_len}. 计算 P 的字符频率。",
            'results': []
        })

        # 计算第一个窗口
        current_s_count = Counter(self.s[:self.p_len])
        status_init = f"处理第一个窗口 S[0..{self.p_len-1}]: '{self.s[:self.p_len]}'. 计算窗口内字符频率。"
        self.steps.append({
            'window_start': 0,
            'window_end': self.p_len - 1,
            's_count': current_s_count.copy(),
            'status': status_init,
            'results': []
        })

        # 检查第一个窗口
        current_results = []
        status_check = f"比较窗口 S[0..{self.p_len-1}] 的频率与 P 的频率。"
        if current_s_count == self.p_count:
            current_results.append(0)
            status_check += " 匹配! 找到索引 0。"
        else:
            status_check += " 不匹配。"
        self.steps.append({
            'window_start': 0,
            'window_end': self.p_len - 1,
            's_count': current_s_count.copy(),
            'status': status_check,
            'results': current_results[:]
        })

        # 滑动窗口
        for i in range(self.p_len, self.s_len):
            window_start = i - self.p_len + 1
            window_end = i
            char_out = self.s[i - self.p_len]
            char_in = self.s[i]
            
            # 更新计数 (先记录更新前的状态)
            status_slide = f"窗口滑动: 移除 S[{i - self.p_len}]='{char_out}', 添加 S[{i}]='{char_in}'. 更新窗口 S[{window_start}..{window_end}]: '{self.s[window_start:window_end+1]}'."
            self.steps.append({
                'window_start': window_start -1, # 指向旧窗口，方便理解移除
                'window_end': window_end -1,
                's_count': current_s_count.copy(),
                'status': status_slide + " (更新前)",
                'results': current_results[:]
            })

            current_s_count[char_out] -= 1
            if current_s_count[char_out] == 0:
                del current_s_count[char_out]
            current_s_count[char_in] += 1
            
            self.steps.append({ # 记录更新后的状态
                'window_start': window_start,
                'window_end': window_end,
                's_count': current_s_count.copy(),
                'status': status_slide + " (更新后)",
                'results': current_results[:]
            })

            # 检查当前窗口
            status_check = f"比较窗口 S[{window_start}..{window_end}] 的频率与 P 的频率。"
            if current_s_count == self.p_count:
                current_results.append(window_start)
                status_check += f" 匹配! 找到索引 {window_start}。"
            else:
                status_check += " 不匹配。"
            self.steps.append({
                'window_start': window_start,
                'window_end': window_end,
                's_count': current_s_count.copy(),
                'status': status_check,
                'results': current_results[:]
            })
        
        # 结束状态
        self.steps.append({
            'window_start': -1, 
            'window_end': -1,
            's_count': current_s_count.copy(), # 保留最后一个窗口的计数
            'status': f"算法结束。共找到 {len(current_results)} 个字母异位词。",
            'results': current_results[:]
        })

        self.current_step_index = 0
        self.update_visualization()
        self._update_button_states()

    def clear_visualization(self):
        self.s_display.config(state=tk.NORMAL)
        self.s_display.delete('1.0', tk.END)
        self.s_display.config(state=tk.DISABLED)

        self.p_count_display.config(state=tk.NORMAL)
        self.p_count_display.delete('1.0', tk.END)
        self.p_count_display.config(state=tk.DISABLED)

        self.s_count_display.config(state=tk.NORMAL)
        self.s_count_display.delete('1.0', tk.END)
        self.s_count_display.config(state=tk.DISABLED)

        self.result_display.config(state=tk.NORMAL)
        self.result_display.delete('1.0', tk.END)
        self.result_display.config(state=tk.DISABLED)

        self.status_label.config(text="请点击 '重置/开始'")

    def update_visualization(self):
        if not self.steps or self.current_step_index < 0 or self.current_step_index >= len(self.steps):
            self.clear_visualization()
            return

        step_data = self.steps[self.current_step_index]
        window_start = step_data['window_start']
        window_end = step_data['window_end']
        s_count_current = step_data['s_count']
        status = step_data['status']
        results_current = step_data['results']

        # 更新主字符串显示和高亮
        self.s_display.config(state=tk.NORMAL)
        self.s_display.delete('1.0', tk.END)
        self.s_display.insert('1.0', self.s)
        self.s_display.tag_remove("highlight", '1.0', tk.END)
        if window_start != -1 and window_end != -1:
            start_idx = f"1.{window_start}"
            end_idx = f"1.{window_end + 1}"
            self.s_display.tag_add("highlight", start_idx, end_idx)
        self.s_display.config(state=tk.DISABLED)

        # 更新P计数显示
        self.p_count_display.config(state=tk.NORMAL)
        self.p_count_display.delete('1.0', tk.END)
        p_count_str = "{\n" + ",\n".join([f"  '{k}': {v}" for k, v in sorted(self.p_count.items())]) + "\n}"
        self.p_count_display.insert('1.0', p_count_str)
        self.p_count_display.config(state=tk.DISABLED)

        # 更新S窗口计数显示
        self.s_count_display.config(state=tk.NORMAL)
        self.s_count_display.delete('1.0', tk.END)
        s_count_str = "{\n" + ",\n".join([f"  '{k}': {v}" for k, v in sorted(s_count_current.items())]) + "\n}"
        self.s_count_display.insert('1.0', s_count_str)
        self.s_count_display.config(state=tk.DISABLED)

        # 更新状态标签
        self.status_label.config(text=f"步骤 {self.current_step_index + 1}/{len(self.steps)}: {status}")

        # 更新结果显示
        self.result_display.config(state=tk.NORMAL)
        self.result_display.delete('1.0', tk.END)
        self.result_display.insert('1.0', str(results_current))
        self.result_display.config(state=tk.DISABLED)

    def next_step(self):
        if self.current_step_index < len(self.steps) - 1:
            self.current_step_index += 1
            self.update_visualization()
        self._update_button_states()

    def prev_step(self):
        if self.current_step_index > 0:
            self.current_step_index -= 1
            self.update_visualization()
        self._update_button_states()

    def toggle_auto_play(self):
        if not self.steps:
            return
        if self.is_running:
            # 暂停
            if self.auto_play_id:
                self.master.after_cancel(self.auto_play_id)
                self.auto_play_id = None
            self.auto_button.config(text="自动执行")
            self.is_running = False
        else:
            # 开始/恢复
            if self.current_step_index >= len(self.steps) - 1:
                self.current_step_index = 0 # 如果结束了，从头开始
                self.update_visualization()
            
            self.auto_button.config(text="暂停")
            self.is_running = True
            self.auto_play_step()
        self._update_button_states()

    def auto_play_step(self):
        if not self.is_running:
            return
        
        self.next_step()
        
        if self.current_step_index < len(self.steps) - 1 and self.is_running:
            self.auto_play_id = self.master.after(800, self.auto_play_step) # 800ms 延迟
        else:
            # 自动播放结束
            self.auto_button.config(text="自动执行")
            self.is_running = False
            self._update_button_states()

    def _update_button_states(self):
        if not self.steps:
            self.prev_button.config(state=tk.DISABLED)
            self.next_button.config(state=tk.DISABLED)
            self.auto_button.config(state=tk.DISABLED)
            return

        # 上一步按钮状态
        if self.current_step_index > 0 and not self.is_running:
            self.prev_button.config(state=tk.NORMAL)
        else:
            self.prev_button.config(state=tk.DISABLED)

        # 下一步按钮状态
        if self.current_step_index < len(self.steps) - 1 and not self.is_running:
            self.next_button.config(state=tk.NORMAL)
        else:
            self.next_button.config(state=tk.DISABLED)

        # 自动执行/暂停按钮状态
        self.auto_button.config(state=tk.NORMAL)
        if self.is_running:
            self.reset_button.config(state=tk.DISABLED) # 运行时禁用重置
        else:
            self.reset_button.config(state=tk.NORMAL)


if __name__ == "__main__":
    root = tk.Tk()
    app = AnagramVisualizer(root)
    root.mainloop()