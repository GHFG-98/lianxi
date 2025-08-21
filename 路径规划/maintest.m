function [ output ] = maintest(zimubiaodian, Aobstacle, Spoint, d, d2, f, f2, map, p, Epoint2)
% MAINTEST 主测试函数，实现基于人工势场法和模拟退火的路径规划
% 输入:
%   zimubiaodian: 1x2 向量，子目标点坐标 (可能是 A* 算法生成的路径点)
%   Aobstacle:    Nx2 矩阵，静态障碍物坐标集合
%   Spoint:       1x2 向量，当前路径段的起始点坐标
%   d, d2:        标量，动态障碍物在 Aobstacle 中的索引
%   f, f2:        标量，用于更新动态障碍物位置的变量 (例如时间或帧数)
%   map:          标量，地图标识符，用于选择不同的动态障碍物更新逻辑
%   p:            (未使用?) 可能是模拟退火接受概率相关的参数，但未在主逻辑中使用
%   Epoint2:      (未使用?) 可能是最终目标点，但未使用
% 输出:
%   output:       Mx2 矩阵，生成的路径点序列
%
% Dependencies/Calls:
%   - compute_angle.m: 计算当前点到目标点及各障碍物的角度
%   - compute_Attract.m: 计算引力分量
%   - compute_repulsion.m: 计算斥力分量
%   - compute_attField.m: 计算引力势能
%   - compute_repField.m: 计算斥力势能

area = [0 33 0 33]; % 定义仿真区域范围 [xmin xmax ymin ymax]
tic; % 启动计时器，记录运行时间

% --- 初始化参数 ---
startPoint = Spoint;       % 设置路径规划的起始点
finalPoint = zimubiaodian; % 设置当前路径规划的目标点 (子目标点)

Katt = 5;  % 引力增益系数
Krep = 3;  % 斥力增益系数
obstacleR = 0.5; % 障碍物的半径 (用于绘图和碰撞检测)
influenceDistance = 1.2; % 障碍物的斥力影响距离 (rho0)
stepSize = 0.2; % 常规移动步长
tuihuostepSize = 0.4; % 模拟退火时的探索步长 (比常规步长大)
purposeDistance = 0.1; % 目标距离阈值，小于此值认为到达目标
counter = 1000; % 最大迭代次数，防止无限循环
hang = 1; % (未使用?) 可能用于控制某个逻辑，但未见使用
br = 0; % 标志位，用于跳出主循环 (例如动态障碍物与目标重合)

% --- 预定义的静态障碍物集合 (仅作示例，实际使用 Aobstacle) ---
% obstaclePoint1 = [1 1;3 3;4 4;2 6;6 2;5 5;8 8;3 5;5 3];
% obstaclePoint2 = [0 2;2 4;2 5;4 2;5 4;5 6;5 9;8 8;7 9;5 5];
% obstaclePoint3 = [1 1;3 3;4 4;5 5;8 8;2 6;6 2;3 5;5 3;7 4;4 7;8 9;9 8;5 7];
% obstaclePoint4 = [2 1;2 2;2 3;2 4;5 5;6 5;5 6;6 6;8 5;9 5;8 6;9 6;5 2;6 2;7 2;6 8;7 8;4 7; 7 4;8 7];
% obstaclePoint5 = [...]; % 更复杂的障碍物集合

obstaclePoint = Aobstacle; % 使用传入的障碍物坐标
obstacleNum_static = size(obstaclePoint, 1); % 初始静态障碍物数量

theta = 0:pi/20:2*pi; % 用于绘制圆形障碍物的角度向量

% --- 处理动态障碍物 --- 
% 根据传入的 map 标识符，更新指定索引 (d, d2, d+5, d+6) 的障碍物位置
% f 和 f2 用于计算新的坐标，模拟障碍物的移动
if map == 1
    obstaclePoint(d,:) = [8 f]; % 更新第 d 个障碍物位置
    % 使用 rectangle 绘制动态障碍物 (红色方块)
    ceshi = rectangle('Position', [(obstaclePoint(d,1) - 0.4), (obstaclePoint(d,2) - 0.5), 0.8, 0.8], 'FaceColor', 'r');
    drawnow; % 立即更新图形显示
    obstaclePoint(d2,:) = [13 f2]; % 更新第 d2 个障碍物位置
    ceshi2 = rectangle('Position', [(obstaclePoint(d2,1) - 0.4), (obstaclePoint(d2,2) - 0.5), 0.8, 0.8], 'FaceColor', 'r');
    drawnow;
