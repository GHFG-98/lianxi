function [Fattx, Fatty] = compute_Attract(currentPoint, finalPoint, Katt, angleGoal, influenceDistance)
% COMPUTE_ATTRACT 计算人工势场法中的引力分量
% 该函数基于当前点和目标点的位置计算引力，引力指向目标点。
% 采用圆锥形引力势场模型，当距离小于影响距离时，引力大小与距离成正比；
% 当距离大于影响距离时，引力大小保持恒定。
%
% 输入:
%   currentPoint: 1x2 向量，表示当前点的坐标 [x, y]
%   finalPoint: 1x2 向量，表示目标点的坐标 [x, y]
%   Katt: 标量，引力增益系数 (控制引力强度)
%   angleGoal: 标量，从当前点指向目标点的角度 (弧度)
%   influenceDistance: 标量，引力的最大作用距离 (阈值)
% 输出:
%   Fattx: 标量，引力在 x 轴上的分量
%   Fatty: 标量，引力在 y 轴上的分量

% 计算当前点到目标点的欧氏距离 r
r = norm(currentPoint - finalPoint);

% 判断当前点是否在目标点的影响距离内
if (r <= influenceDistance)
    % 如果在影响距离内，引力大小与距离 r 成正比 (圆锥形势场)
    Fattx = Katt * r * cos(angleGoal); % 计算 x 分量
    Fatty = Katt * r * sin(angleGoal); % 计算 y 分量
else
    % 如果超出影响距离，引力大小保持恒定，等于在影响距离边界处的引力大小
    % 这样做可以避免距离目标点太远时引力过大
    % Fattx = Katt * r * cos(angleGoal); % 原代码中此行被注释掉，表示不使用线性增长
    % Fatty = Katt * r * sin(angleGoal); % 原代码中此行被注释掉
    Fattx = influenceDistance * Katt * cos(angleGoal); % x 分量 (大小封顶)
    Fatty = influenceDistance * Katt * sin(angleGoal); % y 分量 (大小封顶)
end

end