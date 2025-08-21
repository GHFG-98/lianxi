function Uatt = compute_attField(currentPoint, finalPoint, Katt, influenceDistance)
% COMPUTE_ATTFIELD 计算人工势场法中的引力势能
% 该函数基于当前点和目标点的位置计算引力势能。
% 采用圆锥形引力势场模型：
% - 当距离小于等于影响距离时，势能与距离的平方成正比 (二次函数)。
% - 当距离大于影响距离时，势能与距离成正比 (线性函数)。
% 这种分段函数的设计使得在远离目标时势能增长较慢，靠近目标时增长加快。
%
% 输入:
%   currentPoint: 1x2 向量，表示当前点的坐标 [x, y]
%   finalPoint: 1x2 向量，表示目标点的坐标 [x, y]
%   Katt: 标量，引力增益系数 (控制势能大小)
%   influenceDistance: 标量，引力势场的最大作用距离 (阈值)
% 输出:
%   Uatt: 标量，当前点处的引力势能值

% 计算当前点到目标点的欧氏距离 r
r = norm(finalPoint - currentPoint);

% 判断当前点是否在目标点的影响距离内
if (r <= influenceDistance)
    % 如果在影响距离内，引力势能与距离的平方成正比 (二次函数形式)
    % Uatt = 0.5 * Katt * r^2
    Uatt = 0.5 * Katt * r * r; % 计算引力势能
else
    % 如果超出影响距离，引力势能与距离成正比 (线性函数形式)
    % 这种形式确保了势能在 influenceDistance 处是连续的，
    % 但其导数 (引力) 在该点不连续 (从 Katt*r 变为 influenceDistance*Katt)。
    % 另一种常见的处理方式是 Uatt = influenceDistance * Katt * r - 0.5 * Katt * influenceDistance^2
    % 这样可以保证势能和引力都在边界处连续。
    % 当前代码采用的是：Uatt = influenceDistance * Katt * r
    Uatt = influenceDistance * Katt * r; % 计算引力势能
end

end