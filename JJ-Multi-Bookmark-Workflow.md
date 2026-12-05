# Jujutsu (JJ) 多 Bookmark 并行开发流程

> 在 Jujutsu 中，"bookmark" 相当于 Git 的分支。本文演示如何同时维护两个功能书签，分别在各自的书签后面提交，实现并行开发。

---

## 一、前提条件

- 已安装 Jujutsu（推荐 0.48.0+）
- 当前处于一个已初始化的 JJ 仓库中
- 存在基准书签（如 `main`）

## 二、完整操作流程

### 1. 查看当前状态

确认你在基准书签（如 `main`）之上，工作区干净：

```bash
jj status
jj bookmark list
jj log -n 5
```

预期输出示例：

```
Working copy has no changes.
Working copy (@) : kytsuzrs 31b6cfdf (empty)
Parent commit (@-): mnptssqz 9e68cd5c main main@origin | Feature demo (#10)

main: mnptssqz 9e68cd5c Feature demo (#10)
```

### 2. 创建第一个功能书签 `feature-a`

从 `main` 创建书签并切换过去：

```bash
jj bookmark create feature-a
jj edit feature-a
```

在 `feature-a` 上提交变更：

```bash
echo "# Feature A" > feature-a.md
echo "## 第一步：实现核心功能" >> feature-a.md
jj new -m "feature-a: 实现核心功能"
jj bookmark move feature-a
```

此时 `feature-a` 已指向最新提交。

### 3. 创建第二个功能书签 `feature-b`

回到 `main`，从 `main` 创建第二个书签（注意：不要直接在 `feature-a` 上分叉，否则两个功能会耦合）：

```bash
jj new -r main -m "sync to main"
jj bookmark create feature-b -r main
jj edit feature-b
```

在 `feature-b` 上提交变更：

```bash
echo "# Feature B" > feature-b.md
echo "## 第一步：实现另一组功能" >> feature-b.md
jj new -m "feature-b: 实现另一组功能"
jj bookmark move feature-b
```

### 4. 在两个书签之间切换并各自继续提交

切回 `feature-a`，继续追加功能：

```bash
jj edit feature-a
echo "## 第二步：添加辅助功能" >> feature-a.md
jj describe -m "feature-a: 实现核心功能并添加辅助功能"
jj bookmark move feature-a
```

切回 `feature-b`，继续提交：

```bash
jj edit feature-b
echo "## 第二步：优化接口设计" >> feature-b.md
jj new -m "feature-b: 优化接口设计"
jj bookmark move feature-b
```

JJ 会自动处理后代提交的 rebase，你不需要手动处理冲突（除非两个书签修改了同一文件的同一行）。

### 5. 查看两个书签的完整状态

```bash
jj log -n 10
jj bookmark list
jj status
```

预期输出结构：

```
@  nvkxmvxx feature-a | feature-a: 实现核心功能并添加辅助功能
○  klzutsmv feature-b | feature-b: 优化接口设计
○  mnptssqz main main@origin | Feature demo (#10)
```

两个书签分别指向各自的最新提交，父提交都是 `main`，互不干扰。

### 6. 推送到远程（如需）

```bash
jj git push --bookmark feature-a
jj git push --bookmark feature-b
```

> 注意：如果远程分支受保护，推送可能被拒绝。此时需要在 GitHub 网页的 Settings > Branches 中调整保护规则，或使用 `--force-with-lease`（AGENTS.md 禁止 `push --force`，仅允许 `--force-with-lease`）。

### 7. 合并并清理

当其中一个功能完成并通过代码审查后，合并到 `main`，然后删除书签：

```bash
jj bookmark delete feature-a
jj git push --deleted
```

另一个书签可继续维护，待完成后同样合并并清理。

---

## 三、关键命令速查

| 命令 | 说明 |
|------|------|
| `jj bookmark create <name>` | 创建新书签（分支） |
| `jj bookmark create <name> -r <rev>` | 基于指定修订创建书签 |
| `jj bookmark move <name>` | 将书签移到当前工作副本 |
| `jj bookmark delete <name>` | 删除书签 |
| `jj bookmark list` | 列出所有书签 |
| `jj edit <name>` | 切换工作副本到指定书签 |
| `jj new -m "msg"` | 基于当前提交创建新变更 |
| `jj describe -m "msg"` | 修改当前变更的说明 |
| `jj abandon` | 放弃当前变更（保留工作区修改） |
| `jj log -n N` | 查看最近 N 个提交 |
| `jj status` | 查看工作副本状态 |

---

## 四、注意事项

1. **不要在功能书签上直接 `jj edit main`**：某些不可变提交会报错，应使用 `jj new -r main` 基于 `main` 新建。
2. **两个书签若修改同一文件同一行**：合并时会出现冲突，需手动解决后 `jj resolve`。
3. **工作区无暂存区概念**：`jj new` 即提交，无需 `git add`；工作区修改自动属于当前 `@`。
4. **`jj abandon` 不删除文件**：它只放弃当前 change，工作区修改保留在新的空 change 中。

---

> 本文档基于 Jujutsu 0.48.0 在 `C:\Users\MAC\Desktop\learn-git` 仓库中的实际操作编写。