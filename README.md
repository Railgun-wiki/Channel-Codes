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

开工时先将三位成员对应到启动文档中的 A、B、C，再按已定义的接口并行开发编码、译码和仿真。