elseif map == 2
    obstaclePoint(d,:) = [f 22];
    ceshi = rectangle('Position', [(obstaclePoint(d,1) - 0.4), (obstaclePoint(d,2) - 0.5), 0.8, 0.8], 'FaceColor', 'r');
    drawnow;
    obstaclePoint(d2,:) = [15 f2];
    ceshi2 = rectangle('Position', [(obstaclePoint(d2,1) - 0.4), (obstaclePoint(d2,2) - 0.5), 0.8, 0.8], 'FaceColor', 'r');
    drawnow;
elseif map == 3
    obstaclePoint(d,:) = [12 f];
    ceshi = rectangle('Position', [(obstaclePoint(d,1) - 0.4), (obstaclePoint(d,2) - 0.4), 0.8, 0.8], 'FaceColor', 'r');
    drawnow;
    obstaclePoint(d2,:) = [20 f2];
    ceshi2 = rectangle('Position', [(obstaclePoint(d2,1) - 0.4), (obstaclePoint(d2,2) - 0.4), 0.8, 0.8], 'FaceColor', 'r');
    drawnow;
    % 地图 3 包含更多动态障碍物
    obstaclePoint(d+5,:) = [12 f+1];
    ceshi3 = rectangle('Position', [(obstaclePoint(d+5,1) - 0.4), (obstaclePoint(d+5,2) - 0.4), 0.8, 0.8], 'FaceColor', 'r');
    drawnow;
    obstaclePoint(d+6,:) = [12 f+2];
    ceshi4 = rectangle('Position', [(obstaclePoint(d+6,1) - 0.4), (obstaclePoint(d+6,2) - 0.4), 0.8, 0.8], 'FaceColor', 'r');
    drawnow;
end

obstacleNum = size(obstaclePoint, 1); % 更新障碍物总数 (包含动态的)

% --- 初始化路径规划 --- 
currentPoint = startPoint; % 将当前点初始化为起始点
goalPoint(1,:) = currentPoint; % goalPoint 用于存储生成的路径点序列
huitu = []; % (未使用?) 可能用于绘图
h = 1; % (未使用?) 可能用于绘图索引

% --- 绘制静态障碍物 (可选，如果 A* 部分已绘制则可省略) ---
% figure % 创建新图形窗口
r = obstacleR;
for id = 1:obstacleNum_static % 只绘制初始的静态障碍物
    x = r * cos(theta) + obstaclePoint(id,1);
    y = r * sin(theta) + obstaclePoint(id,2);
    % fill(x, y, '-k'); % 填充绘制障碍物 (黑色)
    hold on; % 保持当前图形，以便后续绘制路径
end
axis(area); % 设置坐标轴范围
set(gca, 'xtick', 0:5:33); % 设置 x 轴刻度
set(gca, 'ytick', 0:5:33); % 设置 y 轴刻度
hold on;

% --- 初始化模拟退火相关参数 ---
constT = 10; % 模拟退火初始温度 T
a = 0.99;    % 温度下降系数 (冷却速率)
IfTrappedcounter = 0; % 记录进入模拟退火的总次数
IfTrappedcounterWhile = 0; % 记录模拟退火内循环的总次数
IfTrappedcounterWhile2 = 0; % 记录模拟退火接受更优解的次数
IfTrappedcounterWhile3 = 0; % 记录模拟退火尝试接受较差解的次数

