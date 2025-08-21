class ListNode:
    def __init__(self, val):
        self.val = val
        self.next = None

    def __repr__(self):
        return f"ListNode({self.val})"

def build_list(values, intersect_node=None, skip=0):
    """从列表构建链表，并可选地连接到相交节点"""
    if not values:
        return None
    head = ListNode(values[0])
    current = head
    # 存储节点以便于连接交点
    nodes = {0: head}
    for i in range(1, len(values)):
        current.next = ListNode(values[i])
        current = current.next
        nodes[i] = current
    
    # 如果指定了交点并且skip有效，则在skip位置连接到intersect_node
    # 注意：此处的skip逻辑与LeetCode题目中的skipA/skipB不同，
    # 这里简单地表示从头开始数第skip个节点 *之后* 连接到intersect_node
    # 或者说，如果intersect_node不为None，则values[skip]是最后一个独立节点，其next是intersect_node
    if intersect_node and skip < len(values) and skip >= 0:
        # 找到第skip个节点 (0-indexed)
        node_to_connect_from = head
        for _ in range(skip):
            if node_to_connect_from.next: # 确保不会超出独立部分的末尾
                node_to_connect_from = node_to_connect_from.next
            else:
                break # 如果skip过大，就在独立部分的末尾连接
        node_to_connect_from.next = intersect_node
        
    return head

def print_list(head, prefix=""):
    """打印链表"""
    current = head
    parts = []
    count = 0
    max_nodes_to_print = 15 # 防止无限循环打印过长链表
    while current and count < max_nodes_to_print:
        parts.append(str(current.val))
        current = current.next
        count += 1
    if current: # 如果链表过长未完全打印
        parts.append("...")
    print(f"{prefix}{' -> '.join(parts) if parts else 'None'}")

def get_intersection_node_visualized(headA, headB, node_ids_A_original, node_ids_B_original):
    print("--- 算法开始 ---")
    if not headA or not headB:
        print("至少一个链表为空，无交点。")
        return None

    pA = headA
    pB = headB
    iteration = 0

    print(f"初始状态:")
    print(f"  pA 指向: {pA.val if pA else 'None'} (来自 List A)")
    print(f"  pB 指向: {pB.val if pB else 'None'} (来自 List B)")
    print_list(headA, "List A: ")
    print_list(headB, "List B: ")
    print("---------------------")

    # 为了防止无限循环（理论上不会，但作为安全措施），增加最大迭代次数
    max_iterations = (len_list(headA) + len_list(headB)) * 2 # 넉넉하게 설정
    if max_iterations == 0: max_iterations = 10 # 빈 리스트의 경우

    while pA != pB and iteration < max_iterations:
        iteration += 1
        print(f"\n第 {iteration} 次迭代:")
        
        prev_pA_val = pA.val if pA else 'None'
        switched_A = False
        if pA is None:
            pA = headB
            switched_A = True
            print(f"  pA 到达末尾，切换到 List B 的头部。")
        else:
            pA = pA.next
            print(f"  pA 从 {prev_pA_val} 移动到 {pA.val if pA else 'None'}")

        prev_pB_val = pB.val if pB else 'None'
        switched_B = False
        if pB is None:
            pB = headA # 修正：pB 到达末尾时应切换到 headA
            switched_B = True
            print(f"  pB 到达末尾，切换到 List A 的头部。")
        else:
            pB = pB.next
            print(f"  pB 从 {prev_pB_val} 移动到 {pB.val if pB else 'None'}")
        
        # 使用传入的参数 node_ids_A_original 和 node_ids_B_original
        current_pA_source = "List B" if switched_A or (pA and id(pA) in node_ids_B_original) else "List A"
        current_pB_source = "List A" if switched_B or (pB and id(pB) in node_ids_A_original) else "List B"
        
        # 为了更准确地追踪pA和pB当前在哪条原始链表上（或其切换后的路径上）
        # 我们需要知道节点最初属于哪个链表，或者它是否是公共节点
        # 这是一个简化版本，主要关注切换状态
        pA_location_info = " (刚切换到B的路径)" if switched_A else ""
        if not switched_A and pA:
            if id(pA) in node_ids_A_original and id(pA) not in (node_ids_B_original - node_ids_A_original): # 明确在A的非公共部分
                pA_location_info = " (在List A上)"
            elif id(pA) in node_ids_B_original and id(pA) not in (node_ids_A_original - node_ids_B_original): # 明确在B的非公共部分 (pA切换后)
                pA_location_info = " (在List B上)"
            elif id(pA) in (node_ids_A_original & node_ids_B_original): # 在公共部分
                 pA_location_info = " (在公共部分)"
            # else: pA可能在切换后的路径上，但不是原始B的节点，例如A较短，pA先切换到B

        pB_location_info = " (刚切换到A的路径)" if switched_B else ""
        if not switched_B and pB:
            if id(pB) in node_ids_B_original and id(pB) not in (node_ids_A_original - node_ids_B_original): # 明确在B的非公共部分
                pB_location_info = " (在List B上)"
            elif id(pB) in node_ids_A_original and id(pB) not in (node_ids_B_original - node_ids_A_original): # 明确在A的非公共部分 (pB切换后)
                pB_location_info = " (在List A上)"
            elif id(pB) in (node_ids_A_original & node_ids_B_original): # 在公共部分
                 pB_location_info = " (在公共部分)"

        print(f"  当前 pA: {pA.val if pA else 'None'}{pA_location_info}")
        print(f"  当前 pB: {pB.val if pB else 'None'}{pB_location_info}")

        if pA == pB:
            if pA is not None:
                print(f"\n指针 pA 和 pB 相遇于节点 {pA.val}！")
            else:
                print(f"\n指针 pA 和 pB 同时到达末尾 (都为 None)，链表不相交。")
            break
        print("---------------------")
        if iteration >= max_iterations:
            print("达到最大迭代次数，可能存在问题或链表过长未相交。")
            return None
            
    print("--- 算法结束 ---")
    if pA:
        print(f"找到交点: {pA.val}")
    else:
        print("未找到交点。")
    return pA

