# 设计说明 · 操作系统课程设计汇报

## 一、全局视觉约定

### 画布与安全区
- 画布 1280×720（16:9）；常规内容页 padding：左右 60、上 56、下 56；内容区 1160×608。
- 页眉 y 56–104（顶部色带 + 主标题），正文 y 112–648，页脚 y 660–690。
- 封面 / 扉页 / 结束页全出血，可越过安全区。

### 配色（全篇锁定一套，藏青 + 科技蓝）
| 角色 | 色值 | 用途 |
| :-- | :-- | :-- |
| 藏青 deep | #0A2447 | 封面/扉页/结束页深底、深色卡 |
| 深蓝 primary | #14447E | 页眉色带、主标题、编号 |
| 科技蓝 accent | #2E7CE6 | 强调、图表主系列、连接线 |
| 中蓝 mid | #5B9BE8 | 图表第二系列 |
| 浅色 light | #E8F0FA | 卡片底、表头浅底 |
| 白色 white | #FFFFFF | 主背景、深底上的字 |
| 文本 text | #1A2230 | 标题正文 |
| 辅助 muted | #5B6B80 | 注释、页脚 |
| 警示 warn | #D9534F | 死锁/异常提示，单页≤3% |

### 字体系统
- 中文：Microsoft YaHei（微软雅黑，无衬线，中文显示正常）；西文：Arial。
- 字号阶梯：封面主标 60 / 英文 22 / 扉页大数字 150 / 页面主标 34 / 卡片小标 24 / 正文 20 / 表格 16 / 页脚 14。

### 视觉母题
- 每页主标题下一条 2px 科技蓝贯通细线（仅标题处，不下放到卡片）。
- 页脚左：章节标签；页脚右：页码。位置全篇固定。
- 封面/扉页/结束页用同一套节点网络科技示意图（SVG 抽象几何，非具象场景）。

### 配图清单（跨页）
| 文件 | 用途 | 生成方式 | 真实内容 | 页 |
| :-- | :-- | :-- | :-- | :-- |
| cover_network | 封面主视觉 | SVG | 抽象节点网络/电路网格 | P01 |
| srtf_result.png | 证据截图 | 材料图 | SRTF 程序输出 | P06 |
| rr_result.png | 证据截图 | 材料图 | RR 程序输出 | P06 |
| pc_result.png | 证据截图 | 材料图 | 生产者消费者输出 | P11 |
| 甘特时间轴 | 时间轴 | SVG | SRTF/RR 调度序列 | P06 |
| PC 结构模型 | 架构图 | SVG | 生产者—缓冲区—消费者 + 信号量 | P09 |
| PV 流程 | 流程图 | SVG | 生产者/消费者 P/V 顺序 | P10 |
| 阻塞唤醒轴 | 时间轴 | SVG | 空仓/满仓阻塞与唤醒 | P11 |
| 性能对比 | 柱状图 | Chart | 平均周转/带权周转 | P07 |
| 命中率曲线 | 折线图 | Chart | 七算法命中率（10 个代表点）| P14 |
| 写回对比 | 柱状图 | Chart | CLOCK vs 改进CLOCK 写回 | P15 |

## 二、逐页规划

| # | title | type | role | rhythm | layout | anti_pattern |
| :-- | :-- | :-- | :-- | :-- | :-- | :-- |
| 01 | 操作系统课程设计 | cover | hero | peak | 深蓝全出血+节点网 | 禁白底/多卡 |
| 02 | 汇报目录 | catalog | supporting | valley | 左深栏+三编号导航 | 禁圆球编号 |
| 03 | 项目概述 | content | supporting | valley | 三段骨架+模块关系图 | 禁大段文字 |
| 04 | 实验一 进程调度 | section | transition | transition | 大数字01+要点 | 禁四卡预览 |
| 05 | 两种调度算法 | content | supporting | valley | SRTF/RR 双栏对照 | 禁等宽无结论 |
| 06 | 调度时间图 | content | supporting | valley | 甘特时间轴+截图证据 | 禁截图堆砌 |
| 07 | 调度性能对比 | content | hero | peak | KPI+柱状图+结论条 | 禁数字塞角落 |
| 08 | 实验二 同步互斥 | section | transition | transition | 大数字02+要点 | 禁四卡预览 |
| 09 | 生产者—消费者模型 | content | supporting | valley | 架构图+信号量表 | 禁纯文字列表 |
| 10 | 同步与互斥机制 | content | supporting | valley | P/V流程+死锁警示 | 禁流程文字化 |
| 11 | 运行结果分析 | content | supporting | valley | 截图+阻塞唤醒轴 | 禁截图独占整页 |
| 12 | 实验三 存储管理 | section | transition | transition | 大数字03+要点 | 禁四卡预览 |
| 13 | 实验设置与算法体系 | content | supporting | valley | 七算法矩阵+设置条 | 禁大段罗列 |
| 14 | 命中率分析 | content | hero | peak | 折线图+洞察 | 禁图小于半页 |
| 15 | 写回开销与CLOCK改进 | content | supporting | valley | 柱状图+结论 | 禁只摆数字 |
| 16 | 总结 | ending | hero | peak | 深蓝全出血+三收获 | 禁白底平淡收尾 |
