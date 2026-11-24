<p align="center">
  <img src="./resources/icons/app_icon.svg" width="128" alt="QtOsg 应用图标">
</p>

<h1 align="center">QtOsg</h1>

<p align="center">基于 Qt 5 与 OpenSceneGraph 的轻量级桌面 3D 模型浏览器，内置自定义 LMB 与 glTF/GLB 读取插件。</p>

<p align="center">
  <a href="./README.md">English</a> | <a href="./README.zh-CN.md">简体中文</a>
</p>

<p align="center">
  <img src="https://img.shields.io/badge/C%2B%2B-17-3776AB?style=flat-square" alt="C++17"> <img src="https://img.shields.io/badge/Qt-5.14.2%2B-3776AB?style=flat-square" alt="Qt 5.14.2+"> <img src="https://img.shields.io/badge/OpenSceneGraph-3.6.5-3776AB?style=flat-square" alt="OpenSceneGraph 3.6.5"> <img src="https://img.shields.io/badge/CMake-3.14%2B-3776AB?style=flat-square" alt="CMake 3.14+"> <img src="https://img.shields.io/badge/Platform-Windows%20%7C%20Linux-4B5563?style=flat-square" alt="支持平台：Windows 与 Linux">
</p>

QtOsg（构建目标名 `LMBModelViewer`）在 Qt 5 主窗口中嵌入 OpenSceneGraph 渲染视口，用于查看 3D 模型、浏览场景节点树、拾取并高亮几何节点，以及交互式切换投影与渲染状态。除 OpenSceneGraph 原生读取插件外，项目还内置了面向 `.lmb` 与 `.gltf`/`.glb` 格式的自定义 `osgDB` 插件。

## 核心亮点

| 特性 | 说明与技术依据 |
|---|---|
| 多格式 3D 模型加载 | 通过 `osgDB::Registry` 与内置自定义插件（`osgdb_lmb`、`osgdb_gltf`）支持加载 `.lmb`、`.gltf`、`.glb`、`.osg`、`.osgt`、`.ive` 和 `.obj` 文件。 |
| 嵌入式 OSG 渲染视口 | 在 `QOpenGLWidget` 中集成 `osgViewer::Viewer`，启用 4x MSAA 与 `TrackballManipulator`，支持正交/透视投影切换及六种标准视角。 |
| 场景层级树与节点拾取 | 左侧停靠栏展示完整的 `osg::Node` 场景结构；在视口中左键点击模型可红色高亮选中节点，并在右侧面板查看属性详情。 |
| 实时渲染状态与性能监控 | 支持快捷键切换线框（`W`）、背面剔除（`B`）、光照（`L`）与 OSG 统计浮层（`S`），状态栏实时显示帧率与进程内存占用。 |
| 可扩展 OSG 插件结构 | 格式解析器独立组织在 `plugins/` 目录下，便于编译输出至 `osgPlugins-3.6.5` 并在启动时注册新的 `osgdb_*` 插件。 |

## 架构概览

```text
┌──────────────────────────────────────────────────────────────────────┐
│                        MainWindow (QMainWindow)                      │
│  ┌────────────────┐  ┌──────────────────────┐  ┌──────────────────┐  │
│  │  Scene Tree    │  │      OSGWidget       │  │ Properties Panel │  │
│  │  (QTreeView)   │◀─│   (QOpenGLWidget)    │─▶│   (QTextEdit)    │  │
│  └────────────────┘  │  osgViewer::Viewer   │  └──────────────────┘  │
│                      │  Trackball / Picking │                        │
│                      └──────────┬───────────┘                        │
│                                 │ osgDB::readNodeFile                │
└─────────────────────────────────┼────────────────────────────────────┘
                                  ▼
                    ┌───────────────────────────┐
                    │      osgDB::Registry      │
                    └──────┬──────┬──────┬──────┘
                           │      │      │
             ┌─────────────┘      │      └─────────────┐
             ▼                    ▼                    ▼
    ┌─────────────────┐  ┌─────────────────┐  ┌─────────────────┐
    │    osgdb_lmb    │  │   osgdb_gltf    │  │  OSG Built-in   │
    │ ReaderWriterLMB │  │ReaderWriterGLTF │  │     Plugins     │
    │   (LmbParser)   │  │ (GltfParser +   │  │ (osg/osgt/ive/  │
    │                 │  │    tinygltf)    │  │      obj)       │
    └─────────────────┘  └─────────────────┘  └─────────────────┘
```

