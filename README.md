# Qt-MusicPlayer

这是一个使用 Qt Widgets 和 MPlayer 实现的 Linux 音乐播放器示例。

本项目是**基于实际音乐播放器项目提炼出的简版**：保留歌曲选择、播放控制、进度与音量调节、LRC 歌词显示等主要功能，便于阅读和学习；代码结构与功能范围经过简化，不代表原项目的完整实现。

仓库附带了几首示例歌曲及对应歌词文件，方便运行体验。示例音频仅用于项目演示；使用或再分发时请遵守相应作品的版权要求。

## 功能

- 扫描 `song/` 目录中的 MP3 文件并显示歌曲列表
- 播放、暂停、上一曲、下一曲
- 调节音量、拖动进度条跳转
- 读取同名 `.lrc` 文件并显示当前、上一句和下一句歌词
- 歌曲结束后自动播放下一首，并循环播放列表

## 示例歌曲

`song/` 目录包含以下示例歌曲和同名 LRC 歌词文件：

- 父亲写的散文诗
- 光年之外
- 海阔天空
- 离别开出花
- 你有没有真的爱过我
- 山风山风等等我
- 演员
- 雨爱

## 环境要求

- Linux
- Qt 5（Core、Gui、Widgets）和 qmake
- C++11 编译器
- MPlayer
- ALSA 音频输出

播放器通过 Linux 进程、FIFO 和管道与 MPlayer 通信，因此当前实现面向 Linux 环境。

## 编译与运行

在 Linux 中进入包含 `MusicPlayer.pro` 的项目根目录：

```bash
qmake MusicPlayer.pro
make
./MusicPlayer
```

请从项目根目录启动程序，因为歌曲目录和 FIFO 使用相对路径。选择歌曲后，程序会启动 MPlayer；启动时需要系统能够通过 `PATH` 找到 `mplayer`。

## 歌曲与歌词格式

将 MP3 与 LRC 文件放入 `song/`，并保持文件名主体一致：

```text
song/
├── 示例歌曲.mp3
└── 示例歌曲.lrc
```

歌词采用常见 LRC 时间标签，例如：

```text
[00:12.34]这里是一句歌词
```

可选的歌曲信息行可以使用如下格式：

```text
[00:00.00]歌曲名 - 歌手名
```

## 项目文件

- `main.cpp`：Qt 应用入口
- `mainwindow.*`：主窗口、播放控制、进度与歌词更新
- `songlistdialog.*`：歌曲扫描与选择窗口
- `mplayer.*`：MPlayer 进程和 FIFO 命令封装
- `mplayerreadthread.*`：异步读取 MPlayer 输出
- `*.ui`：Qt Designer 界面文件
- `MusicPlayer.pro`：qmake 项目配置

## 说明

本仓库用于学习 Qt Widgets、进程通信和基础音乐播放器流程。不同 Linux 发行版的 MPlayer、ALSA 设备配置可能不同；如果没有声音，请先确认 MPlayer 能独立播放音频，并检查系统音频输出设置。
