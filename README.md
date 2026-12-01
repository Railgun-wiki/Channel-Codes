# Channel Codes · 卷积码课程作业

实现卷积码编码和 Viterbi 译码，在 BPSK + AWGN 信道上比较硬判决与软判决的误码率。编码、译码和信道通过 C ABI 对接，各模块可以用 C++ 或 Rust 实现。目前可以构建工程骨架，算法和实验入口仍是占位。

## 要交付什么

| 范围 | 交付物 |
| --- | --- |
| 必做 · 编码 | 确定卷积码参数，生成状态转移表，实现从零状态出发、补零回到零状态的编码器 |
| 必做 · 译码 | 使用同一份状态表实现硬判决和软判决 Viterbi，恢复原始信息位 |
| 必做 · 仿真 | 在相同的 `Eb/N0` 扫描点比较两种译码，提供可复跑的参数、BER 数据和双曲线图 |
| 选做 · 加分 | 必做项验收后视进度决定是否实现 BCJR 译码、Turbo 编译码，并分别补做 BER 仿真 |

课程题目未规定报告格式或截止日期。项目拟在仓库中保留实验说明，记录编码参数、实验命令、数据和曲线，便于复现和提交。

## 仓库入口

- [课程题目](docs/Course%20Work.pdf)
- [课程提供的 C 程序模板](src/course%20work.txt)
- [开发指南](#开发指南)，从选任务到请队友检查
- [项目启动文档](docs/project.md)，含三人分工、技术约定、目录和验收
- 公共接口包括 [编码和状态表](include/channel_codes/convolutional.h)、[Viterbi 译码](include/channel_codes/viterbi.h)和 [BPSK/AWGN 信道](include/channel_codes/channel.h)
- [AGENTS.md](AGENTS.md)，供在仓库中工作的编码助手使用

## 构建骨架

准备 CMake 3.20 或更高版本及支持 C++17 的编译器。在仓库根目录运行

```sh
cmake -S . -B build
cmake --build build
./build/src/simulation/channel_codes --help
```

编码、译码、信道和仿真入口均使用 C++ 占位。未实现的 C ABI 函数返回 `CC_NOT_IMPLEMENTED`，直接运行仿真入口会提示尚未实现并以失败状态退出。

## 开发指南

### 1. 选自己要做的一块

| 谁 | 去哪里改 | 先检查什么 |
| --- | --- | --- |
| A · 编码 | [src/convolutional/convolutional.cpp](src/convolutional/convolutional.cpp) | 输入信息位 `1`，补两个零后应得到 `11 10 11` |
| B · 译码 | [src/viterbi/viterbi.cpp](src/viterbi/viterbi.cpp) | 用 A 的例子，无噪声时两种译码都应找回信息位 `1` |
| C · 信道和仿真 | [src/channel/channel.cpp](src/channel/channel.cpp)、[src/simulation/main.cpp](src/simulation/main.cpp) | 先检查 0 变成 `+1`、1 变成 `-1`，再把同一组接收样本交给两条译码路径 |

`src/` 里写实现，`include/channel_codes/` 的头文件写的是大家共用的规则。先读自己模块的头文件。需要改函数参数或数据格式时，先和会用到它的队友核对。详细参数见 [项目启动文档](docs/project.md#公共接口)。

### 2. 开分支，改一点，跑一遍

先切到小组用来合并代码的分支，确认工作区干净，再开自己的分支。下面以 A 为例。

```sh
git status --short --branch
git switch -c feat/encoder
```

第一次先[构建工程](#构建骨架)。改完一小块后，再跑 `cmake --build build`，并用上表的小例子检查输出。现在的 `--help` 只能验证程序能启动，能否正确编码或译码得看小例子的结果。

### 3. 用模块名写提交信息

先写「改了哪一块」，再写「做了什么」。冒号后加一个空格。文档也照这个格式写。

```text
模块: 内容
```

| 你改了什么 | 提交信息示例 |
| --- | --- |
| 给编码器加补零 | `convolutional: add zero-tail encoding` |
| 修译码回溯 | `viterbi: correct traceback start state` |
| 加信道检查用例 | `channel: test zero-noise case` |
| 改开发指南 | `docs: update the development guide` |
| 改助手规则 | `agents: update repository instructions` |

几处改动都为同一件事服务，就用它们共同的模块名。两件独立的事分开提交。改动较大时，在正文写清为什么改、怎么验证。改了共用接口时，也写清队友要怎么调整调用。

比如你只改了 README，先看差异，再把这一个文件放进提交。

```sh
git diff
git add -- README.md
git diff --cached
git commit -m "docs: update the README"
```

### 4. 请队友看一眼

把分支交给评审人，告诉对方改了哪一块、跑了什么命令、得到了什么。按协作表互相检查，确认后再合入共享分支。 [三人协作安排](docs/project.md#三人协作)