% --- 主循环：路径规划 --- 
j = 1; % 路径点计数器 (从 1 开始，goalPoint(1) 是起点)
while (j < counter) % 循环直到达到最大迭代次数

    % --- 1. 计算合力 --- 
    % 计算当前点到目标点、各障碍物的角度
    % 调用 compute_angle: 计算当前点到目标点及各障碍物的角度
    angle = compute_angle(currentPoint, finalPoint, obstaclePoint, obstacleNum);
    angleGoal = angle(1); % 获取指向目标点的角度
    
    % 计算引力分量
    % 调用 compute_Attract: 计算引力在x和y方向的分量
    [Fattx, Fatty] = compute_Attract(currentPoint, finalPoint, Katt, angleGoal, influenceDistance);
    % 计算斥力分量
    % 调用 compute_repulsion: 计算斥力在x和y方向的分量
    [Frepx, Frepy] = compute_repulsion(currentPoint, obstaclePoint, Krep, angle, obstacleNum, influenceDistance);
    
    % 计算合力
    Fsumx = Fattx + Frepx;
    Fsumy = Fatty + Frepy;
    
    % 计算下一步的方向 (合力方向)
    angleNextStep = atan2(Fsumy, Fsumx);

    % --- 2. 判断是否陷入局部最小值 --- 
    isTrapped = false; % 默认未陷入
    if (j > 2) % 需要至少 3 个点来判断
        % 计算当前点与上上个点的距离，如果很小，可能陷入震荡
        ifTrappedDist = norm(goalPoint(j,:) - goalPoint(j-2,:));
        if (ifTrappedDist < 0.01)
            isTrapped = true;
        end
    end
    % 如果合力几乎为零，也认为陷入局部最小值
    if (abs(Fsumx) < 1e-6 && abs(Fsumy) < 1e-6) % 使用小阈值判断合力是否为零
        isTrapped = true;
    end

    % --- 3. 处理局部最小值 (模拟退火) --- 
    if (isTrapped)
        T = constT; % 重置温度
        IfTrappedcounter = IfTrappedcounter + 1; % 陷入次数计数
        jTrapped = j; % 记录陷入时的路径点索引
        
        % --- 模拟退火内部循环 --- 
        while (1) 
            ifObtained = 0; % 标志位：是否找到了下一步的点
            ifCollided = 0; % 标志位：随机点是否与障碍物碰撞
            IfTrappedcounterWhile = IfTrappedcounterWhile + 1; % 内循环次数计数
            
            % --- a. 生成随机探索点 ---
            randomAngle = 2 * pi * rand(1); % 生成 0 到 2*pi 的随机角度
            % 在当前点附近按随机角度和退火步长生成随机点
            randomPoint(1) = currentPoint(1) + tuihuostepSize * cos(randomAngle);
            randomPoint(2) = currentPoint(2) + tuihuostepSize * sin(randomAngle);
            
            % --- b. 碰撞检测 ---
            for i = 1:obstacleNum
                randomObstacle = norm(randomPoint - obstaclePoint(i,:));
                % 使用稍大的碰撞半径 (0.8 > obstacleR=0.5) 增加安全性
                if (randomObstacle <= 0.8) 
                    ifCollided = 1;
                    break; % 发生碰撞，无需检查其他障碍物
                end
            end
            if (ifCollided == 1)
                % 如果碰撞，重新生成随机点
                % IfTrappedcounterWhile = IfTrappedcounterWhile - 1; % 此行逻辑可疑，可能导致计数不准
                continue; 
            end
            
            % --- c. 计算能量 (势能) ---
            % 计算当前点的引力势和斥力势
            % 调用 compute_attField: 计算引力势能
            Uattbefore = compute_attField(currentPoint, finalPoint, Katt, influenceDistance);
            % 调用 compute_repField: 计算斥力势能
            Urepbefore = compute_repField(currentPoint, obstaclePoint, Krep, obstacleNum, influenceDistance);
            % 计算随机点的引力势和斥力势
            % 调用 compute_attField: 计算引力势能
            Uattrandom = compute_attField(randomPoint, finalPoint, Katt, influenceDistance);
            % 调用 compute_repField: 计算斥力势能
            Ureprandom = compute_repField(randomPoint, obstaclePoint, Krep, obstacleNum, influenceDistance);
            
            % 这里只用了斥力势能进行比较，可能简化了处理或有特定原因
            % 通常应该使用总势能 U = Uatt + Urep
            Ubefore = Urepbefore; % 当前点的势能 (仅斥力)
            Urandom = Ureprandom; % 随机点的势能 (仅斥力)
            Udeerta = Urandom - Ubefore; % 能量差
            
            % --- d. Metropolis 接受准则 ---
            if (Udeerta <= 0) % 如果随机点能量更低 (斥力更小)
                IfTrappedcounterWhile2 = IfTrappedcounterWhile2 + 1; % 接受优解计数
                nextPoint = randomPoint; % 接受该随机点作为下一步
                ifObtained = 1;
            else % 如果随机点能量更高 (斥力更大)
                IfTrappedcounterWhile3 = IfTrappedcounterWhile3 + 1; % 尝试差解计数
                T = T * a; % 温度下降 (冷却)
                % 计算接受概率 p = exp(-deltaU / T)
                prob_accept = exp(-Udeerta / T);
                % p(IfTrappedcounter) = prob_accept; % 记录概率 (似乎未使用)
                randomP_threshold = 0.9; % 设置一个固定的接受阈值 (逻辑可疑，通常与随机数比较)
                                       % 正确做法: if prob_accept > rand(1)
                % if(p(IfTrappedcounter) > randomP(IfTrappedcounter)) % 原代码比较逻辑
                if (prob_accept > rand(1)) % 修正后的 Metropolis 准则
                    nextPoint = randomPoint; % 以一定概率接受较差解
                    ifObtained = 1;
                end
            end
            
            % --- e. 更新路径点 --- 
            if (ifObtained == 1) % 如果找到了下一步的点 (无论是更优还是接受的较差解)
                j = j + 1; % 路径点计数增加
                currentPoint = nextPoint; % 更新当前点
                goalPoint(j,:) = currentPoint; % 将新点加入路径序列
                
                % --- f. 绘制路径 --- 
                plot(finalPoint(1), finalPoint(2), 'hg', startPoint(1), startPoint(2), 'hg', goalPoint(j-1:j, 1), goalPoint(j-1:j, 2), '.-b');
                drawnow; % 更新显示
            end
            
            % --- g. 跳出模拟退火条件 --- 
            % 计算当前点距离陷入点的距离
            runDistance = norm(goalPoint(j,:) - goalPoint(jTrapped,:)); 
            % 如果移动距离超过一个退火步长，认为已跳出局部最小值
            if (runDistance > tuihuostepSize) 
                break; % 跳出模拟退火内循环
            end
            % 添加一个内循环的最大次数限制，防止死循环
            if IfTrappedcounterWhile > 500 % 例如最多尝试 500 次
                 warning('Simulated annealing inner loop exceeded max iterations.');
                 br = 1; % 设置跳出主循环标志
                 break;
            end
        end % 结束模拟退火内循环 (while(1))
        
        if br == 1 % 如果内循环强制跳出，也跳出主循环
            break;
        end
        
    else % --- 4. 未陷入局部最小值，正常移动 --- 
        % 检查动态障碍物是否与目标点重合 (特殊情况处理)
        dynamic_obstacle_indices = [d, d2];
        if map == 3
            dynamic_obstacle_indices = [d, d2, d+5, d+6];
        end
        for obs_idx = dynamic_obstacle_indices
            if isequal(round(zimubiaodian), round(obstaclePoint(obs_idx,:))) % 使用 round 比较，允许微小误差
                 warning('Dynamic obstacle collided with the target point.');
                 br = 1; % 设置跳出标志
                 break;
            end
        end
        if br == 1
            break; % 跳出主循环
        end
        
        % 计算下一步的坐标
        nextPoint(1) = currentPoint(1) + stepSize * cos(angleNextStep);
        nextPoint(2) = currentPoint(2) + stepSize * sin(angleNextStep);
        
        % --- 碰撞检测 (正常移动) --- 
        ifCollided_normal = 0;
        for i = 1:obstacleNum
            dist_to_obs = norm(nextPoint - obstaclePoint(i,:));
            if dist_to_obs <= obstacleR % 使用实际半径进行碰撞检测
                ifCollided_normal = 1;
                % 如果下一步会碰撞，可以选择停留在原地或采取其他避障策略
                % 这里简单地停留在原地
                nextPoint = currentPoint; 
                warning('Collision detected during normal step. Staying in place.');
                break;
            end
        end
        
        % 更新当前点和路径
        currentPoint = nextPoint;
        j = j + 1;
        goalPoint(j,:) = currentPoint;
        
        % --- 绘制路径 --- 
        plot(finalPoint(1), finalPoint(2), 'hg', startPoint(1), startPoint(2), 'hg', goalPoint(j-1:j, 1), goalPoint(j-1:j, 2), '.-b');
        drawnow;
    end % 结束 if (isTrapped)

    % --- 5. 判断是否到达目标点 --- 
    distanceGoal = norm(currentPoint - finalPoint);
    if (distanceGoal <= purposeDistance)
        disp('Reached the target!');
        break; % 到达目标，跳出主循环
    end
    
    % --- 动态障碍物更新 (如果需要在此循环内更新) ---
    % 如果动态障碍物的位置需要在每次迭代时更新，可以在这里添加逻辑
    % 例如: f = f + delta_f; f2 = f2 + delta_f2;
    % 然后再次执行动态障碍物位置更新的代码块
    % 注意：当前代码结构似乎是在每次调用 maintest 时更新一次动态障碍物

end % 结束主循环 (while(j < counter))

% --- 输出结果 --- 
if j >= counter
    warning('Reached maximum iterations without reaching the target.');
end
output = goalPoint; % 返回生成的路径点序列
toc; % 停止计时器并显示运行时间

end