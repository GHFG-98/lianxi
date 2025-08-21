import tkinter as tk
from tkinter import ttk
import random

class MatrixZeroVisualizer:
    def __init__(self, root):
        self.root = root
        self.root.title('矩阵置零算法可视化')
        self.root.geometry('800x600')
        
        # 设置样式
        style = ttk.Style()
        style.configure('Title.TLabel', font=('Arial', 16, 'bold'))
        style.configure('Step.TLabel', font=('Arial', 12), wraplength=700)
        style.configure('Matrix.TFrame', relief='solid', borderwidth=1)
        style.configure('Cell.TLabel', font=('Arial', 12, 'bold'), width=5, anchor='center')
        style.configure('Cell.TFrame', relief='solid', borderwidth=1, padding=3)
        
        # 标题
        ttk.Label(root, text='矩阵置零算法可视化', style='Title.TLabel').pack(pady=10)
        
        # 控制区域
        self.control_frame = ttk.Frame(root, padding="10")
        self.control_frame.pack(fill=tk.X, padx=10)
        
        # 矩阵大小输入
        size_frame = ttk.Frame(self.control_frame)
        size_frame.pack(side=tk.LEFT, padx=5)
        
        ttk.Label(size_frame, text="行数:").pack(side=tk.LEFT)
        self.rows = tk.StringVar(value="4")
        ttk.Entry(size_frame, textvariable=self.rows, width=5).pack(side=tk.LEFT, padx=2)
        
        ttk.Label(size_frame, text="列数:").pack(side=tk.LEFT, padx=(10,0))
        self.cols = tk.StringVar(value="4")
        ttk.Entry(size_frame, textvariable=self.cols, width=5).pack(side=tk.LEFT, padx=2)
        
        # 按钮
        btn_frame = ttk.Frame(self.control_frame)
        btn_frame.pack(side=tk.LEFT, padx=20)
        
        ttk.Button(btn_frame, text="生成随机矩阵", command=self.generate_matrix).pack(side=tk.LEFT, padx=5)
        ttk.Button(btn_frame, text="执行算法", command=self.start_algorithm).pack(side=tk.LEFT, padx=5)
        ttk.Button(btn_frame, text="下一步", command=self.next_step).pack(side=tk.LEFT, padx=5)
        ttk.Button(btn_frame, text="重置", command=self.reset).pack(side=tk.LEFT, padx=5)
        
        # 步骤说明
        self.step_label = ttk.Label(root, style='Step.TLabel', text='请生成矩阵开始算法演示')
        self.step_label.pack(pady=10, padx=20)
        
        # 矩阵显示区域
        self.matrix_frame = ttk.Frame(root, padding="10", style='Matrix.TFrame')
        self.matrix_frame.pack(pady=10, padx=20)
        
        # 状态显示
        self.status_var = tk.StringVar(value="")
        self.status_label = ttk.Label(root, textvariable=self.status_var)
        self.status_label.pack(pady=5)
        
        self.cells = []
        self.matrix = []
        self.current_step = 0
        self.row_zero = False
        self.col_zero = False
        
        # 动画控制
        self.animation_speed = 300  # 加快动画速度（毫秒）
        self.is_animating = False
        self.final_zero_color = "#FF6B6B"  # 最终置零颜色
        self.mark_color = "#4ECDC4"  # 标记颜色
        self.highlight_color = "#FFD166"  # 高亮颜色
        
    def generate_matrix(self):
        try:
            m = int(self.rows.get())
            n = int(self.cols.get())
            if m <= 0 or n <= 0:
                raise ValueError
        except ValueError:
            self.status_var.set("请输入有效的矩阵大小")
            return
            
        # 清除旧的矩阵
        for row in self.cells:
            for cell in row:
                cell.destroy()
        
        self.cells = []
        self.matrix = []
        
        # 创建矩阵容器
        matrix_container = ttk.Frame(self.matrix_frame)
        matrix_container.pack(padx=10, pady=10)
        
        # 生成新矩阵
        for i in range(m):
            row_cells = []
            matrix_row = []
            for j in range(n):
                # 创建单元格容器
                cell_frame = ttk.Frame(matrix_container, style='Cell.TFrame')
                cell_frame.grid(row=i, column=j, padx=1, pady=1)
                
                value = random.randint(0, 5)  # 生成随机值
                matrix_row.append(value)
                
                # 创建单元格标签
                cell = ttk.Label(cell_frame, text=str(value), style='Cell.TLabel')
                cell.pack(padx=5, pady=5)
                row_cells.append(cell)
            self.cells.append(row_cells)
            self.matrix.append(matrix_row)
        
        # 重置状态
        self.current_step = 0
        self.is_animating = False
        self.step_label.configure(text='矩阵已生成，点击"执行算法"开始演示')
        
    def start_algorithm(self):
        if not self.matrix:
            self.status_var.set("请先生成矩阵")
            return
        self.current_step = 1
        self.row_zero = False
        self.col_zero = False
        self.highlight_step()
        
    def next_step(self):
        if not self.matrix:
            self.status_var.set("请先生成矩阵")
            return
        if self.current_step == 0:
            self.status_var.set("请点击'执行算法'开始")
            return
        if self.current_step < 6:
            self.current_step += 1
            self.highlight_step()
        
    def reset(self):
        if not self.matrix:
            return
        self.current_step = 0
        for i in range(len(self.matrix)):
            for j in range(len(self.matrix[0])):
                self.cells[i][j].configure(style='')
        self.status_var.set("已重置，点击'执行算法'重新开始")
        
    def highlight_step(self):
        if self.is_animating:
            return
            
        m, n = len(self.matrix), len(self.matrix[0])
        
        # 重置所有单元格样式
        for i in range(m):
            for j in range(n):
                self.cells[i][j].configure(background='white')
        
        def animate_cell(cell, color, delay):
            self.root.after(delay, lambda: cell.configure(background=color))
        
        step_descriptions = {
            1: "第一步：检查第一列是否包含0\n我们首先检查第一列中是否存在0，如果存在，将其标记为蓝色，并记录第一列需要置零。",
            2: "第二步：检查第一行是否包含0\n接着检查第一行中是否存在0，如果存在，将其标记为蓝色，并记录第一行需要置零。",
            3: "第三步：使用第一行和第一列作为标记\n对于矩阵中的每个0元素（蓝色），我们将其对应的第一行和第一列的位置标记为黄色，用作之后的置零标记。",
            4: "第四步：根据标记将对应的行和列置零\n根据第一行和第一列的标记（黄色），将对应的行和列中的元素标记为绿色，这些位置将被置为0。",
            5: "第五步：处理第一行\n如果第一行中存在0（之前已记录），则将整个第一行标记为绿色，表示需要置零。",
            6: "第六步：处理第一列\n如果第一列中存在0（之前已记录），则将整个第一列标记为绿色，表示需要置零。\n\n算法执行完成！"
        }
        
        self.step_label.configure(text=step_descriptions.get(self.current_step, ""))
        self.is_animating = True
        delay = 0
        
        if self.current_step == 1:
            # 检查第一列是否包含0
            for i in range(m):
                if self.matrix[i][0] == 0:
                    self.col_zero = True
                    animate_cell(self.cells[i][0], self.mark_color, delay)
                    delay += self.animation_speed // 2
                    
        elif self.current_step == 2:
            # 检查第一行是否包含0
            for j in range(n):
                if self.matrix[0][j] == 0:
                    self.row_zero = True
                    animate_cell(self.cells[0][j], self.mark_color, delay)
                    delay += self.animation_speed // 2
                    
        elif self.current_step == 3:
            # 使用第一行和第一列作为标记
            for i in range(1, m):
                for j in range(1, n):
                    if self.matrix[i][j] == 0:
                        animate_cell(self.cells[i][j], self.highlight_color, delay)
                        delay += self.animation_speed // 3
                        animate_cell(self.cells[i][0], self.mark_color, delay)
                        animate_cell(self.cells[0][j], self.mark_color, delay)
                        delay += self.animation_speed // 3
                        
        elif self.current_step == 4:
            # 根据标记置零
            for i in range(1, m):
                for j in range(1, n):
                    if self.matrix[i][0] == 0 or self.matrix[0][j] == 0:
                        animate_cell(self.cells[i][j], self.final_zero_color, delay)
                        delay += self.animation_speed // 3
                        
        elif self.current_step == 5:
            # 处理第一行
            if self.row_zero:
                for j in range(n):
                    animate_cell(self.cells[0][j], self.final_zero_color, delay)
                    delay += self.animation_speed // 3
                    
        elif self.current_step == 6:
            # 处理第一列
            if self.col_zero:
                for i in range(m):
                    animate_cell(self.cells[i][0], self.final_zero_color, delay)
                    self.matrix[i][0] = 0  # 实际置零操作
                    delay += self.animation_speed // 3
            
            # 实际执行置零操作
            for i in range(m):
                for j in range(n):
                    if self.cells[i][j].cget('background') == self.final_zero_color:
                        self.matrix[i][j] = 0
        
        # 动画结束后重置状态
        self.root.after(delay, lambda: setattr(self, 'is_animating', False))

if __name__ == "__main__":
    root = tk.Tk()
    app = MatrixZeroVisualizer(root)
    root.mainloop()