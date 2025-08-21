function checkLine = check_lineA(line, obstaclePoint, obstacleR, obstacleNum)
% CHECK_LINEA 检查给定线段是否与圆形障碍物发生碰撞 (基于包围盒和坐标变换)
% 输入:
%   line: 2x2 矩阵，表示线段的起点和终点坐标 [x1, y1; x2, y2]
%   obstaclePoint: N x 2 矩阵，表示 N 个圆形障碍物的中心坐标 [x, y]
%   obstacleR: 标量，表示圆形障碍物的半径
%   obstacleNum: 标量，表示障碍物的数量 N
% 输出:
%   checkLine: 标量，1 表示线段安全 (不碰撞)，0 表示线段与障碍物碰撞

checkLine = 1; % 默认假设线段是安全的 (不碰撞)

% 计算线段的角度 (弧度)
theta1 = atan2(line(2,2) - line(1,2), line(2,1) - line(1,1));

% 定义一个围绕线段的矩形包围盒的半宽度 (这里设为半径的 1/5，可能需要调整)
% 这个值决定了碰撞检测的敏感度，值越小，越容易误判为碰撞；值越大，越可能漏判
rectangleLine1 = obstacleR / 5; 

% 计算线段的长度
CA = norm(line(2,:) - line(1,:));
% 计算线段半长度在 x 轴上的投影 (用于定义旋转后的包围盒)
OA = CA / 2;
rectangleLine2 = abs(OA * cos(theta1)); % 包围盒半长度 (沿线段方向)

% 遍历所有障碍物
for i = 1:obstacleNum
    % --- 步骤 1: 粗略检查 --- 
    % 计算障碍物中心到线段的垂直距离
    h = pointToLine(obstaclePoint(i,:), line);
    
    % 如果垂直距离大于两倍半径，则该障碍物肯定不会与线段碰撞，继续检查下一个障碍物
    % 这里的 2*obstacleR 是一个比较宽松的阈值，可以根据需要调整
    if (h > 2 * obstacleR) 
        continue;
    else
        % --- 步骤 2: 精确检查 (坐标变换法) --- 
        % 如果垂直距离较近，则需要进行更精确的检查
        
        % 定义旋转后包围盒右上角的坐标 (相对于线段中心)
        A = [rectangleLine2, rectangleLine1]; % [半长, 半宽]
        % 其他角点 B, C, D 可以类似定义，但在此算法中未使用
        % B = [rectangleLine2, -rectangleLine1];
        % C = [-rectangleLine2, -rectangleLine1];
        % D = [-rectangleLine2, rectangleLine1];
        
        % 计算线段中心点坐标
        rectangleCenter(1) = (line(1,1) + line(2,1)) / 2;
        rectangleCenter(2) = (line(1,2) + line(2,2)) / 2;
        
        % 将障碍物中心坐标转换到以线段中心为原点的坐标系
        obstaclePoint_rel(1) = obstaclePoint(i,1) - rectangleCenter(1);
        obstaclePoint_rel(2) = obstaclePoint(i,2) - rectangleCenter(2);
        
        % 计算障碍物中心到线段中心的距离 OP 和角度 theta2 (在新坐标系中)
        OP = norm(obstaclePoint_rel);
        theta2 = atan2(obstaclePoint_rel(2), obstaclePoint_rel(1));
        
        % 将障碍物中心坐标旋转 -theta1 角度，使线段与 x 轴平行
        obstaclePoint_rot(1) = OP * cos(theta2 - theta1);
        obstaclePoint_rot(2) = OP * sin(theta2 - theta1);
        
        % 将旋转后的坐标移到第一象限，简化后续判断
        obstaclePoint_rot(1) = abs(obstaclePoint_rot(1));
        obstaclePoint_rot(2) = abs(obstaclePoint_rot(2));
        
        % --- 步骤 3: 判断碰撞 --- 
        % 计算旋转后的障碍物中心点相对于包围盒右上角 A 的相对坐标 (x, y)
        x = obstaclePoint_rot(1) - A(1);
        y = obstaclePoint_rot(2) - A(2);
        
        % 根据相对坐标 (x, y) 判断障碍物中心点在包围盒的哪个区域
        if ((x > 0) && (y > 0)) % 区域 1: 右上角外部
            % 计算障碍物中心到包围盒右上角 A 的距离向量 AP
            AP(1) = x;
            AP(2) = y;
        elseif ((x < 0) && (y > 0)) % 区域 2: 上方外部 (但在左右边界内)
            % 障碍物中心到包围盒上边的最短距离向量 AP (只有 y 分量)
            AP(1) = 0;
            AP(2) = y;
        elseif ((x > 0) && (y < 0)) % 区域 3: 右侧外部 (但在上下边界内)
            % 障碍物中心到包围盒右边的最短距离向量 AP (只有 x 分量)
            AP(1) = x;
            AP(2) = 0;
        else % 区域 4: 包围盒内部或边上 (x <= 0 and y <= 0)
            % 障碍物中心在包围盒内部或边上，认为发生碰撞
            checkLine = 0; % 标记为碰撞
            break; % 无需检查其他障碍物，直接退出循环
        end
        
        % 计算障碍物中心到包围盒边界的最短距离 AP_length
        AP_length = norm(AP);
        
        % 如果最短距离大于障碍物半径，则不碰撞，继续检查下一个障碍物
        if (AP_length > obstacleR)
            continue;
        else
            % 如果最短距离小于等于障碍物半径，则发生碰撞
            checkLine = 0; % 标记为碰撞
            break; % 无需检查其他障碍物，直接退出循环
        end
    end
end

end

% --- 辅助函数 --- 
function h = pointToLine(point, line)
% POINTTOLINE 计算点到线段的垂直距离
% 输入:
%   point: 1x2 向量，表示点的坐标 [x, y]
%   line: 2x2 矩阵，表示线段的起点和终点坐标 [x1, y1; x2, y2]
% 输出:
%   h: 标量，表示点到线段的垂直距离

% 定义向量 CA: 从线段起点 A 到点 C (point)
CA(1) = line(1,1) - point(1);
CA(2) = line(1,2) - point(2);
% 定义向量 CB: 从线段终点 B 到点 C (point)
CB(1) = line(2,1) - point(1);
CB(2) = line(2,2) - point(2);
% 定义向量 AB: 从线段起点 A 到终点 B
AB(1) = line(2,1) - line(1,1);
AB(2) = line(2,2) - line(1,2);

% 计算三角形 ABC 的三边长
a = norm(CB); % 边 a = |CB|
b = norm(CA); % 边 b = |CA|
c = norm(AB); % 边 c = |AB| (线段长度)

% 使用余弦定理计算角 C 的余弦值 (cosC)
% 防止分母为零 (当 a 或 b 为 0 时，点与线段端点重合)
if a == 0 || b == 0
    h = 0; % 点在线段端点上，距离为 0
    return;
end
cosC = (a^2 + b^2 - c^2) / (2 * a * b);
% 限制 cosC 在 [-1, 1] 范围内，避免浮点误差导致 sqrt 出现虚数
cosC = max(-1, min(1, cosC)); 

% 计算角 C 的正弦值 (sinC)
sinC = sqrt(1 - cosC^2);

% 计算三角形 ABC 的面积 S = 0.5 * a * b * sin(C)
S = 0.5 * a * b * sinC;

% 计算点 C 到线段 AB 的垂直距离 h = 2 * S / c
% 防止分母 c 为零 (线段长度为 0)
if c == 0
    h = b; % 如果线段长度为0 (A, B重合)，距离为点到该重合点的距离
else
    h = 2 * S / c;
end

end