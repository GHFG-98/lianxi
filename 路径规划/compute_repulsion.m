function [Frepx, Frepy] = compute_repulsion(currentPoint, obstaclePoint, Krep, angle, obstacleNum, influenceDistance)
% COMPUTE_REPULSION 计算人工势场法中的总斥力
% 该函数计算由所有障碍物在当前点产生的总斥力（分解为 x 和 y 分量）。
% 斥力是斥力势场 Urep 的负梯度，方向是从障碍物指向当前点。
% 斥力势场模型: Urep = 0.5 * Krep * (1/rho - 1/rho0)^2  (当 rho < rho0)
% 对应的斥力大小: Frep = -gradient(Urep) = Krep * (1/rho - 1/rho0) * (1/rho^2)
%
% 输入:
%   currentPoint: 1x2 向量，表示当前点的坐标 [x, y]
%   obstaclePoint: N x 2 矩阵，表示 N 个障碍物的坐标 [x, y]
%   Krep: 标量，斥力增益系数 (控制斥力强度)
%   angle: 1 x (N+1) 向量，存储从当前点指向目标点和各障碍物的角度 (弧度)。
%          angle(i+1) 是指向第 i 个障碍物的角度。
%   obstacleNum: 标量，表示障碍物的数量 N
%   influenceDistance: 标量，障碍物的斥力影响距离 (阈值 rho0)
% 输出:
%   Frepx: 标量，总斥力在 x 轴上的分量
%   Frepy: 标量，总斥力在 y 轴上的分量

% 初始化存储每个障碍物产生的斥力分量的向量
Yrepx = zeros(1, obstacleNum);
Yrepy = zeros(1, obstacleNum);

Krep_original = Krep; % 保存原始 Krep 值

% 遍历所有障碍物
for i = 1:obstacleNum
    % 计算当前点到第 i 个障碍物的欧氏距离 currentObstacle (rho)
    currentObstacle = norm(currentPoint - obstaclePoint(i,:));
    
    % 判断当前点是否在第 i 个障碍物的影响距离内
    if currentObstacle > influenceDistance
        % 如果超出影响距离，该障碍物不产生斥力
        Yrepx(i) = 0;
        Yrepy(i) = 0;
    elseif currentObstacle >= 1.1 % 在影响范围内，但距离相对较远 (>= 1.1)
        % 计算斥力大小 Y1 (注意：公式中的负号已被包含，表示斥力方向)
        % Y1 = Krep * (1/rho - 1/rho0) * (1/rho^2)
        % 原代码中的 Y1 包含了负号，这里保持一致，但理论上斥力应为正值，方向由角度决定
        Y1 = -Krep_original * (1/currentObstacle - 1/influenceDistance) * (1 / (currentObstacle * currentObstacle));
        % 将斥力分解到 x 和 y 轴
        % 使用 angle(i+1) 即从当前点指向障碍物的角度
        Yrepx(i) = Y1 * cos(angle(i+1)); 
        Yrepy(i) = Y1 * sin(angle(i+1));
    else % 在影响范围内，且距离非常近 (< 1.1)
        % --- 警告：此处的 Krep 处理逻辑可能存在问题 --- 
        % 临时增大 Krep 以增强近距离斥力
        Krep_temp = 8; % 临时设置 Krep = 8
        Y1 = -Krep_temp * (1/currentObstacle - 1/influenceDistance) * (1 / (currentObstacle * currentObstacle));
        Yrepx(i) = Y1 * cos(angle(i+1));
        Yrepy(i) = Y1 * sin(angle(i+1));
        % Krep = 3; % 原代码在此处重置 Krep = 3，但这会影响下一次循环的 Krep 值，
                   % 且与函数输入的 Krep 值不一致。通常应使用输入的 Krep 或临时值。
                   % 已将 Krep_original 保存并在上面使用，此处不再重置。
        % --- 警告结束 --- 
    end
end

% 计算总斥力，即所有障碍物产生的斥力分量之和
Frepx = sum(Yrepx);
Frepy = sum(Yrepy);

end

% --- 以下是被注释掉的旧版本或替代版本的 compute_repulsion 函数 --- 
% 这个版本似乎引入了与目标点距离相关的斥力项 (Frep2x, Frep2y)，
% 可能是为了解决局部最小值问题而设计的改进斥力模型。
% function [Frep1x,Frep1y,Frep2x,Frep2y]=compute_repulsion(nowPoint,initPoint,Krep,angleGoal,angle,obstacleNum,influenceDistance,n)
% %Ϊǰ꣬XsumĿϰ泣,ϰĿ귽ĽǶ
% nowGoalSquare=(nowPoint(1)-initPoint(1,1))^2+(nowPoint(2)-initPoint(1,2))^2;%·Ŀľƽ
% nowGoal=sqrt(nowGoalSquare);%·Ŀľ
% for i=1:obstacleNum
%     nowObstacleSquare=(nowPoint(1)-initPoint(i+1,1))^2+(nowPoint(2)-initPoint(i+1,2))^2;%·ϰľƽ
%     nowObstacle=sqrt(nowObstacleSquare);%·ϰľ뱣rrei
%     if nowObstacle>influenceDistance%ÿϰ·ľϰӰ룬Ϊ0
%         Yrep1x(i)=0;
%         Yrep1y(i)=0;
%         Yrep2x(i)=0;
%         Yrep2y(i)=0;     
%     else
%         Y1=-Krep*(1/nowObstacle-1/influenceDistance)*(1/nowObstacleSquare)*(nowGoal^n);%ֽFre1
%         Y2=0.5*n*Krep*((1/nowObstacle-1/influenceDistance)^2)*(nowGoal^(n-1));%ֽFre2
%         Yrep1x(i)=Y1*cos(angle(i+1));%ϰĵӳʼеڶ
%         Yrep1y(i)=Y1*sin(angle(i+1));
%         Yrep2x(i)=Y2*cos(angleGoal);%ǰĿĽǶ
%         Yrep2y(i)=Y2*sin(angleGoal);
% %     else
% %         Y1=-Krep*(1/nowObstacle-1/influenceDistance)*1/nowObstacleSquare*nowGoalSquare;%ֽFre1
% %         Y2=0.5*n*Krep*((1/nowObstacle-1/influenceDistance)^2)*nowGoal;%ֽFre2
% %         Yrep1x(i)=Y1*cos(angle(i+1));
% %         Yrep1y(i)=Y1*sin(angle(i+1));
% %         Yrep2x(i)=Y2*cos(angleGoal);
% %         Yrep2y(i)=Y2*sin(angleGoal);
%     end%жϾǷϰӰ췶Χ
% end
%     Frep1x=sum(Yrep1x);%ӳķ
%     Frep1y=sum(Yrep1y);
%     Frep2x=sum(Yrep2x);
%     Frep2y=sum(Yrep2y);
% end
% --- 注释结束 ---