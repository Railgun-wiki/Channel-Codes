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
- [开发指南](#开发指南)，用 VS Code 或 Visual Studio 把代码交给队友
- [项目启动文档](docs/project.md)，含三人分工、技术约定、目录和验收
- 公共接口包括 [编码和状态表](include/channel_codes/convolutional.h)、[Viterbi 译码](include/channel_codes/viterbi.h)和 [BPSK/AWGN 信道](include/channel_codes/channel.h)
- [AGENTS.md](AGENTS.md)，供在仓库中工作的编码助手使用

## 开发指南

下面按 Windows 上的 **VS Code** 和 **Visual Studio（VS）** 来写。选自己用的那个，跟着做就行。

### 1. 装工具并拿到代码

编译器把 C++ 代码变成能运行的程序。CMake 读仓库里的 `CMakeLists.txt`，告诉编译器要编哪些文件。Git 记录每次改动，也负责和队友交换代码。

- **VS**：打开 Visual Studio Installer，在 **修改** 里勾选 **使用 C++ 的桌面开发**。保留 **C++ CMake tools for Windows**。这一套带上了编译器和 CMake，Git 可以直接用 VS 里的按钮。 [VS 安装说明](https://learn.microsoft.com/en-us/cpp/build/cmake-projects-in-visual-studio#installation)
- **VS Code**：也要有上面的 C++ 工具。电脑上只有 VS Code 的话，可用 **Visual Studio Build Tools** 安装同一套工具。再装微软的 **C/C++** 和 **CMake Tools** 扩展，以及 **Git for Windows**，装完重开 VS Code。 [VS Code 的 C++ 环境](https://code.visualstudio.com/docs/cpp/config-msvc#prerequisites) · [Git for Windows](https://git-scm.com/install/windows)

先向组长拿**共享仓库地址**和访问权限。**克隆（Clone）**就是把仓库复制到自己电脑。第一次做一次，之后打开同一个文件夹。

- **VS**：启动页选 **克隆存储库（Clone a repository）**，粘贴地址，选保存位置，点 **Clone**。 [VS 克隆说明](https://learn.microsoft.com/en-us/visualstudio/version-control/git-clone-repository?view=visualstudio)
- **VS Code**：按 `Ctrl+Shift+P`，找 **Git: Clone**，粘贴地址，选保存位置，完成后点 **Open**。 [VS Code 克隆说明](https://code.visualstudio.com/docs/sourcecontrol/repos-remotes#clone-repositories)

### 2. 先编译一次

打开能看到 `README.md` 和 `CMakeLists.txt` 的那一层文件夹。

- **VS**：等 CMake 配置完成，在顶部的启动项选 `channel_codes`（可能显示为 `channel_codes.exe`），然后点 **生成 → 全部生成（Build → Build All）**。 [VS 的 CMake 说明](https://learn.microsoft.com/en-us/cpp/build/cmake-projects-in-visual-studio#building-cmake-projects)
- **VS Code**：按 `Ctrl+Shift+P`，运行 **CMake: Select a Kit**，选刚装好的 Visual Studio C++ 编译器。再运行 **CMake: Configure** 和 **CMake: Build**。 [VS Code 的 CMake 说明](https://code.visualstudio.com/docs/cpp/cmake-linux#configure-using-cmake-kits)

看到构建成功，就可以开始改代码。现在仿真还是空壳，点运行会看到 `BER simulation is not implemented`。这是程序自己打出的提示，编译结果看构建输出。

### 3. 开自己的分支，改一小块

**分支**是自己的工作线。每次开新任务前，先确认上次改的代码已经提交，再切到组里用来合并代码的分支。点 **Pull（拉取）**，拿到队友已经合进去的改动，然后开自己的分支。A 可用 `feat/encoder`，B 可用 `feat/viterbi`，C 可用 `feat/simulation`。

- **VS**：用状态栏的分支选择器切换分支，用 **Git → Pull** 拉取，用 **Git → New Branch** 建并切到自己的分支。 [VS 分支操作](https://learn.microsoft.com/en-us/visualstudio/version-control/git-create-branch)
- **VS Code**：点左下角的分支名切换。用 `Ctrl+Shift+P` 搜 **Git: Pull** 拉取，再搜 **Git: Create Branch...** 建分支。看左下角是否已显示自己的分支名。 [VS Code 分支操作](https://code.visualstudio.com/docs/sourcecontrol/branches-worktrees)

| 谁 | 先改这里 | 做好后先检查 |
| --- | --- | --- |
| A · 编码 | [convolutional.cpp](src/convolutional/convolutional.cpp) | 输入信息位 `1`，编码器补尾后应输出 `11 10 11` |
| B · 译码 | [viterbi.cpp](src/viterbi/viterbi.cpp) | 用 A 的例子，无噪声时两种译码都应找回 `1` |
| C · 信道和仿真 | [channel.cpp](src/channel/channel.cpp)、[main.cpp](src/simulation/main.cpp) | 先检查 0 变成 `+1`、1 变成 `-1`，再把同一组接收样本交给两条译码路径 |

`src/` 里写代码，`include/channel_codes/` 里的 `.h` 文件说明函数怎么用。改函数参数前先和用到它的队友说一声。改完保存，再用第 2 步的按钮编译，记录自己实际检查了什么。 [详细参数和验收条件](docs/project.md#公共接口)

### 4. 保存这次改动，交给队友

先点开改动的文件看差异，再点文件旁边的 **+**。这一步叫**暂存（Stage）**，意思是选它放进这次提交。选自己刚改的文件即可，`.vs/`、`out/` 和 `build/` 里的编辑器或构建文件留在自己电脑。

**提交（Commit）**是给这次改动存一份记录。标题用 `模块: 内容`，冒号后加空格。比如加编码功能写 `convolutional: add zero-tail encoding`，修译码写 `viterbi: fix traceback`，只改文档写 `docs: update build steps`。

- **VS**：在 **Git Changes** 里暂存文件、填标题，点 **Commit Staged**。点 **Push** 把自己的分支传到共享仓库。 [VS 提交操作](https://learn.microsoft.com/en-us/visualstudio/version-control/git-make-commit)
- **VS Code**：点左栏的 **源代码管理（Source Control）**，暂存文件、填标题，点 **Commit**。第一次上传点 **Publish Branch**，之后可以从菜单点 **Push**。 [VS Code 提交操作](https://code.visualstudio.com/docs/sourcecontrol/staging-commits)

上传后，到共享仓库网页发**合并请求（PR）**，请队友把改动合进来。来源选自己的分支，目标选小组的共享分支。写两句话说清改了什么、怎么检查的，然后把链接发给负责检查的队友。队友确认后再合并。 [三人协作安排](docs/project.md#三人协作) · [GitHub 发 PR 的步骤](https://docs.github.com/en/pull-requests/how-tos/create-pull-requests/creating-a-pull-request)

### 补充链接

- VS Code 找不到 Git 或首次提交提示需要填姓名和邮箱。 [Git 设置和常见错误](https://code.visualstudio.com/docs/sourcecontrol/troubleshooting)
- VS Code 找不到 CMake。 [CMake Tools 安装说明](https://github.com/microsoft/vscode-cmake-tools#setup-and-installation)
- Linux 或 macOS 的编译工具怎么装。 [Linux](https://code.visualstudio.com/docs/cpp/cmake-linux#prerequisites) · [macOS](https://code.visualstudio.com/docs/cpp/config-clang-mac#prerequisites)
- 想用终端编译。 [命令行构建](docs/project.md#命令行构建)
