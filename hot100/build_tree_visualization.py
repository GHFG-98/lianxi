# -*- coding: utf-8 -*-
# 需要先安装 graphviz Python 库: pip install graphviz
# 并且需要安装 Graphviz 软件本身: https://graphviz.org/download/
# (请确保将 Graphviz 的 bin 目录添加到系统 PATH 环境变量中)

import graphviz
import copy
import os
import webbrowser

# 定义二叉树节点类
class TreeNode:
    def __init__(self, val=0, left=None, right=None):
        self.val = val
        self.left = left
        self.right = right
        self._id = id(self) # 为每个节点分配唯一ID，用于graphviz

# 用于存储可视化步骤的列表 (包含文本描述和图片文件名)
visualization_steps = []
output_dir = "build_tree_viz_output"

# --- Graphviz 绘图函数 ---
def add_nodes_edges(dot, node):
    """递归地向 Graphviz 对象添加节点和边"""
    if node is None:
        # 可以选择添加一个表示 None 的不可见节点，以保持布局
        # null_id = f"null_{id(node)}" # 需要唯一ID
        # dot.node(null_id, '', shape='point', width='0.1', height='0.1')
        # return null_id
        return None

    # 添加当前节点
    dot.node(str(node._id), str(node.val))

    # 递归添加左子节点和边
    left_child_id = add_nodes_edges(dot, node.left)
    if left_child_id:
        dot.edge(str(node._id), left_child_id)
    # else:
        # 如果需要明确显示 None 子节点，可以从这里连接到 None 节点
        # null_left_id = f"null_left_{node._id}"
        # dot.node(null_left_id, 'None', shape='plaintext')
        # dot.edge(str(node._id), null_left_id, style='dashed')

    # 递归添加右子节点和边
    right_child_id = add_nodes_edges(dot, node.right)
    if right_child_id:
        dot.edge(str(node._id), right_child_id)
    # else:
        # null_right_id = f"null_right_{node._id}"
        # dot.node(null_right_id, 'None', shape='plaintext')
        # dot.edge(str(node._id), null_right_id, style='dashed')

    return str(node._id)

def draw_tree(root, filename):
    """使用 Graphviz 绘制树并保存为 SVG 文件"""
    dot = graphviz.Digraph(comment='Binary Tree')
    dot.attr(rankdir='TB') # TB = Top to Bottom
    dot.attr('node', shape='circle')

    if root:
        add_nodes_edges(dot, root)
    else:
        dot.node('empty', '(Tree is empty)')

    try:
        # 指定输出格式为 svg
        dot.render(filename, format='svg', cleanup=True, view=False)
        return f"{filename}.gv.svg" # render 会添加 .gv 后缀
    except graphviz.backend.execute.ExecutableNotFound:
        print("\nError: Graphviz executable not found.")
        print("Please ensure Graphviz is installed and its 'bin' directory is in your system's PATH.")
        print("Download from: https://graphviz.org/download/")
        return None
    except Exception as e:
        print(f"\nError rendering graph: {e}")
        return None

