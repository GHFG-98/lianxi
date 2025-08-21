function checkLine = check_lineB(line, obstaclePoint, obstacleR, obstacleNum)
% CHECK_LINEB 检查给定线段是否与圆形障碍物发生碰撞 (基于点到线段距离和角度判断)
% 输入:
%   line: 2x2 矩阵，表示线段的起点 A 和终点 B 坐标 [x1, y1; x2, y2]
%   obstaclePoint: N x 2 矩阵，表示 N 个圆形障碍物的中心 C 坐标 [x, y]
%   obstacleR: 标量，表示圆形障碍物的半径
%   obstacleNum: 标量，表示障碍物的数量 N
% 输出:
%   checkLine: 标量，1 表示线段安全 (不碰撞)，0 表示线段与障碍物碰撞

% 备注: 此方法与 check_lineA 不同，主要通过计算点到线段的距离，并结合角度判断投影点是否在线段内。

checkLine = 1; % 默认假设线段是安全的 (不碰撞)

% 遍历所有障碍物
for i = 1:obstacleNum
    % --- 步骤 1: 定义向量 --- 
    % 定义向量 CA: 从障碍物中心 C 到线段起点 A
    CA(1,1) = line(1,1) - obstaclePoint(i,1);
    CA(1,2) = line(1,2) - obstaclePoint(i,2);
    % 定义向量 CB: 从障碍物中心 C 到线段终点 B
    CB(1,1) = line(2,1) - obstaclePoint(i,1);
    CB(1,2) = line(2,2) - obstaclePoint(i,2);
    % 定义向量 AB: 从线段起点 A 到终点 B
    AB(1,1) = line(2,1) - line(1,1);
    AB(1,2) = line(2,2) - line(1,2);

    % --- 步骤 2: 计算点到线段的垂直距离 h --- 
    % 计算三角形 ABC 的三边长
    a = norm(CB); % 边 a = |CB|
    b = norm(CA); % 边 b = |CA|
    c = norm(AB); % 边 c = |AB| (线段长度)

    % 防止分母为零 (a 或 b 为 0，表示障碍物中心与线段端点重合)
    if a == 0 || b == 0
        % 如果障碍物中心与线段端点重合，且半径大于0，则一定碰撞
        if obstacleR > 0 
            checkLine = 0;
            break;
        else % 如果半径也为0，则不碰撞 (理论情况)
            continue;
        end
    end
    % 防止分母为零 (c 为 0，表示线段起点终点重合)
    if c == 0
        % 如果线段长度为0，距离为障碍物中心到该点的距离 b (或 a)
        h = b; 
    else
        % 使用余弦定理计算角 C 的余弦值 (cosC)
        cosC = (a^2 + b^2 - c^2) / (2 * a * b);
        % 限制 cosC 在 [-1, 1] 范围内，避免浮点误差
        cosC = max(-1, min(1, cosC));
        % 计算角 C 的正弦值 (sinC)
        sinC = sqrt(1 - cosC^2);
        % 计算三角形 ABC 的面积 S
        S = 0.5 * a * b * sinC;
        % 计算点 C 到线段 AB 的垂直距离 h = 2 * S / c
        h = 2 * S / c;
    end

    % --- 步骤 3: 碰撞判断 --- 
    % 如果垂直距离大于两倍半径 (宽松判断)，认为不碰撞，继续检查下一个障碍物
    % 这个阈值可以调整，2*obstacleR 比较保守
    if (h > obstacleR) % 注意：这里原代码是 2*obstacleR，但逻辑上应为 obstacleR
        continue;
    else
        % 如果垂直距离小于等于半径，需要进一步判断障碍物中心的投影是否在线段 AB 内部
        
        % 计算向量 CA 和 CB 的点积
        CACB = CA(1,1) * CB(1,1) + CA(1,2) * CB(1,2);
        
        % 点积 CACB 的含义:
        % CACB > 0: 表示角 ACB 是锐角。这意味着障碍物中心 C 在线段 AB 延长线之外，其到直线 AB 的垂足不在线段 AB 上。
        %           此时，障碍物中心离线段 AB 最近的点是 A 或 B。由于 h <= obstacleR，需要检查 C 到 A 和 C 到 B 的距离。
        %           如果 b <= obstacleR 或 a <= obstacleR，则碰撞。
        % CACB = 0: 表示角 ACB 是直角。垂足是 A 或 B。
        %           此时，障碍物中心离线段 AB 最近的点是 A 或 B。如果 b <= obstacleR 或 a <= obstacleR，则碰撞。
        % CACB < 0: 表示角 ACB 是钝角。这意味着障碍物中心 C 在线段 AB 之间，其到直线 AB 的垂足落在线段 AB 上。
        %           此时，障碍物中心离线段 AB 的最短距离就是垂直距离 h。因为 h <= obstacleR，所以一定发生碰撞。
        
        % 综合判断:
        % 如果角 ACB 是锐角 (CACB > 0)，且障碍物中心到两个端点的距离都大于半径 (b > obstacleR 且 a > obstacleR)，则不碰撞。
        % 否则 (角 ACB 是钝角或直角 CACB <= 0，或者角 ACB 是锐角但 b <= obstacleR 或 a <= obstacleR)，则碰撞。
        
        % 原代码逻辑：如果 CACB > 0 (锐角)，则 continue (认为不碰撞)。这忽略了端点碰撞的情况。
        %            如果 CACB <= 0 (钝角或直角)，则认为碰撞。
        % 修正后的逻辑应该更严谨:
        if CACB <= 0 % 钝角或直角，垂足在线段内，h <= obstacleR，必碰撞
            checkLine = 0;
            break;
        else % 锐角，垂足在线段外
            % 检查障碍物中心到线段端点的距离
            if b <= obstacleR || a <= obstacleR % 如果到任一端点的距离小于等于半径，则碰撞
                checkLine = 0;
                break;
            else % 否则不碰撞
                continue;
            end
        end
        % --- 原代码逻辑 (有缺陷) ---
%         if(CACB > 0) % 如果角 ACB 是锐角
%             continue; % 直接认为不碰撞 (错误，未考虑端点碰撞)
%         else % 如果角 ACB 是钝角或直角
%             checkLine = 0; % 认为碰撞
%             break;
%         end
        % --- 原代码逻辑结束 ---
    end
end

end