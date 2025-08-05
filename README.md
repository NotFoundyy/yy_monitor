# YY Monitor - Qt视频监控系统

[![Qt](https://img.shields.io/badge/Qt-5.12+-green.svg)](https://www.qt.io/)
[![C++](https://img.shields.io/badge/C++-11-blue.svg)](https://isocpp.org/)
[![License](https://img.shields.io/badge/License-MIT-yellow.svg)](LICENSE)

一个基于Qt框架开发的现代化视频监控系统，支持实时监控、视频回放、用户管理等功能。

## 🎯 项目特性

### 核心功能
- **实时监控**: 支持多路视频流实时显示
- **视频回放**: 历史视频文件播放和查询
- **用户管理**: 用户注册、登录和权限管理
- **拍照功能**: 实时截图保存
- **视频录制**: 支持视频录制和保存
- **多通道显示**: 支持单通道和四通道显示模式切换

### 技术特性
- **Qt框架**: 基于Qt 5.12+开发，跨平台支持
- **FFmpeg集成**: 使用FFmpeg进行视频编解码
- **SQLite数据库**: 本地数据存储和管理
- **多线程架构**: 使用多线程处理视频流和UI响应
- **模块化设计**: MVC架构，代码结构清晰

## 📁 项目结构

```
monitor/
├── bin/                    # 可执行文件和依赖库
├── control/               # 控制器层
│   ├── maincontroller.cpp
│   ├── mycontroller.cpp
│   ├── settingcontroller.cpp
│   └── startitem.cpp
├── model/                 # 模型层
│   ├── decodetoh264.cpp   # H264解码
│   ├── decodetorgb32.cpp  # RGB32解码
│   ├── encodetoh264.cpp   # H264编码
│   ├── mainmodel.cpp      # 主模型
│   ├── singletondb.cpp    # 数据库单例
│   └── usermodel.cpp      # 用户模型
├── view/                  # 视图层
│   ├── mainwidget.cpp     # 主界面
│   ├── camerawidget.cpp   # 摄像头组件
│   ├── loginwidget.cpp    # 登录界面
│   ├── playbackwidget.cpp # 回放界面
│   └── settingview.cpp    # 设置界面
├── thread/                # 线程模块
│   ├── camerathread.cpp   # 摄像头线程
│   ├── playthread.cpp     # 播放线程
│   └── videothread.cpp    # 视频处理线程
├── ffmpeglib/             # FFmpeg库文件
├── img/                   # 图片资源
├── video/                 # 视频文件存储
├── photo/                 # 照片存储
└── save_video/           # 录制的视频文件
```

## 🚀 安装和运行

### 环境要求
- Qt 5.12 或更高版本
- C++11 兼容的编译器
- Windows 10/11 (当前版本)
- FFmpeg 库文件 (已包含在项目中)

### 编译步骤

1. **克隆项目**
```bash
git clone https://github.com/NotFoundyy/yy_monitor.git
cd yy_monitor
```

2. **使用Qt Creator打开项目**
   - 打开Qt Creator
   - 选择"打开项目"
   - 选择 `monitor.pro` 文件

3. **配置项目**
   - 确保Qt版本为5.12+
   - 配置编译器为支持C++11的版本

4. **编译项目**
   - 在Qt Creator中点击"构建项目"
   - 或使用命令行：
```bash
qmake monitor.pro
make
```

### 运行程序
编译完成后，可执行文件位于 `bin/` 目录下：
```bash
cd bin
./monitor.exe
```

## 📖 使用说明

### 启动界面
程序启动后会显示启动动画，然后进入主界面。

### 主要功能

#### 1. 实时监控
- 点击"监控"按钮进入实时监控界面
- 支持多路视频流同时显示
- 双击视频窗口可放大显示
- 点击"田字形"按钮恢复四通道显示

#### 2. 视频回放
- 点击"回放"按钮进入视频回放界面
- 选择日期查看历史视频文件
- 支持视频播放控制（播放、暂停、进度调节）
- 支持不同播放速度调节

#### 3. 拍照功能
- 在监控界面点击"拍照"按钮进行截图
- 照片自动保存到 `photo/` 目录
- 可在照片列表中查看所有截图

#### 4. 用户管理
- 支持用户注册和登录
- 用户信息存储在本地SQLite数据库中
- 支持用户权限管理

#### 5. 系统设置
- 点击"设置"按钮进入设置界面
- 可配置视频参数、存储路径等

## 🔧 技术架构

### MVC模式
- **Model**: 数据处理层，包含视频编解码、数据库操作等
- **View**: 用户界面层，包含各种窗口和组件
- **Controller**: 控制层，处理用户交互和业务逻辑

### 多线程设计
- **主线程**: 处理UI界面和用户交互
- **摄像头线程**: 处理摄像头数据采集
- **播放线程**: 处理视频播放
- **视频处理线程**: 处理视频编解码

### 数据库设计
使用SQLite数据库存储：
- 用户信息
- 视频文件记录
- 系统配置信息

## 📝 开发说明

### 添加新功能
1. 在相应的模块中添加代码（model/view/control）
2. 更新 `monitor.pro` 文件添加新文件
3. 重新编译项目

### 调试
- 使用Qt Creator的调试功能
- 查看控制台输出的调试信息
- 检查日志文件

## 🤝 贡献指南

欢迎提交Issue和Pull Request来改进这个项目！

1. Fork 这个项目
2. 创建你的特性分支 (`git checkout -b feature/AmazingFeature`)
3. 提交你的更改 (`git commit -m 'Add some AmazingFeature'`)
4. 推送到分支 (`git push origin feature/AmazingFeature`)
5. 打开一个 Pull Request

## 📄 许可证

本项目采用 MIT 许可证 - 查看 [LICENSE](LICENSE) 文件了解详情。

## 👨‍💻 作者

**NotFoundyy**
- GitHub: [@NotFoundyy](https://github.com/NotFoundyy)

## 🙏 致谢

- [Qt Framework](https://www.qt.io/) - 跨平台应用开发框架
- [FFmpeg](https://ffmpeg.org/) - 音视频处理库
- [SQLite](https://www.sqlite.org/) - 轻量级数据库

## 📞 联系方式

如有问题或建议，请通过以下方式联系：
- 提交 [Issue](https://github.com/NotFoundyy/yy_monitor/issues)
- 发送邮件至：[your-email@example.com]

---

⭐ 如果这个项目对你有帮助，请给它一个星标！ 