function angle = compute_angle(currentPoint, finalPoint, obstaclePoint, obstacleNum)
% COMPUTE_ANGLE 计算从当前点指向目标点以及各个障碍物的角度
% 该函数计算从 currentPoint 出发，分别指向 finalPoint 和每个 obstaclePoint 的向量
% 与 x 轴正方向之间的夹角 (弧度)。
%
% 输入:
%   currentPoint: 1x2 向量，表示当前点的坐标 [x, y]
%   finalPoint: 1x2 向量，表示目标点的坐标 [x, y]
%   obstaclePoint: N x 2 矩阵，表示 N 个障碍物的坐标 [x, y]
%   obstacleNum: 标量，表示障碍物的数量 N
% 输出:
%   angle: 1 x (N+1) 向量，存储计算出的角度 (弧度)。
%          angle(1) 是从当前点指向目标点的角度。
%          angle(2) 到 angle(N+1) 分别是从当前点指向第 1 到第 N 个障碍物的角度。

% --- 计算指向目标点的角度 --- 
% 计算从当前点到目标点的向量 (dx, dy)
x = finalPoint(1) - currentPoint(1);
y = finalPoint(2) - currentPoint(2);
% 使用 atan2 计算该向量与 x 轴正方向的夹角 (范围: -pi 到 pi)
% atan2(y, x) 能正确处理所有象限和坐标轴上的情况
angle(1) = atan2(y, x); % 将目标点角度存储在 angle 向量的第一个元素

% --- 计算指向各个障碍物的角度 --- 
% 遍历所有障碍物
for i = 1:obstacleNum
    % 计算从当前点到第 i 个障碍物的向量 (dx, dy)
    x = obstaclePoint(i,1) - currentPoint(1);
    y = obstaclePoint(i,2) - currentPoint(2);
    % 使用 atan2 计算该向量与 x 轴正方向的夹角
    angle(i+1) = atan2(y, x); % 将第 i 个障碍物的角度存储在 angle 向量的第 (i+1) 个元素
end

end

