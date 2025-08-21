"""
分割等和子集问题可视化 - 新版本
"""
import json
import os

def generate_visualization(nums):
    """生成分割等和子集算法的可视化HTML"""
    
    # 1. 计算总和
    total = sum(nums)
    if total % 2 != 0:
        print("无法分割：总和为奇数")
        return False
        
    target = total // 2
    dp = [False] * (target + 1)
    dp[0] = True
    
    # 2. 动态规划处理
    for num in nums:
        for j in range(target, num - 1, -1):
            if dp[j - num]:
                dp[j] = True
    
    # 3. 生成可视化HTML
    html = f"""
<!DOCTYPE html>
<html>
<head>
    <title>分割等和子集可视化</title>
    <style>
        .container {{
            display: flex;
            flex-direction: column;
            align-items: center;
        }}
        .set {{
            margin: 20px;
            padding: 10px;
            border: 1px solid #ddd;
            border-radius: 5px;
        }}
        .number {{
            display: inline-block;
            width: 40px;
            height: 40px;
            line-height: 40px;
            text-align: center;
            margin: 5px;
            border-radius: 50%;
            background-color: #4CAF50;
            color: white;
            font-weight: bold;
        }}
        .arrow {{
            font-size: 24px;
            margin: 0 10px;
        }}
        .result {{
            font-size: 18px;
            margin: 20px 0;
            padding: 10px;
            background-color: #f8f8f8;
            border-radius: 5px;
        }}
        .controls {{
            margin: 20px 0;
        }}
        button {{
            padding: 8px 16px;
            margin: 0 5px;
            cursor: pointer;
        }}
        .highlight {{
            animation: pulse 1s infinite;
        }}
        @keyframes pulse {{
            0% {{ transform: scale(1); }}
            50% {{ transform: scale(1.1); }}
            100% {{ transform: scale(1); }}
        }}
    </style>
</head>
<body>
    <div class="container">
        <h1>输入数组: {nums}</h1>
        <p>总和: {total}</p>
        <p>目标和: {target}</p>
        
        <div class="result">
            结果: {"可以分割" if dp[target] else "无法分割"}
        </div>
        
        <div class="controls">
            <button onclick="prevStep()">上一步</button>
            <button onclick="nextStep()">下一步</button>
            <button onclick="resetAnimation()">重置</button>
        </div>
        
        <h2>分割过程可视化</h2>
        <svg width="600" height="200" id="animation-container">
            {' '.join(
                f'<circle id="num-{i}" cx="{(i+1)*60}" cy="100" r="20" fill="#4CAF50" />'
                f'<text x="{(i+1)*60}" y="105" text-anchor="middle" fill="white">{num}</text>'
                for i, num in enumerate(nums)
            )}
            
            <line x1="50" y1="150" x2="550" y2="150" stroke="black" stroke-width="2" />
            
            {' '.join(
                f'<text x="{(i+1)*60}" y="170" text-anchor="middle">{i+1}</text>'
                for i in range(len(nums))
            )}
        </svg>
        
        <div style="display: flex; justify-content: center; margin-top: 30px;">
            <div class="set" id="setA">
                <h3>子集A</h3>
            </div>
            
            <div class="arrow">+</div>
            
            <div class="set" id="setB">
                <h3>子集B</h3>
            </div>
        </div>
    </div>

    <script>
        const nums = {json.dumps(nums)};
        const dp = {json.dumps(dp)};
        const target = {target};
        let currentStep = 0;
        
        function updateVisualization(step) {{
            // 清除所有高亮
            document.querySelectorAll('.highlight').forEach(el => {{
                el.classList.remove('highlight');
            }});
            
            if (step > 0) {{
                // 高亮当前处理的数字
                const currentNum = nums[step-1];
                document.getElementById(`num-${{step-1}}`).classList.add('highlight');
                
                // 更新子集显示
                const setA = document.getElementById('setA');
                const setB = document.getElementById('setB');
                setA.innerHTML = '<h3>子集A</h3>';
                setB.innerHTML = '<h3>子集B</h3>';
                
                for (let i = 0; i < step; i++) {{
                    const numDiv = document.createElement('div');
                    numDiv.className = 'number';
                    numDiv.textContent = nums[i];
                    
                    if (i % 2 === 0) {{
                        setA.appendChild(numDiv);
                    }} else {{
                        setB.appendChild(numDiv);
                    }}
                }}
            }}
        }}
        
        function nextStep() {{
            if (currentStep < nums.length) {{
                currentStep++;
                updateVisualization(currentStep);
            }}
        }}
        
        function prevStep() {{
            if (currentStep > 0) {{
                currentStep--;
                updateVisualization(currentStep);
            }}
        }}
        
        function resetAnimation() {{
            currentStep = 0;
            updateVisualization(currentStep);
            
            // 重置子集显示
            const setA = document.getElementById('setA');
            const setB = document.getElementById('setB');
            setA.innerHTML = '<h3>子集A</h3>';
            setB.innerHTML = '<h3>子集B</h3>';
        }}
        
        // 初始化
        updateVisualization(currentStep);
    </script>
</body>
</html>
"""
    
    # 4. 保存文件
    with open("partition_visualization.html", "w") as f:
        f.write(html)
    print("可视化文件已生成")
    return dp[target]

if __name__ == "__main__":
    nums = list(map(int, input("请输入数字(空格分隔): ").split()))
    generate_visualization(nums)