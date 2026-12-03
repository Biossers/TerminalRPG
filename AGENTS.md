# Agent 协作约定

- 开始前阅读 docs/RPG项目开发参照.md、design.md、interfaces.md、progress.md 和 decisions.md。
- 使用 C++17；四空格缩进；类名 PascalCase，函数和变量 camelCase。
- 头文件使用 #pragma once，不写 using namespace std。
- 代码保持学生可理解的复杂度；中文注释解释规则与原因。
- Character 维护角色状态；Skill 执行效果；Battle 控制回合和扣除技能费用；ConsoleUI 仅负责输入输出。
- 开始前登记任务范围，不覆盖他人的未提交修改。
- 修改公共接口前协调相关任务，完成后同步文档。
- 每个 Agent 维护 docs/tasks 下自己的任务文件，由集成负责人更新总进度。
- 完成任务后记录修改文件、验证结果和剩余问题；未经验证不能标记为完成。
- 当前代码文件为空，按阶段逐步实现，不将规划视为已完成内容。