# --- 修改后的递归辅助函数 --- 
def buildTreeHelper(preorder, inorder, preStart, preEnd, inStart, inEnd, depth, current_tree_root):
    """递归构建二叉树，并记录每一步的可视化信息和树图"""
    step_description = {
        "action": f"[{depth}] Enter buildTreeHelper",
        "preorder_range": f"{preStart}..{preEnd}",
        "inorder_range": f"{inStart}..{inEnd}",
        "preorder_slice": preorder[preStart:preEnd+1],
        "inorder_slice": inorder[inStart:inEnd+1],
        "depth": depth
    }
    # 记录进入时的状态 (树图在操作后记录)
    visualization_steps.append({"desc": step_description, "tree_root": copy.deepcopy(current_tree_root)})

    if preStart > preEnd or inStart > inEnd:
        step_description = {
            "action": f"[{depth}] Base Case: Invalid range, returning None",
            "depth": depth
        }
        visualization_steps.append({"desc": step_description, "tree_root": copy.deepcopy(current_tree_root)})
        return None

    rootVal = preorder[preStart]
    root = TreeNode(rootVal) # 创建新节点

    step_description = {
        "action": f"[{depth}] Root Found & Node Created: {rootVal} (from preorder[{preStart}])",
        "root_val": rootVal,
        "depth": depth
    }
    # 节点刚创建，尚未连接，记录当前状态
    visualization_steps.append({"desc": step_description, "tree_root": copy.deepcopy(current_tree_root)}) 

    rootIndexInInorder = -1
    for i in range(inStart, inEnd + 1):
        if inorder[i] == rootVal:
            rootIndexInInorder = i
            break

    step_description = {
        "action": f"[{depth}] Find Root in Inorder: Found {rootVal} at index {rootIndexInInorder}",
        "root_index_inorder": rootIndexInInorder,
        "depth": depth
    }
    visualization_steps.append({"desc": step_description, "tree_root": copy.deepcopy(current_tree_root)})

    leftSubtreeSize = rootIndexInInorder - inStart

    step_description = {
        "action": f"[{depth}] Calculate Left Subtree Size: {leftSubtreeSize}",
        "left_subtree_size": leftSubtreeSize,
        "depth": depth
    }
    visualization_steps.append({"desc": step_description, "tree_root": copy.deepcopy(current_tree_root)})

    # --- 递归构建左子树 ---
    step_description = {
        "action": f"[{depth}] Recursive Call for Left Subtree",
        "preorder_range_next": f"{preStart + 1}..{preStart + leftSubtreeSize}",
        "inorder_range_next": f"{inStart}..{rootIndexInInorder - 1}",
        "depth": depth
    }
    visualization_steps.append({"desc": step_description, "tree_root": copy.deepcopy(current_tree_root)})

    # 传递当前的根节点（或上一层的节点），让子调用能连接回来
    # 注意：这里current_tree_root的更新逻辑需要小心处理，确保可视化反映正确的连接过程
    # 为了简化，我们在返回后记录状态
    root.left = buildTreeHelper(preorder, inorder,
                                preStart + 1, preStart + leftSubtreeSize,
                                inStart, rootIndexInInorder - 1,
                                depth + 1, root) # 传递新创建的节点作为子调用的根

    # 左子树构建完成并连接，记录状态
    step_description = {
        "action": f"[{depth}] Returned from Left Subtree call. Left child of {rootVal} is {'set' if root.left else 'None'}.",
        "depth": depth
    }
    # 如果是顶层调用，current_tree_root 应该是 root
    current_root_for_viz = root if depth == 0 else current_tree_root
    visualization_steps.append({"desc": step_description, "tree_root": copy.deepcopy(current_root_for_viz)})

    # --- 递归构建右子树 ---
    step_description = {
        "action": f"[{depth}] Recursive Call for Right Subtree",
        "preorder_range_next": f"{preStart + leftSubtreeSize + 1}..{preEnd}",
        "inorder_range_next": f"{rootIndexInInorder + 1}..{inEnd}",
        "depth": depth
    }
    visualization_steps.append({"desc": step_description, "tree_root": copy.deepcopy(current_root_for_viz)})

    root.right = buildTreeHelper(preorder, inorder,
                                 preStart + leftSubtreeSize + 1, preEnd,
                                 rootIndexInInorder + 1, inEnd,
                                 depth + 1, root) # 传递新创建的节点作为子调用的根

    # 右子树构建完成并连接，记录状态
    step_description = {
        "action": f"[{depth}] Returned from Right Subtree call. Right child of {rootVal} is {'set' if root.right else 'None'}.",
        "depth": depth
    }
    visualization_steps.append({"desc": step_description, "tree_root": copy.deepcopy(current_root_for_viz)})

    step_description = {
        "action": f"[{depth}] Exit buildTreeHelper (Returning node {rootVal})",
        "depth": depth
    }
    visualization_steps.append({"desc": step_description, "tree_root": copy.deepcopy(current_root_for_viz)})

    return root

# 主构建函数
def buildTree(preorder, inorder):
    global visualization_steps
    visualization_steps = [] # 清空之前的步骤
    if not preorder or not inorder or len(preorder) != len(inorder):
        return None
    
    # 创建输出目录
    if not os.path.exists(output_dir):
        os.makedirs(output_dir)
    else:
        # 清理旧的输出文件
        for filename in os.listdir(output_dir):
            if filename.endswith(".svg") or filename.endswith(".gv"):
                try:
                    os.remove(os.path.join(output_dir, filename))
                except OSError as e:
                    print(f"Error removing old file {filename}: {e}")

    root = buildTreeHelper(preorder, inorder, 0, len(preorder) - 1, 0, len(inorder) - 1, 0, None)
    # 添加最终构建完成的树状态
    visualization_steps.append({"desc": {"action": "Final Tree Built"}, "tree_root": root})
    return root

# 可视化播放器
def play_visualization(steps):
    print("--- Starting Visualization ---")
    print("NOTE: Requires 'graphviz' library (pip install graphviz) and Graphviz software.")
    print(f"Output images will be saved in '{output_dir}' directory.")
    
    last_svg_path = None
    for i, step_data in enumerate(steps):
        print(f"\n--- Step {i+1} ---")
        # 打印描述信息
        print("Action Description:")
        for key, value in step_data["desc"].items():
             print(f"  {key.replace('_', ' ').title()}: {value}")

        # 生成并保存树的图像
        step_filename_base = os.path.join(output_dir, f"step_{i+1:03d}")
        svg_path = draw_tree(step_data["tree_root"], step_filename_base)

        if svg_path:
            print(f"  Tree image saved to: {svg_path}")
            last_svg_path = svg_path
            # 尝试在浏览器中打开图片 (可能需要配置或权限)
            try:
                webbrowser.open(f'file://{os.path.abspath(svg_path)}')
            except Exception as e:
                print(f"  Could not automatically open image: {e}")
        else:
             print("  Failed to generate tree image for this step.")

        input("Press Enter to continue to the next step...")
        
    if last_svg_path:
        print(f"\nFinal tree image is: {last_svg_path}")
    print("\n--- Visualization Finished ---")

# --- 主程序 ---
if __name__ == "__main__":
    # 示例输入
    preorder_input = [3, 9, 20, 15, 7]
    inorder_input = [9, 3, 15, 20, 7]

    print(f"Preorder: {preorder_input}")
    print(f"Inorder:  {inorder_input}")

    # 构建树并获取步骤
    root_node = buildTree(preorder_input, inorder_input)

    # 播放可视化过程
    if root_node is not None or visualization_steps: # 即使构建失败也可能需要看步骤
        play_visualization(visualization_steps)
    else:
        print("\nTree building failed or no steps recorded.")