- **`src/main.cpp`**：程序入口，通过 `osgDB::Registry::instance()->loadLibrary(...)` 预加载 `osgdb_lmb` 和 `osgdb_gltf`，随后启动 `MainWindow`。
- **`MainWindow`（`src/view/MainWindow.h`、`src/view/MainWindow.cpp`）**：负责主窗口菜单、中央 `OSGWidget`、左侧“模型结构”树形面板、右侧“属性”面板，以及底部状态栏的帧率与内存监控（Windows 下通过 `Psapi` 读取工作集内存，非 Windows 平台显示 `0.0 MB`）。
- **`OSGWidget`（`src/view/OSGWidget.h`、`src/view/OSGWidget.cpp`）**：基于 `osgViewer::GraphicsWindowEmbedded` 承载 `osgViewer::Viewer`，实现轨迹球交互、正交/透视投影切换、射线节点拾取（`osgUtil::LineSegmentIntersector`）、红色材质高亮及渲染状态控制。
- **`plugins/`**：包含 `osgdb_lmb`（`ReaderWriterLMB`、`LmbParser`）、`osgdb_gltf`（`ReaderWriterGLTF`、`GltfParser`，依赖 `third-party/tinygltf`）以及共享的 `PluginLogger`。

## 快速安装

### 环境要求

- **操作系统**：Windows 10/11 或 Linux
- **编译器**：支持 C++17 的编译器（Windows 推荐 MSVC 2017+）
- **构建工具**：CMake 3.14+
- **Qt 5**：5.14.2+（需包含 `Core`、`Gui`、`Widgets`、`OpenGL`、`Svg` 组件）
- **OpenSceneGraph**：3.6.5（需包含 `osg`、`osgDB`、`osgGA`、`osgUtil`、`osgViewer`、`osgText`、`osgAnimation`）

### 源码构建

```bash
git clone https://github.com/zly258/QtOsg.git
cd QtOsg
mkdir build && cd build
cmake .. -DQT_DIR="<Qt5 安装路径>" -DOSG_DIR="<OSG 3.6.5 安装路径>"
cmake --build . --config Release
```

Windows 环境下可参考默认 CMake 缓存路径传入依赖目录：

```powershell
cmake .. -DQT_DIR="D:/tools/QT/5.14.2/msvc2017_64" -DOSG_DIR="D:/tools/OSG/OpenSceneGraph-3.6.5-debug"
cmake --build . --config Release
```

编译完成后将生成主程序 `LMBModelViewer`，同时将 `osgdb_lmb` 与 `osgdb_gltf` 输出至 `<build-dir>/osgPlugins-3.6.5`。

## 快速开始

1. 确认 Qt 5 与 OpenSceneGraph 的动态库以及 `osgPlugins-3.6.5` 位于系统 `PATH` 或运行库搜索路径中。
2. 从构建目录启动可执行文件：

```bash
# Windows (MSVC 多配置生成器)
./src/Release/LMBModelViewer.exe

# Linux
./src/LMBModelViewer
```

3. 在菜单栏选择 **文件 -> 打开...**，选取任意受支持的 3D 模型文件（`.lmb`、`.gltf`、`.glb`、`.osg`、`.osgt`、`.ive` 或 `.obj`）。
4. 查看与交互：
   - 模型将渲染在中央视口中（默认启用正交视图）。
   - 左侧 **模型结构** 面板自动展开当前模型的 `osg::Node` 节点树。
   - 左键单击模型表面可红色高亮选中的 `osg::Geode`，右侧 **属性** 面板将显示节点名称、类型、位置坐标、顶点与图元组数量、漫反射材质及纹理单元数。

