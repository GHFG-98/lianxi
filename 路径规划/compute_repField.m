function Urep = compute_repField(currentPoint, obstaclePoint, Krep, obstacleNum, influenceDistance)
% COMPUTE_REPFIELD 计算人工势场法中的总斥力势能
% 该函数计算当前点由于所有障碍物产生的斥力势能的总和。
% 斥力势能仅在障碍物的影响距离内计算，距离障碍物越近，斥力势能越大。
% 采用常见的斥力势场模型：Urep = 0.5 * Krep * (1/rho - 1/rho0)^2，其中 rho 是当前点到障碍物的距离，rho0 是影响距离。
%
% 输入:
%   currentPoint: 1x2 向量，表示当前点的坐标 [x, y]
%   obstaclePoint: N x 2 矩阵，表示 N 个障碍物的坐标 [x, y]
%   Krep: 标量，斥力增益系数 (控制斥力强度)
%   obstacleNum: 标量，表示障碍物的数量 N
%   influenceDistance: 标量，障碍物的斥力影响距离 (阈值 rho0)
% 输出:
%   Urep: 标量，当前点处的总斥力势能值 (所有障碍物产生的斥力势能之和)

% 初始化存储每个障碍物产生的斥力势能的向量
sumU = zeros(1, obstacleNum);

% 遍历所有障碍物
for i = 1:obstacleNum
    % 计算当前点到第 i 个障碍物的欧氏距离 Robstacle (rho)
    Robstacle = norm(currentPoint - obstaclePoint(i,:));
    
    % 判断当前点是否在第 i 个障碍物的影响距离内
    if Robstacle < influenceDistance
        % 如果在影响距离内，计算该障碍物产生的斥力势能
        % Urep_i = 0.5 * Krep * (1/Robstacle - 1/influenceDistance)^2
        sumU(i) = 0.5 * Krep * ((1 / Robstacle - 1 / influenceDistance)^2);
    else
        % 如果超出影响距离，该障碍物不产生斥力势能
        sumU(i) = 0;
    end
end

% 计算总斥力势能，即所有障碍物产生的斥力势能之和
Urep = sum(sumU);

end