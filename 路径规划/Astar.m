%% A* 路径规划算法实现
% 本脚本实现了 A* 搜索算法，用于在带有障碍物的网格地图上寻找最优路径。
% 它包括针对不同场景的地图生成、核心 A* 逻辑、路径回溯和可视化。
% 它还包含一个可选的路径平滑部分（已注释掉）以及通过调用 'maintest' 函数进行混合规划。
%
% 依赖/调用:
%   - maintest.m: 用于混合规划，可能实现了人工势场法和模拟退火算法。

%% 1. 初始化设置
%--------------------------------------------------------------------------
% 清理环境
close all;  % 关闭所有之前打开的图形窗口
clc;        % 清空命令行窗口
clear;      % 清除工作区中的所有变量

% 循环处理三种不同的地图配置
for map = 1:3
    fprintf('Processing Map %d\n', map); % 打印当前处理的地图编号
    
    % 地图尺寸设置 (内部网格大小)
    m = 30;  % 地图行数
    n = 30;  % 地图列数
    
    % 起点和终点设置
    Spoint = [3 3];      % 起点坐标 [行, 列]
    Spoint2 = Spoint;     % 备份起点坐标，用于后续绘图
    
    % 根据地图编号设置终点
    if map == 1 || map == 3
        Epoint = [27 20]; % 地图1和3的终点坐标 [行, 列]
    elseif map == 2
        Epoint = [15 15]; % 地图2的终点坐标 [行, 列]
    end
    Epoint2 = Epoint;    % 备份终点坐标，用于后续绘图
    
    linshimubiaodian = []; % 初始化临时目标点数组 (似乎用于存储路径上的关键点)

    %% 2. 生成地图矩阵 (Matrix)
    %--------------------------------------------------------------------------
    % Matrix: (m+2) x (n+2) 大小的矩阵
    % -inf: 代表障碍物或边界，不可通行
    % inf:  代表可自由通行的区域
    % 0:    起点位置的初始G值
    % 其他正数: 计算得到的G值 (从起点到该点的实际代价)
    
    % 初始化地图矩阵，四周边界设置为障碍物
    Matrix = inf(m + 2, n + 2); % 先全部初始化为可通行
    Matrix(1, :) = -inf;        % 第一行设置为障碍物
    Matrix(m + 2, :) = -inf;    % 最后一行设置为障碍物
    Matrix(:, 1) = -inf;        % 第一列设置为障碍物
    Matrix(:, n + 2) = -inf;    % 最后一列设置为障碍物

    % 根据不同的地图编号 (map) 添加内部障碍物
    % --- 地图 1 配置 --- 
    if map == 1
        % 添加水平障碍物
        Matrix(5, 2:10) = -inf;
        Matrix(24, 2:15) = -inf;
        Matrix(10, 9:24) = -inf;
        Matrix(15, 20:31) = -inf;
        Matrix(20, 5:20) = -inf;
        Matrix(28, 18:27) = -inf;
        % 添加垂直障碍物
        Matrix(2:6, 18) = -inf;
        Matrix(17:20, 5) = -inf;
        Matrix(23:25, 20) = -inf;
        Matrix(13:17, 13) = -inf;
    end
    
    % --- 地图 2 配置 --- 
    if map == 2
        % 添加外围障碍物 (形成类似迷宫的结构)
        Matrix(5, 2:28) = -inf;   % 顶部
        Matrix(5:27, 28) = -inf;  % 右侧
        Matrix(28, 2:24) = -inf;  % 底部
        % 添加内部障碍物
        Matrix(9:28, 24) = -inf;
        Matrix(8, 2:19) = -inf;
        Matrix(8:12, 19) = -inf;
        Matrix(15:25, 19) = -inf;
        Matrix(11:16, 17) = -inf;
        Matrix(19, 10:18) = -inf;
        Matrix(11:19, 10) = -inf;
        Matrix(15, 2:9) = -inf;
        Matrix(16:25, 5) = -inf;
        Matrix(25, 6:15) = -inf;
    end

    % --- 地图 3 配置 --- 
    if map == 3
        % 添加分散的障碍物块
        Matrix(7, 2:5) = -inf;
        Matrix(10, 16:31) = -inf;
        Matrix(10, 2:4) = -inf;
        Matrix(18, 2:4) = -inf;
        Matrix(26, 17:20) = -inf;
        Matrix(24, 17:22) = -inf;
        % 添加垂直障碍物
        Matrix(17:20, 10) = -inf;
        Matrix(8:10, 5) = -inf;
        Matrix(18:28, 5) = -inf;
        Matrix(18:20, 7) = -inf;
        Matrix(2:10, 15) = -inf;
        Matrix(16:21, 16) = -inf;
        Matrix(16, 16:31) = -inf;
        Matrix(22, 16:32) = -inf; % 注意：这里 j=32 超出了 n+1=31 的范围，可能需要调整为 31
        Matrix(28, 6:32) = -inf;  % 注意：这里 j=32 超出了 n+1=31 的范围，可能需要调整为 31
        Matrix(15:20, 13) = -inf;
        % 修正超出边界的索引
        if n+1 < 32
            Matrix(22, 16:n+1) = -inf;
            Matrix(28, 6:n+1) = -inf;
        else
             Matrix(22, 16:32) = -inf;
             Matrix(28, 6:32) = -inf;
        end
    end
    
    % 提取障碍物坐标 (用于后续可能的其他算法，如maintest)
    Aobstacle = []; % 初始化障碍物坐标数组
    obhang = 1;     % 障碍物数组行索引
    for i = 1:m+2
        for j = 1:n+2
            if Matrix(i, j) == -inf
               Aobstacle(obhang, :) = [i j]; % 存储障碍物坐标
               obhang = obhang + 1;
            end
        end
    end

    %% 3. A* 算法核心实现
    %--------------------------------------------------------------------------
    
    % --- 3.1 初始化 A* 相关矩阵 --- 
    Matrix(Spoint(1), Spoint(2)) = 0; % 起点的 G 值设为 0
    Matrix(Epoint(1), Epoint(2)) = inf; % 终点初始设为可达 (G值将在搜索中更新)
    
    G = Matrix; % G 矩阵: 存储从起点到每个点的实际代价 (初始化为地图状态)
    F = Matrix; % F 矩阵: 存储每个点的评估函数值 F = G + H (初始化为地图状态)
    
    % openlist: 标记待探索的节点。这里用矩阵表示，值为 0 表示在 openlist 中
    %           值为 inf 表示未访问过，值为 -inf 表示障碍物
    openlist = Matrix; 
    openlist(Spoint(1), Spoint(2)) = 0; % 将起点加入 openlist
    
    % closelist: 标记已探索过的节点。值为 1 表示在 closelist 中
    closelist = zeros(m + 2, n + 2); % 初始化 closelist 全为 0
    % 将障碍物区域直接加入 closelist，避免探索
    closelist(Matrix == -inf) = 1; 
    
    % parentx, parenty: 存储每个节点的父节点坐标，用于路径回溯
    parentx = zeros(m + 2, n + 2);
    parenty = zeros(m + 2, n + 2);
    
    buchangzengliang = 0; % 步长增量计数器 (似乎用于路径回溯时的采样)

    % --- 3.2 初始化绘图 --- 
    figure; % 创建新的图形窗口
    hold on; % 保持当前图形，以便后续添加内容
    title(['Route planing with A* algorithms - Map ', num2str(map)]); % 设置图形标题
    axis([0 m+3 0 n+3]); % 设置坐标轴范围
    axis equal; % 设置坐标轴比例相等
    grid on;    % 显示网格
    
    % 绘制障碍物 (黑色方块)
    for i = 1:m+2
        for j = 1:n+2
            if Matrix(i, j) == -inf
                rectangle('Position', [(i-0.5), (j-0.5), 1, 1], 'FaceColor', 'k');
            end
        end
    end
    
    % 绘制起点和终点 (蓝色圆圈)
    plot(Spoint(1), Spoint(2), 'bo', 'MarkerFaceColor', 'b', 'MarkerSize', 8); % 起点
    plot(Epoint(1), Epoint(2), 'ro', 'MarkerFaceColor', 'r', 'MarkerSize', 8); % 终点
    drawnow; % 立即显示绘图

    % --- 3.3 A* 主循环 --- 
    while (1) % 持续循环直到找到路径或确定无解
        num = inf; % 初始化当前 openlist 中最小的 F 值
        Nextpoint = [-1 -1]; % 初始化下一个要探索的节点坐标
        
        % 1. 在 openlist 中寻找 F 值最小的节点
        % 遍历所有网格点 (效率较低，对于大型地图可以使用优先队列优化)
        for p = 1:m+2
            for q = 1:n+2
                % 如果节点在 openlist 中 (值为0) 且不在 closelist 中 (值不为1)
                if (openlist(p, q) == 0 && closelist(p, q) ~= 1)
                    % 如果当前节点的 F 值小于已记录的最小值 num
                    if (F(p, q) >= 0 && num > F(p, q)) % F(p,q)>=0 确保不是障碍物
                        num = F(p, q);      % 更新最小值 num
                        Nextpoint = [p, q]; % 更新下一个要探索的节点 Nextpoint
                    end
                end
            end
        end
        
        % 检查是否找到路径或无解
        if Nextpoint(1) == -1 || num == inf % 如果 openlist 为空 (Nextpoint 未更新) 或找不到可达节点 (num 仍为 inf)
            disp('No path found!'); % 显示未找到路径信息
            break; % 退出主循环
        end
        
        % 2. 将 Nextpoint 从 openlist 移到 closelist
        closelist(Nextpoint(1), Nextpoint(2)) = 1; % 标记为已探索
        openlist(Nextpoint(1), Nextpoint(2)) = inf; % 从 openlist 中移除 (标记为非 open)
        % 可选：在图上标记已探索节点
        % plot(Nextpoint(1), Nextpoint(2), 'cx'); 
        % drawnow;
        
        % 3. 检查 Nextpoint 是否为终点
        if Nextpoint(1) == Epoint(1) && Nextpoint(2) == Epoint(2)
            disp('Path found!'); % 显示找到路径信息
            break; % 找到终点，退出主循环
        end

        % 4. 探索 Nextpoint 的 8 个邻居节点
        for i = 1:3 % 邻居相对行偏移: -1, 0, 1 (对应 i=1, 2, 3)
            for j = 1:3 % 邻居相对列偏移: -1, 0, 1 (对应 j=1, 2, 3)
                
                neighbor_row = Nextpoint(1) - 2 + i;
                neighbor_col = Nextpoint(2) - 2 + j;
                
                % 跳过 Nextpoint 本身 或 已经在 closelist 中的邻居
                if (i == 2 && j == 2) || closelist(neighbor_row, neighbor_col) == 1
                    continue;
                end
                
                % 计算从 Nextpoint 到邻居的移动代价 (distance)
                % 对角线移动代价为 sqrt(2) ~= 1.414, 直线移动代价为 1
                if abs(i-2) + abs(j-2) == 1 % 直线移动
                    distance = 1;
                else % 对角线移动
                    distance = sqrt(2);
                end
                
                % 计算经由 Nextpoint 到达邻居的新 G 值
                new_G = G(Nextpoint(1), Nextpoint(2)) + distance;
                
                % 检查邻居是否是第一次访问 (G值为inf) 或者找到了更优路径
                if G(neighbor_row, neighbor_col) == inf || new_G < G(neighbor_row, neighbor_col)
                    % 更新邻居的 G 值
                    G(neighbor_row, neighbor_col) = new_G;
                    
                    % 计算启发式函数 H 值 (从邻居到终点的估计代价)
                    % 使用对角距离 (Diagonal Distance) 作为启发式函数
                    dx = abs(neighbor_row - Epoint(1));
                    dy = abs(neighbor_col - Epoint(2));
                    H_diagonal = min(dx, dy); % 对角线移动步数
                    H_straight = dx + dy;     % 总的曼哈顿距离
                    % H = D2 * H_diagonal + D * (H_straight - 2 * H_diagonal)
                    % D=1 (直线代价), D2=sqrt(2) (对角线代价)
                    H = sqrt(2) * H_diagonal + (H_straight - 2 * H_diagonal);
                    % 备选启发式函数 (注释掉的):
                    % H = sqrt((neighbor_row - Epoint(1))^2 + (neighbor_col - Epoint(2))^2); % 欧氏距离
                    % H = max(dx, dy); % 切比雪夫距离
                    
                    % 计算邻居的 F 值
                    F(neighbor_row, neighbor_col) = new_G + H;
                    
                    % 更新邻居的父节点
                    parentx(neighbor_row, neighbor_col) = Nextpoint(1);
                    parenty(neighbor_row, neighbor_col) = Nextpoint(2);
                    
                    % 将邻居加入 openlist (如果它不在 openlist 中的话)
                    if openlist(neighbor_row, neighbor_col) ~= 0
                        openlist(neighbor_row, neighbor_col) = 0; % 标记为在 openlist 中
                        % 可选：在图上标记 openlist 节点
                        % plot(neighbor_row, neighbor_col, 'gs'); 
                        % drawnow;
                    end
                end
            end
        end
    end % --- A* 主循环结束 --- 

    %% 4. 路径回溯与可视化
    %--------------------------------------------------------------------------
    P = []; % 初始化路径坐标数组
    linshijuzhen = []; % 初始化临时路径点矩阵 (似乎用于存储采样点)
    s = 1; % 路径点计数器
    linshicanshu = 0; % 临时参数/计数器
    maxlinshicanshu = 0; % 最大临时参数

    % 从终点开始回溯，直到起点
    current_point = Epoint; % 当前回溯点初始化为终点
    if num ~= inf % 仅在找到路径时执行回溯
        while(1)
            % 在图上绘制路径点 (蓝色十字)
            plot(current_point(1), current_point(2), 'b+', 'MarkerSize', 6);
            drawnow;
            
            % 存储路径点
            P(s, :) = current_point;
            s = s + 1;
            
            % --- 路径采样逻辑 (似乎每隔2步或到达终点时采样) --- 
            if (buchangzengliang == 2 || isequal(current_point, Epoint2))
                buchangzengliang = 0; % 重置步长计数器
                linshicanshu = linshicanshu + 1;
                linshijuzhen(linshicanshu, :) = current_point; % 存储采样点
                % plot(current_point(1), current_point(2),'rp'); % 可选：绘制采样点
            end
            buchangzengliang = buchangzengliang + 1;
            % --- 采样逻辑结束 ---
            
            % 检查是否回溯到起点
            parent_x = parentx(current_point(1), current_point(2));
            parent_y = parenty(current_point(1), current_point(2));
            if parent_x == Spoint(1) && parent_y == Spoint(2)
                P(s, :) = [parent_x, parent_y]; % 将起点加入路径
                plot(parent_x, parent_y, 'b+', 'MarkerSize', 6); % 绘制起点路径标记
                drawnow;
                break; % 到达起点，结束回溯
            end
            
            % 更新当前回溯点为其父节点
            current_point = [parent_x, parent_y];
            
            % 安全检查：防止因父节点记录错误导致的死循环
            if parent_x == 0 && parent_y == 0 
                disp('Error during path reconstruction: Parent not found.');
                break;
            end
        end
        maxlinshicanshu = linshicanshu; % 记录采样点总数
        P = flipud(P); % 将路径反转，使其从起点到终点
        
        % 绘制最终路径 (蓝色实线)
        plot(P(:, 1), P(:, 2), 'b-', 'LineWidth', 1.5);
        drawnow;
        
        % 添加图例
        legend('Start', 'End', 'Obstacles', 'Explored Path', 'Final Path');
    else
        legend('Start', 'End', 'Obstacles'); % 如果未找到路径，只显示基本图例
    end
    hold off; % 释放图形保持状态

    %% 5. 路径优化与混合规划 (可选部分)
    %--------------------------------------------------------------------------
    % 这部分代码似乎尝试进行路径平滑或调用其他规划算法 (maintest)
    
    % --- 5.1 绘制原始 A* 路径 (新图窗) --- 
    if num ~= inf % 仅在找到路径时执行
        figure; % 创建新的图形窗口
        hold on;
        title(['Original A* Path - Map ', num2str(map)]);
        axis([0 m+3 0 n+3]);
        axis equal;
        grid on;
        % 绘制障碍物
        for i = 1:m+2
            for j = 1:n+2
                if Matrix(i, j) == -inf
                    rectangle('Position', [(i-0.5), (j-0.5), 1, 1], 'FaceColor', 'k');
                end
            end
        end
        % 绘制起点和终点
        plot(Spoint2(1), Spoint2(2), 'bp', 'MarkerFaceColor', 'b', 'MarkerSize', 10); % 起点 (方块)
        plot(Epoint2(1), Epoint2(2), 'rp', 'MarkerFaceColor', 'r', 'MarkerSize', 10); % 终点 (方块)
        % 绘制 A* 路径
        plot(P(:, 1), P(:, 2), 'b-o', 'LineWidth', 1, 'MarkerSize', 4); 
        hold off;
    end
    
    % --- 5.2 路径平滑 (使用 spcrv，但被注释掉了) --- 
    % a = P(:, 1)'; % 获取 x 坐标
    % b = P(:, 2)'; % 获取 y 坐标
    % % 使用 spcrv 进行 B 样条曲线拟合，需要 Curve Fitting Toolbox
    % try 
    %     values = spcrv([[a(1) a a(end)];[b(1) b b(end)]], 3); % 3次 B 样条
    %     figure; % 创建新图窗显示平滑路径
    %     hold on;
    %     title(['Smoothed Path (spcrv) - Map ', num2str(map)]);
    %     axis([0 m+3 0 n+3]);
    %     axis equal;
    %     grid on;
    %     % 绘制障碍物
    %     for i = 1:m+2
    %         for j = 1:n+2
    %             if Matrix(i, j) == -inf
    %                 rectangle('Position', [(i-0.5), (j-0.5), 1, 1], 'FaceColor', 'k');
    %             end
    %         end
    %     end
    %     % 绘制起点和终点
    %     plot(Spoint2(1), Spoint2(2), 'bp', 'MarkerFaceColor', 'b', 'MarkerSize', 10);
    %     plot(Epoint2(1), Epoint2(2), 'rp', 'MarkerFaceColor', 'r', 'MarkerSize', 10);
    %     % 绘制平滑路径
    %     plot(values(1,:), values(2,:), 'r-', 'LineWidth', 1.5);
    %     hold off;
    % catch ME
    %     disp('Curve Fitting Toolbox not available or spcrv failed.');
    %     disp(ME.message);
    % end
    
    % --- 5.3 混合规划 (调用 maintest 函数) --- 
    % 这部分代码调用一个名为 maintest 的外部函数，似乎是进行某种混合规划
    % 它使用了 A* 路径上的采样点 (linshijuzhen) 作为子目标点
    if num ~= inf && exist('maintest', 'file') % 检查是否找到路径且 maintest 函数存在
        figure; % 创建新的图形窗口用于显示混合规划结果
        hold on;
        title(['Mixed Path Planning (A* + maintest) - Map ', num2str(map)]);
        axis([0 m+3 0 n+3]);
        axis equal;
        grid on;
        % 绘制障碍物
        for i = 1:m+2
            for j = 1:n+2
                if Matrix(i, j) == -inf
                    rectangle('Position', [(i-0.5), (j-0.5), 1, 1], 'FaceColor', 'k');
                end
            end
        end
        % 绘制起点和终点
        plot(Spoint2(1), Spoint2(2), 'bo', 'MarkerFaceColor', 'b', 'MarkerSize', 8); % 起点
        plot(Epoint2(1), Epoint2(2), 'ro', 'MarkerFaceColor', 'r', 'MarkerSize', 8); % 终点
        % 绘制 A* 找到的采样点 (红色五角星)
        if ~isempty(linshijuzhen)
            plot(linshijuzhen(:, 1), linshijuzhen(:, 2), 'rp', 'MarkerSize', 8);
        end
        
        current_Spoint = Spoint; % 初始化混合规划的当前起点
        % 从最后一个采样点开始，反向调用 maintest
        for p = maxlinshicanshu:-1:1
            zimubiaodian = [linshijuzhen(p, 1), linshijuzhen(p, 2)]; % 当前子目标点
            
            % --- 设置 maintest 的参数 (这些参数含义不明，需要查看 maintest 函数) ---
            d = 95; d2 = 96; f = 10; f2 = 9999;
            if map == 1
                f = 10;
                if mod(p, 2) == 0
                    d = 97; d2 = 98; f = 9;
                end
                if p < (maxlinshicanshu - 3)
                    f2 = 8;
                end
            elseif map == 2
                f = 9;
                if mod(p, 2) == 0
                    d = 97; d2 = 98; f = 8;
                end
                if p < (maxlinshicanshu - 3)
                    f2 = 25;
                end
            elseif map == 3
                f = 6 + (maxlinshicanshu - p);
                 if p < (maxlinshicanshu - 3)
                     f2 = 14;
                 end
            end
            % --- 参数设置结束 ---
            
            fprintf('Calling maintest from [%d, %d] to [%d, %d]\n', current_Spoint(1), current_Spoint(2), zimubiaodian(1), zimubiaodian(2));
            try
                % 调用 maintest 函数进行规划 (基于人工势场法和模拟退火)
                % 输入: 子目标点, 障碍物, 当前段起点, 动态障碍物索引及参数, 地图标识等
                % 输出: 规划段的终点 (作为下一段的起点)
                output_spoint = maintest(zimubiaodian, Aobstacle, current_Spoint, d, d2, f, f2, map, p, Epoint2);
                % 检查 output_spoint 是否有效，如果无效则停止
                if isempty(output_spoint) || ~isnumeric(output_spoint) || numel(output_spoint) ~= 2
                     fprintf('Warning: maintest returned invalid output for segment %d. Stopping mixed planning.\n', p);
                     break;
                end
                current_Spoint = output_spoint; % 更新下一个规划段的起点
            catch ME
                fprintf('Error calling maintest for segment %d: %s\n', p, ME.message);
                break; % 如果 maintest 出错，则停止混合规划
            end
        end
        hold off;
    elseif num == inf
         disp('Skipping mixed planning because no A* path was found.');
    elseif ~exist('maintest', 'file')
         disp('Skipping mixed planning because maintest.m was not found.');
    end
    
    fprintf('Finished processing Map %d\n\n', map);
    % pause(1); % 可选：暂停1秒以便观察每个地图的结果
    
end % --- 地图循环结束 --- 

% 清理最后的变量 (可选)
% clc; % 不建议在脚本末尾清空命令行
% clear; % 不建议在脚本末尾清除所有变量，除非确实需要





