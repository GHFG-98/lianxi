import tkinter as tk
from tkinter import ttk
import matplotlib.pyplot as plt
from matplotlib.backends.backend_tkagg import FigureCanvasTkAgg
from matplotlib import rcParams

# 设置中文字体
rcParams['font.sans-serif'] = ['SimHei']  # 用来正常显示中文标签
rcParams['axes.unicode_minus'] = False  # 用来正常显示负号

class KadaneVisualizer:
    def __init__(self, root):
        self.root = root
        self.root.title("Kadane算法可视化")
        
        # 初始化数据
        self.nums = []
        self.current_step = 0
        self.max_sum = -float('inf')
        self.current_sum = 0
        self.max_subarray = []
        self.current_subarray = []
        
        # 创建UI组件
        self.create_widgets()
        
    def create_widgets(self):
        # 输入框
        input_frame = ttk.Frame(self.root)
        input_frame.pack(pady=10)
        
        ttk.Label(input_frame, text="输入数组(空格分隔):").pack(side=tk.LEFT)
        self.input_entry = ttk.Entry(input_frame, width=30)
        self.input_entry.insert(0, "9 -2 1 -3 4 -1 2 1 -5 4")
        self.input_entry.pack(side=tk.LEFT, padx=5)
        
        # 按钮
        button_frame = ttk.Frame(self.root)
        button_frame.pack(pady=5)
        
        self.load_btn = ttk.Button(button_frame, text="加载", command=self.load_data)
        self.load_btn.pack(side=tk.LEFT, padx=5)
        
        self.step_btn = ttk.Button(button_frame, text="单步执行", command=self.step_forward)
        self.step_btn.pack(side=tk.LEFT, padx=5)
        
        self.auto_btn = ttk.Button(button_frame, text="自动执行", command=self.auto_run)
        self.auto_btn.pack(side=tk.LEFT, padx=5)
        
        self.reset_btn = ttk.Button(button_frame, text="重置", command=self.reset)
        self.reset_btn.pack(side=tk.LEFT, padx=5)
        
        # 状态显示
        status_frame = ttk.Frame(self.root)
        status_frame.pack(pady=10)
        
        # 第一行：当前元素信息
        current_info_frame = ttk.Frame(status_frame)
        current_info_frame.pack(fill=tk.X, pady=2)
        
        ttk.Label(current_info_frame, text="当前处理元素:").pack(side=tk.LEFT)
        self.current_element_label = ttk.Label(current_info_frame, text="-")
        self.current_element_label.pack(side=tk.LEFT, padx=5)
        
        ttk.Label(current_info_frame, text="位置:").pack(side=tk.LEFT)
        self.current_position_label = ttk.Label(current_info_frame, text="-")
        self.current_position_label.pack(side=tk.LEFT, padx=5)
        
        # 第二行：当前子数组信息
        current_subarray_frame = ttk.Frame(status_frame)
        current_subarray_frame.pack(fill=tk.X, pady=2)
        
        ttk.Label(current_subarray_frame, text="当前子数组:").pack(side=tk.LEFT)
        self.current_subarray_label = ttk.Label(current_subarray_frame, text="-")
        self.current_subarray_label.pack(side=tk.LEFT, padx=5)
        
        ttk.Label(current_subarray_frame, text="当前子数组和:").pack(side=tk.LEFT)
        self.current_sum_label = ttk.Label(current_subarray_frame, text="0")
        self.current_sum_label.pack(side=tk.LEFT, padx=5)
        
        # 第三行：最大子数组信息
        max_subarray_frame = ttk.Frame(status_frame)
        max_subarray_frame.pack(fill=tk.X, pady=2)
        
        ttk.Label(max_subarray_frame, text="最大子数组:").pack(side=tk.LEFT)
        self.max_subarray_label = ttk.Label(max_subarray_frame, text="-")
        self.max_subarray_label.pack(side=tk.LEFT, padx=5)
        
        ttk.Label(max_subarray_frame, text="最大子数组和:").pack(side=tk.LEFT)
        self.max_sum_label = ttk.Label(max_subarray_frame, text="-")
        self.max_sum_label.pack(side=tk.LEFT, padx=5)
        
        # 第四行：算法决策信息
        decision_frame = ttk.Frame(status_frame)
        decision_frame.pack(fill=tk.X, pady=2)
        
        ttk.Label(decision_frame, text="算法决策:").pack(side=tk.LEFT)
        self.decision_label = ttk.Label(decision_frame, text="-", wraplength=400, justify=tk.LEFT)
        self.decision_label.pack(side=tk.LEFT, padx=5)
        
        # 图表
        self.figure = plt.Figure(figsize=(8, 4), dpi=100)
        self.ax = self.figure.add_subplot(111)
        self.canvas = FigureCanvasTkAgg(self.figure, master=self.root)
        self.canvas.get_tk_widget().pack(side=tk.TOP, fill=tk.BOTH, expand=True)
        
    def load_data(self):
        input_str = self.input_entry.get()
        try:
            self.nums = list(map(int, input_str.split()))
            self.current_step = 0
            self.max_sum = -float('inf')
            self.current_sum = 0
            self.max_subarray = []
            self.current_subarray = []
            self.update_plot()
            self.update_status()
        except ValueError:
            tk.messagebox.showerror("错误", "请输入有效的整数数组")
    
    def step_forward(self):
        if not self.nums or self.current_step >= len(self.nums):
            return
            
        num = self.nums[self.current_step]
        # 根据Kadane算法，计算当前最大子数组和
        # 如果当前和加上新元素比新元素本身小，则从新元素重新开始
        self.current_sum = max(num, self.current_sum + num)
        
        # 更新当前子数组
        if self.current_sum == num:
            # 如果选择单独的新元素，则重新开始子数组
            self.current_subarray = [num]
        else:
            # 否则将新元素添加到当前子数组
            self.current_subarray.append(num)
            
        # 更新全局最大子数组和
        if self.current_sum > self.max_sum:
            self.max_sum = self.current_sum
            self.max_subarray = self.current_subarray.copy()
            
        self.current_step += 1
        self.update_plot()
        self.update_status()
    
    def auto_run(self):
        if not self.nums:
            return
            
        while self.current_step < len(self.nums):
            self.step_forward()
            self.root.update()
            self.root.after(500)  # 0.5秒延迟
    
    def reset(self):
        self.current_step = 0
        self.max_sum = -float('inf')
        self.current_sum = 0
        self.max_subarray = []
        self.current_subarray = []
        self.update_plot()
        self.update_status()
    
    def update_plot(self):
        self.ax.clear()
        
        if not self.nums:
            self.canvas.draw()
            return
            
        # 绘制所有数字
        x = range(len(self.nums))
        self.ax.bar(x, self.nums, color='lightblue', label='数组元素')
        
        # 绘制所有数字
        x = range(len(self.nums))
        bars = self.ax.bar(x, self.nums, color='lightblue', label='数组元素')
        
        # 添加数值标签
        for bar in bars:
            height = bar.get_height()
            self.ax.annotate(f'{height}',
                          xy=(bar.get_x() + bar.get_width() / 2, height),
                          xytext=(0, 3),
                          textcoords='offset points',
                          ha='center', va='bottom')
        
        # 高亮当前处理的数字
        if self.current_step < len(self.nums):
            self.ax.bar(self.current_step, self.nums[self.current_step], 
                       color='orange', label='当前元素')
            
            # 添加当前元素箭头标记
            self.ax.annotate('当前处理元素',
                          xy=(self.current_step, self.nums[self.current_step]),
                          xytext=(self.current_step, max(self.nums)+1),
                          arrowprops=dict(facecolor='black', shrink=0.05))
        
        # 高亮当前子数组
        if self.current_subarray:
            start_idx = self.current_step - len(self.current_subarray)
            end_idx = self.current_step - 1
            for i in range(start_idx, end_idx + 1):
                self.ax.bar(i, self.nums[i], color='yellow', alpha=0.5, label='当前子数组' if i == start_idx else "")
            
        # 高亮最大子数组
        if self.max_subarray:
            start_idx = self.nums.index(self.max_subarray[0])
            end_idx = start_idx + len(self.max_subarray) - 1
            for i in range(start_idx, end_idx + 1):
                self.ax.bar(i, self.nums[i], color='red', alpha=0.3, label='最大子数组' if i == start_idx else "")
            
            # 添加最大子数组和标签
            max_sum_text = f'最大和: {self.max_sum}'
            self.ax.text(0.02, 0.95, max_sum_text, transform=self.ax.transAxes,
                       fontsize=12, verticalalignment='top', bbox=dict(boxstyle='round', facecolor='white', alpha=0.8))
        
        self.ax.set_title('Kadane算法可视化')
        self.ax.legend()
        self.canvas.draw()
    
    def update_status(self):
        # 更新当前元素信息
        if self.current_step < len(self.nums):
            self.current_element_label.config(text=str(self.nums[self.current_step]))
            self.current_position_label.config(text=str(self.current_step))
        else:
            self.current_element_label.config(text="-")
            self.current_position_label.config(text="-")
        
        # 更新当前子数组信息
        if self.current_subarray:
            self.current_subarray_label.config(text=str(self.current_subarray))
            self.current_sum_label.config(text=str(self.current_sum))
        else:
            self.current_subarray_label.config(text="-")
            self.current_sum_label.config(text="0")
        
        # 更新最大子数组信息
        if self.max_subarray:
            self.max_subarray_label.config(text=str(self.max_subarray))
            self.max_sum_label.config(text=str(self.max_sum))
        else:
            self.max_subarray_label.config(text="-")
            self.max_sum_label.config(text="-")
        
        # 更新算法决策信息
        if self.current_step < len(self.nums):
            num = self.nums[self.current_step]
            prev_sum = self.current_sum - num if self.current_subarray and len(self.current_subarray) > 1 else 0
            decision_text = f"当前元素({num})与前缀和({prev_sum})相加得到{prev_sum + num}，"
            if self.current_sum == num:
                decision_text += "选择重新开始新的子数组。"
            else:
                decision_text += "选择继续扩展当前子数组。"
            self.decision_label.config(text=decision_text)
        else:
            self.decision_label.config(text="算法执行完成。")

if __name__ == "__main__":
    root = tk.Tk()
    app = KadaneVisualizer(root)
    root.mainloop()