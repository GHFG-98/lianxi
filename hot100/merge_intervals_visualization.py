import tkinter as tk
from tkinter import ttk
import random

class IntervalVisualization:
    def __init__(self, root):
        self.root = root
        self.root.title('区间合并可视化')
        
        # 设置窗口大小和位置
        self.root.geometry('800x800')
        
        # 创建画布
        self.canvas = tk.Canvas(root, width=700, height=500, bg='white')
        self.canvas.pack(pady=20)
        
        # 存储区间数据
        self.intervals = [[1,3], [2,6], [8,10], [15,18]]  # 预设区间
        self.merged_intervals = []
        self.colors = ['#FF9999', '#99FF99', '#9999FF', '#FFFF99']  # 预设颜色
        
        # 动画控制
        self.current_step = 0
        self.animation_speed = 2000  # 2秒
        self.is_playing = False
        
        # 创建说明文本区域
        self.explanation_text = tk.Text(root, height=8, width=80)
        self.explanation_text.pack(pady=10)
        
        # 创建算法步骤说明
        self.step_label = ttk.Label(root, text='', wraplength=700)
        self.step_label.pack(pady=5)
        
        # 创建控制按钮
        self.create_control_buttons()
        
    def create_control_buttons(self):
        # 创建控制按钮框架
        control_frame = ttk.Frame(self.root)
        control_frame.pack(pady=5)
        
        # 创建控制按钮
        self.prev_button = ttk.Button(control_frame, text='上一步', command=self.prev_step, state=tk.DISABLED)
        self.prev_button.pack(side=tk.LEFT, padx=5)
        
        self.play_button = ttk.Button(control_frame, text='开始动画', command=self.toggle_animation)
        self.play_button.pack(side=tk.LEFT, padx=5)
        
        self.next_button = ttk.Button(control_frame, text='下一步', command=self.next_step, state=tk.DISABLED)
        self.next_button.pack(side=tk.LEFT, padx=5)
        
        ttk.Button(control_frame, text='重置', command=self.reset).pack(side=tk.LEFT, padx=5)
        
    def get_intervals(self):
        try:
            n = int(self.n_entry.get())
            self.intervals = []
            self.colors = []
            
            # 创建输入区间的对话框
            dialog = tk.Toplevel(self.root)
            dialog.title('输入区间')
            dialog.geometry('300x400')
            
            entries = []
            for i in range(n):
                frame = ttk.Frame(dialog)
                frame.pack(pady=5)
                ttk.Label(frame, text=f'区间 {i+1}：').pack(side=tk.LEFT)
                start = ttk.Entry(frame, width=5)
                start.pack(side=tk.LEFT, padx=2)
                ttk.Label(frame, text='-').pack(side=tk.LEFT)
                end = ttk.Entry(frame, width=5)
                end.pack(side=tk.LEFT, padx=2)
                entries.append((start, end))
            
            def submit():
                for start, end in entries:
                    try:
                        interval = [int(start.get()), int(end.get())]
                        self.intervals.append(interval)
                        # 为每个区间生成随机颜色
                        color = '#{:06x}'.format(random.randint(0, 0xFFFFFF))
                        self.colors.append(color)
                    except ValueError:
                        pass
                dialog.destroy()
                self.draw_original_intervals()
            
            ttk.Button(dialog, text='提交', command=submit).pack(pady=10)
            
        except ValueError:
            pass
    
    def draw_original_intervals(self):
        self.canvas.delete('all')
        if not self.intervals:
            return
            
        # 添加标题
        self.canvas.create_text(350, 20, text='区间合并可视化', font=('Arial', 16, 'bold'))
        
        # 计算缩放比例
        all_points = [point for interval in self.intervals for point in interval]
        min_x, max_x = min(all_points), max(all_points)
        scale = 600 / (max_x - min_x + 2) if max_x != min_x else 1
        offset = 50
        
        # 绘制坐标轴
        self.canvas.create_line(offset, 350, 650, 350, arrow=tk.LAST)  # X轴
        
        # 绘制原始区间
        y = 50
        for i, interval in enumerate(self.intervals):
            x1 = (interval[0] - min_x) * scale + offset
            x2 = (interval[1] - min_x) * scale + offset
            self.canvas.create_rectangle(x1, y, x2, y+20, fill=self.colors[i])
            self.canvas.create_text(x1-10, y+10, text=str(interval[0]))
            self.canvas.create_text(x2+10, y+10, text=str(interval[1]))
            y += 30
    
    def merge_intervals(self):
        if not self.intervals:
            return []
        
        # 按区间起点排序
        self.sorted_intervals = sorted(self.intervals)
        merged = [self.sorted_intervals[0]]
        
        # 记录每一步的合并过程
        self.merge_steps = [{
            'current': self.sorted_intervals[0],
            'merged': merged[:],
            'explanation': f'初始化第一个区间 {self.sorted_intervals[0]}'
        }]
        
        for interval in self.sorted_intervals[1:]:
            prev_merged = merged[-1]
            if prev_merged[1] < interval[0]:
                merged.append(interval)
                step_explanation = f'当前区间 {interval} 与前一个区间 {prev_merged} 无重叠，直接添加到结果中'
            else:
                old_end = prev_merged[1]
                merged[-1][1] = max(prev_merged[1], interval[1])
                step_explanation = f'当前区间 {interval} 与前一个区间 {prev_merged} 有重叠，更新区间结束点 {old_end} -> {merged[-1][1]}'
            
            self.merge_steps.append({
                'current': interval,
                'merged': merged[:],
                'explanation': step_explanation
            })
        
        return merged
        
    def update_explanation(self):
        if self.current_step == 0:
            sorted_intervals = sorted(self.intervals)
            explanation = f'原始区间（已排序）：{sorted_intervals}\n'
            explanation += '开始合并第一个区间...\n'
        else:
            current_interval = sorted(self.intervals)[self.current_step]
            prev_merged = self.merged_intervals[self.current_step-1]
            if prev_merged[1] >= current_interval[0]:
                explanation = f'当前区间 {current_interval} 与上一个合并区间 {prev_merged} 有重叠，\n'
                explanation += f'合并后的区间为：{self.merged_intervals[self.current_step]}\n'
            else:
                explanation = f'当前区间 {current_interval} 与上一个合并区间 {prev_merged} 无重叠，\n'
                explanation += f'直接添加到结果中：{self.merged_intervals[self.current_step]}\n'
        
        self.explanation_text.insert(tk.END, explanation)
    
    def draw_merged_intervals(self):
        if not self.merged_intervals:
            return
        
        # 计算缩放比例
        all_points = [point for interval in self.intervals for point in interval]
        min_x, max_x = min(all_points), max(all_points)
        scale = 600 / (max_x - min_x + 2) if max_x != min_x else 1
        offset = 50
        
        # 绘制合并后的区间
        y = 300
        for interval in self.merged_intervals[:self.current_step+1]:
            x1 = (interval[0] - min_x) * scale + offset
            x2 = (interval[1] - min_x) * scale + offset
            self.canvas.create_rectangle(x1, y, x2, y+20, fill='#4CAF50')
            self.canvas.create_text(x1-10, y+10, text=str(interval[0]))
            self.canvas.create_text(x2+10, y+10, text=str(interval[1]))
            y += 30
    
    def animate_step(self):
        if self.is_playing and self.current_step < len(self.merge_steps):
            self.next_step()
            self.root.after(self.animation_speed, self.animate_step)
    
    def toggle_animation(self):
        if self.is_playing:
            self.is_playing = False
            self.play_button.config(text='继续动画')
        else:
            self.is_playing = True
            self.play_button.config(text='暂停动画')
            self.animate_step()
    
    def prev_step(self):
        if self.current_step > 0:
            self.current_step -= 1
            self.update_visualization()
            self.update_buttons()
    
    def next_step(self):
        if self.current_step < len(self.merge_steps):
            self.current_step += 1
            self.update_visualization()
            self.update_buttons()
    
    def update_buttons(self):
        self.prev_button.config(state=tk.NORMAL if self.current_step > 0 else tk.DISABLED)
        self.next_button.config(state=tk.NORMAL if self.current_step < len(self.merge_steps) else tk.DISABLED)
    
    def update_visualization(self):
        self.canvas.delete('all')
        self.draw_original_intervals()
        self.draw_current_step()
        if self.current_step > 0:
            step_info = self.merge_steps[self.current_step - 1]
            self.step_label.config(text=step_info['explanation'])
    
    def draw_current_step(self):
        if self.current_step == 0:
            return
        
        # 计算缩放比例
        all_points = [point for interval in self.intervals for point in interval]
        min_x, max_x = min(all_points), max(all_points)
        scale = 600 / (max_x - min_x + 2) if max_x != min_x else 1
        offset = 50
        
        # 绘制当前步骤的合并结果
        step_info = self.merge_steps[self.current_step - 1]
        y = 300
        for interval in step_info['merged']:
            x1 = (interval[0] - min_x) * scale + offset
            x2 = (interval[1] - min_x) * scale + offset
            self.canvas.create_rectangle(x1, y, x2, y+20, fill='#4CAF50')
            self.canvas.create_text(x1-10, y+10, text=str(interval[0]))
            self.canvas.create_text(x2+10, y+10, text=str(interval[1]))
            y += 30
    
    def start_animation(self):
        self.merged_intervals = self.merge_intervals()
        self.current_step = 0
        self.is_playing = False
        self.explanation_text.delete('1.0', tk.END)
        self.explanation_text.insert('1.0', '开始区间合并动画演示...\n')
        self.step_label.config(text='点击"继续动画"开始演示，或使用"上一步"/"下一步"按钮手动控制')
        self.update_buttons()
        self.update_visualization()
    
    def reset(self):
        self.canvas.delete('all')
        self.intervals = [[1,3], [2,6], [8,10], [15,18]]  # 重置为预设区间
        self.colors = ['#FF9999', '#99FF99', '#9999FF', '#FFFF99']  # 重置为预设颜色
        self.merged_intervals = []
        self.merge_steps = []
        self.current_step = 0
        self.is_playing = False
        self.explanation_text.delete('1.0', tk.END)
        self.step_label.config(text='')
        self.play_button.config(text='开始动画')
        self.update_buttons()
        self.draw_original_intervals()

def main():
    root = tk.Tk()
    app = IntervalVisualization(root)
    root.mainloop()

if __name__ == '__main__':
    main()