def len_list(head):
    """计算链表长度"""
    count = 0
    curr = head
    while curr:
        count += 1
        curr = curr.next
    return count

# --- 主程序 --- 
if __name__ == "__main__":
    # 示例 1: 相交链表
    print("\n=== 示例 1: 相交链表 ===")
    # 公共部分: 8 -> 4 -> 5
    common_node1 = ListNode(8)
    common_node2 = ListNode(4)
    common_node3 = ListNode(5)
    common_node1.next = common_node2
    common_node2.next = common_node3

    # 链表 A: 4 -> 1 -> (公共部分)
    headA1 = ListNode(4)
    nodeA2 = ListNode(1)
    headA1.next = nodeA2
    nodeA2.next = common_node1 

    # 链表 B: 5 -> 6 -> 1 -> (公共部分)
    headB1 = ListNode(5)
    nodeB2 = ListNode(6)
    nodeB3 = ListNode(1)
    headB1.next = nodeB2
    nodeB2.next = nodeB3
    nodeB3.next = common_node1
    
    # 为了在可视化中追踪节点来源，我们需要节点ID集合 (简化版)
    # 实际中，如果节点是动态创建的，其id()是唯一的
    # global node_ids_A_original, node_ids_B_original # 不再需要全局变量，通过参数传递
    node_ids_A_original = set()
    curr = headA1
    while curr:
        node_ids_A_original.add(id(curr))
        if curr == common_node1: # 公共部分也属于A的路径
            temp_common = common_node1
            while temp_common:
                node_ids_A_original.add(id(temp_common))
                temp_common = temp_common.next
            break
        curr = curr.next
        
    node_ids_B_original = set()
    curr = headB1
    while curr:
        node_ids_B_original.add(id(curr))
        if curr == common_node1: # 公共部分也属于B的路径
            temp_common = common_node1
            while temp_common:
                node_ids_B_original.add(id(temp_common))
                temp_common = temp_common.next
            break
        curr = curr.next

    get_intersection_node_visualized(headA1, headB1, node_ids_A_original, node_ids_B_original)

    # 示例 2: 不相交链表
    print("\n\n=== 示例 2: 不相交链表 ===")
    headA2 = build_list([1, 2, 3])
    headB2 = build_list([4, 5])
    
    node_ids_A_original = set()
    curr = headA2
    while curr: node_ids_A_original.add(id(curr)); curr = curr.next
    node_ids_B_original = set()
    curr = headB2
    while curr: node_ids_B_original.add(id(curr)); curr = curr.next
    
    get_intersection_node_visualized(headA2, headB2, node_ids_A_original, node_ids_B_original)

    # 示例 3: 一个链表为空
    print("\n\n=== 示例 3: 一个链表为空 ===")
    headA3 = build_list([10, 20])
    headB3 = None
    
    node_ids_A_original = set()
    curr = headA3
    while curr: node_ids_A_original.add(id(curr)); curr = curr.next
    node_ids_B_original = set() # B为空

    get_intersection_node_visualized(headA3, headB3, node_ids_A_original, node_ids_B_original)
    
    # 示例 4: 两个链表都为空
    print("\n\n=== 示例 4: 两个链表都为空 ===")
    # 对于空链表，node_ids 集合应为空
    node_ids_A_original = set()
    node_ids_B_original = set()
    get_intersection_node_visualized(None, None, node_ids_A_original, node_ids_B_original)
    
    # 示例 5: 两个链表在第一个节点就相交
    print("\n\n=== 示例 5: 两个链表在第一个节点就相交 ===")
    common_head = ListNode(100)
    common_head.next = ListNode(200)
    headA5 = common_head
    headB5 = common_head
    
    node_ids_A_original = set()
    curr = headA5
    while curr: node_ids_A_original.add(id(curr)); curr = curr.next
    node_ids_B_original = set()
    curr = headB5 # B的节点也是A的节点
    while curr: node_ids_B_original.add(id(curr)); curr = curr.next
    
    get_intersection_node_visualized(headA5, headB5, node_ids_A_original, node_ids_B_original)

    # 示例 6: B是A的子链表 (B从A的中间开始)
    print("\n\n=== 示例 6: B是A的子链表 (B从A的中间开始) ===")
    # A: 1 -> 2 -> 3 -> 4 -> 5
    # B:         3 -> 4 -> 5
    nodeA1_6 = ListNode(1)
    nodeA2_6 = ListNode(2)
    nodeA3_6 = ListNode(3) # 交点
    nodeA4_6 = ListNode(4)
    nodeA5_6 = ListNode(5)
    nodeA1_6.next = nodeA2_6
    nodeA2_6.next = nodeA3_6
    nodeA3_6.next = nodeA4_6
    nodeA4_6.next = nodeA5_6
    headA6 = nodeA1_6
    headB6 = nodeA3_6 # B的头就是A的中间节点

    node_ids_A_original = set()
    curr = headA6
    while curr: node_ids_A_original.add(id(curr)); curr = curr.next
    node_ids_B_original = set()
    curr = headB6 # B的节点也是A的节点
    while curr: node_ids_B_original.add(id(curr)); curr = curr.next

    get_intersection_node_visualized(headA6, headB6, node_ids_A_original, node_ids_B_original)

    print("\n可视化脚本执行完毕。请查看上面的输出以理解算法步骤。")