## 操作说明与支持格式

### 支持的文件格式

| 格式 | 扩展名 | 读取方式 |
|---|---|---|
| LMB | `.lmb` | 自定义 `osgdb_lmb` 插件（`ReaderWriterLMB` / `LmbParser`） |
| glTF / GLB | `.gltf`、`.glb` | 自定义 `osgdb_gltf` 插件（`ReaderWriterGLTF` / `GltfParser` + `tinygltf`） |
| OpenSceneGraph 原生格式 | `.osg`、`.osgt`、`.ive` | OpenSceneGraph 内置插件 |
| Wavefront OBJ | `.obj` | OpenSceneGraph 内置插件 |

### 鼠标与键盘交互

| 输入操作 | 功能 |
|---|---|
| 鼠标左键拖拽 | 旋转视角（`TrackballManipulator`） |
| 鼠标左键单击 | 拾取光标处节点、红色高亮并在右侧显示属性 |
| 鼠标中键拖拽 | 平移视角 |
| 鼠标右键拖拽 | 转发至 `TrackballManipulator`（透视模式下缩放） |
| 鼠标滚轮 | 缩放视图（正交模式调整缩放比例，透视模式发送滚轮事件） |
| `W` | 切换线框渲染模式 |
| `B` | 切换背面剔除 |
| `L` | 切换 OpenGL 光照 |
| `S` | 切换 OSG `StatsHandler` 性能统计浮层 |

### 菜单功能

- **文件**：`打开...` 加载 3D 模型文件。
- **视图**：勾选/取消 `正交视图`，或通过 `标准视图` 切换前视、后视、左视、右视、顶视、底视。
- **场景**：`清空场景` 移除当前加载的模型并清除选中状态。

## 配置与插件扩展

### CMake 路径变量

根目录 [`CMakeLists.txt`](./CMakeLists.txt) 定义了以下两个依赖路径缓存变量：

```cmake
set(QT_DIR "D:/tools/QT/5.14.2/msvc2017_64" CACHE PATH "Qt5 root path")
set(OSG_DIR "D:/tools/OSG/OpenSceneGraph-3.6.5-debug" CACHE PATH "OSG root path")
```

Windows 下插件后处理复制说明：[`plugins/osgdb_lmb/CMakeLists.txt`](./plugins/osgdb_lmb/CMakeLists.txt) 与 [`plugins/osgdb_gltf/CMakeLists.txt`](./plugins/osgdb_gltf/CMakeLists.txt) 中定义了 `OSG_PLUGIN_DIR`（默认 `D:/tools/OSG/OpenSceneGraph-3.6.5-debug/bin/osgPlugins-3.6.5`），并在 `WIN32` 环境下通过 `POST_BUILD` 将编译产物复制到该目录。若本地 OSG 安装路径不同，请同步调整该变量。

### 扩展自定义 OSG 插件

1. 在 `plugins/` 下创建新的插件目录（例如 `plugins/osgdb_<format>`）。
2. 实现 `osgDB::ReaderWriter` 子类，并在对应 `CMakeLists.txt` 中将输出目录配置为 `${CMAKE_BINARY_DIR}/osgPlugins-3.6.5`。
3. 在 [`plugins/CMakeLists.txt`](./plugins/CMakeLists.txt) 中添加该子目录。
4. 在 [`src/main.cpp`](./src/main.cpp) 中调用 `osgDB::Registry::instance()->loadLibrary("osgdb_<format>")` 预加载插件，并在 [`src/view/MainWindow.cpp`](./src/view/MainWindow.cpp) 的文件打开过滤器中补充对应扩展名。

## 参与贡献

欢迎通过 [GitHub Issues](https://github.com/zly258/QtOsg/issues) 提交问题反馈或发起 Pull Request：

1. Fork 本仓库。
2. 创建特性分支（`git checkout -b feature/your-change`）。
3. 提交修改（`git commit -m "Describe your change"`）。
4. 推送分支（`git push origin feature/your-change`）并创建 Pull Request。
