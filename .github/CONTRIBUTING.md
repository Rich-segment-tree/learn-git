# 贡献指南

感谢你考虑为本项目做贡献！🎉

## 目录

- [行为准则](#行为准则)
- [如何贡献](#如何贡献)
- [开发环境搭建](#开发环境搭建)
- [代码规范](#代码规范)
- [提交规范](#提交规范)
- [Pull Request 流程](#pull-request-流程)
- [测试指南](#测试指南)
- [文档贡献](#文档贡献)
- [社区沟通](#社区沟通)

---

## 行为准则

本项目遵守 [贡献者公约行为准则](CODE_OF_CONDUCT.md)。参与即表示同意遵守其条款。请举报不可接受的行为至 conduct@example.com。

---

## 如何贡献

### 报告 Bug

1. 先搜索 [现有 Issues](../../issues) 确认未被报告
2. 使用 [Bug Report 模板](../../issues/new?template=bug_report.yml) 创建新 Issue
3. 提供最小复现步骤、环境信息、预期/实际行为

### 提出新功能

1. 搜索现有 Issues 和 Discussions 确认无重复
2. 使用 [Feature Request 模板](../../issues/new?template=feature_request.yml)
3. 说明解决的痛点、期望方案、替代方案对比

### 提交代码

1. **Fork** 本仓库到你的账号
2. 克隆你的 Fork：`git clone https://github.com/YOUR_USERNAME/learn-git.git`
3. 创建功能分支：`git checkout -b feat/amazing-feature`
4. 提交变更（遵循[提交规范](#提交规范)）
5. 推送分支：`git push origin feat/amazing-feature`
6. 创建 **Pull Request** 到 `main` 分支

---

## 开发环境搭建

### 前置要求

- Node.js >= 20 (推荐使用 [fnm](https://github.com/Schniz/fnm) 或 [nvm](https://github.com/nvm-sh/nvm) 管理版本)
- pnpm >= 9 (核心包管理器) — `npm i -g pnpm` 或 `corepack enable pnpm`
- Git >= 2.40

### 安装步骤

```bash
# 1. 克隆仓库
git clone https://github.com/ORG/learn-git.git
cd learn-git

# 2. 安装依赖
pnpm install

# 3. 复制环境变量模板
cp .env.example .env.local

# 4. 启动开发服务器
pnpm dev
```

### 常用命令

| 命令 | 说明 |
|------|------|
| `pnpm dev` | 启动开发服务器 (热重载) |
| `pnpm build` | 生产构建 |
| `pnpm lint` | 代码风格检查 (ESLint) |
| `pnpm format` | 代码格式化 (Prettier) |
| `pnpm typecheck` | TypeScript 类型检查 |
| `pnpm test` | 运行单元测试 |
| `pnpm test:coverage` | 测试覆盖率报告 |
| `pnpm test:e2e` | 端到端测试 |
| `pnpm changeset` | 生成版本变更记录 |

---

## 代码规范

### 通用原则

- **单一职责**：函数/组件做一件事并做好
- **显式优于隐式**：避免魔法数字、隐式类型转换
- **早返回**：减少嵌套，守卫条件前置
- **命名清晰**：变量名表达意图，避免缩写（除非领域通用）

### TypeScript

- 严格模式：`strict: true`，禁止 `any`（必要时用 `unknown` + 类型收窄）
- 优先 `interface` 定义对象形状，`type` 用于联合/交叉/工具类型
- 导出类型用 `export type`，避免运行时捆绑
- 利用类型推断，减少冗余注解

### React / Vue (按项目技术栈)

- 组件名 PascalCase，文件名同组件名
- Props 定义接口：`interface ComponentNameProps { ... }`
- 事件处理器命名：`handle<Event>` (如 `handleClick`)
- 避免在渲染中定义函数/对象，用 `useCallback`/`useMemo` 优化

### 样式

- CSS Modules / Tailwind CSS / Styled Components (按项目配置)
- 避免全局污染，使用作用域样式
- 设计系统变量 (colors, spacing, breakpoints) 集中管理

---

## 提交规范

遵循 [Conventional Commits 1.0](https://www.conventionalcommits.org/zh-hans/v1.0.0/)：

```
<type>(<scope>): <subject>

<body>

<footer>
```

### Type 类型

| 类型 | 说明 | 示例 |
|------|------|------|
| `feat` | 新功能 | `feat(auth): add OAuth2 login` |
| `fix` | Bug 修复 | `fix(api): handle 401 refresh token` |
| `refactor` | 重构 (无功能变更) | `refactor(utils): extract date helpers` |
| `perf` | 性能优化 | `perf(list): virtualize long list` |
| `docs` | 文档更新 | `docs(readme): add quick start guide` |
| `style` | 代码格式 (不影响逻辑) | `style: format with prettier` |
| `test` | 测试相关 | `test(auth): add login flow tests` |
| `chore` | 构建/工具/依赖维护 | `chore(deps): upgrade typescript@5.4` |
| `ci` | CI/CD 配置 | `ci: add docker build workflow` |
| `revert` | 回滚提交 | `revert: feat(auth): add OAuth2 login` |

### Scope 范围

模块/功能名，小写连字符：`auth`、`api`、`ui`、`core`、`docs`、`deps` 等

### Subject 主题

- 祈使句、首字母小写、不加句号、≤ 50 字符
- 描述**做了什么**，而非“怎么做”

### Body 正文 (可选)

- 说明**动机**和**对比旧行为**
- 换行 ≤ 72 字符

### Footer 页脚 (可选)

- 破坏性变更：`BREAKING CHANGE: <description>`
- 关联 Issue：`Closes #123` / `Refs #456`

### 示例

```bash
# 好的提交
feat(auth): add Google OAuth2 login

Implement OAuth2 flow with PKCE for SPA security.
Users can now sign in with Google account.

Closes #42

# 破坏性变更
refactor(api): migrate to REST v2

BREAKING CHANGE: /api/v1 endpoints removed.
Migration guide: docs/migration-v2.md

Refs #100
```

### 工具辅助

- 使用 `pnpm commit` (基于 commitizen) 交互式生成规范提交
- Husky + lint-staged 自动在提交前运行 lint/format/typecheck

---

## Pull Request 流程

### PR 创建前检查

- [ ] 基于最新 `main` 分支 (`git pull upstream main --rebase`)
- [ ] 通过所有本地检查 (`pnpm lint && pnpm typecheck && pnpm test`)
- [ ] 提交信息符合规范
- [ ] 无敏感信息 (Secrets、私钥、个人数据)
- [ ] 更新相关文档

### PR 描述要求

使用 [PR 模板](../.github/PULL_REQUEST_TEMPLATE/pull_request_template.md)，包含：

1. **变更描述** - 做了什么、为什么做
2. **关联 Issue** - `Closes #xxx` 自动关联
3. **测试情况** - 单测/集成测试/手动测试步骤
4. **截图/录屏** - UI 变更必附
5. **检查清单** - 全项勾选

### Review 流程

1. **自动检查** - CI 必须全部通过 (绿钩 ✅)
2. **代码审查** - 至少 1 位 CODEOWNERS 批准
3. **解决冲突** - 如有冲突，rebase 而非 merge
4. **合并** - Squash and merge (保持历史整洁)

### PR 标签

| 标签 | 含义 |
|------|------|
| `ready-for-review` | 可供审查 |
| `wip` | 进行中，暂不审查 |
| `needs-changes` | 需要修改 |
| `blocked` | 被阻塞 (依赖其他 PR/外部) |
| `breaking-change` | 包含破坏性变更 |
| `docs-only` | 仅文档变更 |

---

## 测试指南

### 测试金字塔

```
        E2E 测试 (少、慢、高信心)
       /                        \
  集成测试 (中、中、中信心)
 /                                \
单元测试 (多、快、低信心)
```

### 单元测试

- 覆盖核心业务逻辑、工具函数、状态管理
- 目标：行覆盖率 ≥ 80%，分支覆盖率 ≥ 70%
- 文件命名：`*.test.ts` / `*.spec.ts`，与源文件同目录或 `__tests__/`
- 使用 Vitest / Jest，遵循 AAA 模式 (Arrange-Act-Assert)

```typescript
// 示例
import { describe, it, expect } from 'vitest'
import { formatCurrency } from './currency'

describe('formatCurrency', () => {
  it('formats positive numbers with currency symbol', () => {
    expect(formatCurrency(1234.56, 'CNY')).toBe('¥1,234.56')
  })

  it('handles zero', () => {
    expect(formatCurrency(0, 'USD')).toBe('$0.00')
  })
})
```

### 集成测试

- 测试模块间交互：API 路由、数据库操作、外部服务调用
- 使用测试数据库 (Testcontainers / 内存 SQLite)
- Mock 外部依赖 (MSW、Nock)

### E2E 测试

- 关键用户流程：登录、支付、核心业务闭环
- Playwright / Cypress，真实浏览器环境
- CI 中并行执行，失败重试 2 次

---

## 文档贡献

### 文档类型

| 文件 | 说明 | 更新时机 |
|------|------|----------|
| `README.md` | 项目简介、快速开始 | 功能发布、配置变更 |
| `CHANGELOG.md` | 版本变更记录 | 每次发布 (自动生成) |
| `/docs/` | 详细文档 (架构、API、指南) | 新功能、重大变更 |
| 代码注释 | JSDoc / TSDoc | 导出的公共 API 必须有 |

### 写作规范

- 中文文档：简体中文，术语保留英文 (如 TypeScript、React)
- 标题层级：`#` 仅用于文档标题，正文从 `##` 开始
- 代码块标注语言：```typescript、```bash、```json
- 相对链接：`[文本](./relative-path.md)`
- 图片放入 `/docs/assets/`，引用相对路径

---

## 社区沟通

| 渠道 | 用途 |
|------|------|
| [GitHub Issues](../../issues) | Bug 报告、功能请求、技术问题 |
| [GitHub Discussions](../../discussions) | 设计讨论、问答、经验分享 |
| [Discord/Slack](https://discord.gg/example) | 实时交流、语音会议 |
| 邮件列表 | 重大公告、安全通告 |

### 提问建议

- 先搜索 Issues/Discussions/文档
- 提供最小复现代码 (CodeSandbox、StackBlitz、Repo 链接)
- 说明环境、版本、已尝试的方案
- 礼貌、耐心、感谢志愿者时间

---

## 许可证

贡献即表示同意你的贡献在 [MIT 许可证](../LICENSE) 下授权。

---

**再次感谢你的贡献！** ❤️ 有任何疑问，随时在 Discussions 或 Issues 中提问。