import tkinter as tk
from tkinter import ttk

class MissingPositiveVisualizer:
    """
    缺失的第一个正整数可视化类
    算法思路：
    1. 将数组中的数字放到对应的索引位置（nums[i] = i+1）
    2. 遍历数组，第一个不满足nums[i] = i+1的位置就是缺失的最小正整数
    """
    def __init__(self, root):
        """
        初始化可视化界面
        :param root: tkinter根窗口
        """
        self.root = root
        self.root.title("缺失的第一个正整数可视化")
        
        # 初始化UI组件
        self.setup_ui()
        
        # 初始化算法状态
        self.nums = [-3,-9,-1,1]  # 示例数组
        self.n = len(self.nums)  # 数组长度
        self.current_step = 0    # 当前算法步骤：0=初始化,1=交换阶段,2=查找阶段
        self.current_i = 0       # 当前处理的索引
        self.is_swapping = False # 是否正在交换的标志
        
        # 首次绘制数组可视化
        self.draw_array()
    
    def setup_ui(self):
        # 控制面板
        control_frame = ttk.Frame(self.root, padding="10")
        control_frame.pack(fill=tk.X)
        
        # 步进控制按钮
        self.step_btn = ttk.Button(control_frame, text="下一步", command=self.next_step)
        self.step_btn.pack(side=tk.LEFT, padx=5)
        
        # 重置按钮
        reset_btn = ttk.Button(control_frame, text="重置", command=self.reset)
        reset_btn.pack(side=tk.LEFT, padx=5)
        
        # 状态标签
        self.status_label = ttk.Label(control_frame, text="准备开始...")
        self.status_label.pack(side=tk.LEFT, padx=10)
        
        # 可视化画布
        self.canvas = tk.Canvas(self.root, width=400, height=200, bg="white")
        self.canvas.pack(pady=10)
    
    def draw_array(self):
        self.canvas.delete("all")
        cell_width = 60
        cell_height = 60
        start_x = 50
        
        for i in range(self.n):
            # 绘制单元格
            x0 = start_x + i * cell_width
            x1 = x0 + cell_width
            y0 = 50
            y1 = y0 + cell_height
            
            # 根据状态设置颜色
            fill_color = "white"
            if self.current_step == 1 and i == self.current_i and self.is_swapping:
                fill_color = "yellow"
            elif self.current_step == 1 and i == self.current_i:
                fill_color = "lightblue"
            elif self.current_step == 2 and self.nums[i] != i+1:
                fill_color = "lightgreen"
            
            self.canvas.create_rectangle(x0, y0, x1, y1, fill=fill_color)
            self.canvas.create_text((x0+x1)/2, (y0+y1)/2, text=str(self.nums[i]))
            self.canvas.create_text((x0+x1)/2, y1+10, text=f"nums[{i}]")
    
    def next_step(self):
        """
        执行算法下一步
        算法分为三个阶段：
        1. 初始化阶段
        2. 交换阶段：将数字放到正确的位置
        3. 查找阶段：查找第一个不匹配的位置
        """
        if self.current_step == 0:  # 初始化阶段
            self.status_label.config(text=f"初始数组: {self.nums}")
            self.current_step = 1   # 进入交换阶段
            self.current_i = 0      # 从第一个元素开始
            self.draw_array()
            return
            
        if self.current_step == 1:  # 交换阶段
            if self.current_i >= self.n:  # 所有元素处理完成
                self.current_step = 2     # 进入查找阶段
                self.current_i = 0        # 重置索引
                self.status_label.config(text="开始查找第一个不匹配的位置")
                self.draw_array()
                return
                
            self.status_label.config(text=f"处理索引 {self.current_i}")
            
            # 交换条件：数字在有效范围内且不在正确位置
            if 0 < self.nums[self.current_i] <= self.n and self.nums[self.current_i] != self.nums[self.nums[self.current_i]-1]:
                self.is_swapping = True  # 标记交换状态
                self.draw_array()
                
                # 执行交换：将当前数字放到它应该在的位置
                target_pos = self.nums[self.current_i]-1
                self.status_label.config(text=f"交换 nums[{self.current_i}]={self.nums[self.current_i]} 和 nums[{target_pos}]={self.nums[target_pos]}")
                
                self.nums[self.current_i], self.nums[target_pos] = self.nums[target_pos], self.nums[self.current_i]
                self.is_swapping = False  # 交换完成
                self.draw_array()
            else:
                self.current_i += 1  # 移动到下一个元素
                self.draw_array()
            return
            
        if self.current_step == 2:  # 查找阶段
            if self.current_i >= self.n:  # 所有位置都匹配
                self.status_label.config(text=f"所有位置都匹配，缺失的第一个正整数是 {self.n+1}")
                return
                
            self.status_label.config(text=f"检查 nums[{self.current_i}]={self.nums[self.current_i]} == {self.current_i+1}?")
            
            if self.nums[self.current_i] != self.current_i+1:  # 找到第一个不匹配的位置
                self.status_label.config(text=f"发现不匹配！缺失的第一个正整数是 {self.current_i+1}")
                self.draw_array()
                return
            
            self.current_i += 1  # 继续检查下一个位置
            self.draw_array()
    
    def reset(self):
        self.nums = [1, 2, 0]
        self.current_step = 0
        self.current_i = 0
        self.is_swapping = False
        self.status_label.config(text="准备开始...")
        self.draw_array()

# 主程序
if __name__ == "__main__":
    root = tk.Tk()
    app = MissingPositiveVisualizer(root)
    root.mainloop()