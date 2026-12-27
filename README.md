<p align="center">
  <img src="./resources/icons/app_icon.svg" width="128" alt="QtOsg application icon">
</p>

<h1 align="center">QtOsg</h1>

<p align="center"><b>Inspect GLB, LMB, OBJ and other 3D models on the desktop with scene-tree picking, node properties, view controls and rendering statistics.</b></p>

<p align="center">
  <a href="./README.md">English</a> | <a href="./README.zh-CN.md">简体中文</a>
</p>

<p align="center">
  <img src="https://img.shields.io/badge/C%2B%2B-17-3776AB?style=flat-square" alt="C++17"> <img src="https://img.shields.io/badge/Qt-5.14.2%2B-3776AB?style=flat-square" alt="Qt 5.14.2+"> <img src="https://img.shields.io/badge/OpenSceneGraph-3.6.5-3776AB?style=flat-square" alt="OpenSceneGraph 3.6.5"> <img src="https://img.shields.io/badge/CMake-3.14%2B-3776AB?style=flat-square" alt="CMake 3.14+"> <img src="https://img.shields.io/badge/Platform-Windows%20%7C%20Linux-4B5563?style=flat-square" alt="Platform: Windows and Linux">
</p>

QtOsg (`LMBModelViewer`) embeds an OpenSceneGraph rendering viewport inside a Qt 5 main window to inspect 3D models, browse scene graph hierarchies, pick and highlight geometry nodes, and switch projection or rendering states interactively. It ships with custom `osgDB` plugins for `.lmb` and `.gltf`/`.glb` formats alongside OpenSceneGraph's built-in readers.

## Highlights

| Highlight | Why it matters |
|---|---|
| Multi-format 3D loading | Opens `.lmb`, `.gltf`, `.glb`, `.osg`, `.osgt`, `.ive`, and `.obj` models through `osgDB::Registry` and bundled custom plugins (`osgdb_lmb`, `osgdb_gltf`). |
| Embedded OSG OpenGL viewport | Integrates `osgViewer::Viewer` into `QOpenGLWidget` with 4x MSAA, `TrackballManipulator`, orthographic/perspective switching, and six standard camera views. |
| Scene hierarchy and node picking | Displays the loaded `osg::Node` tree in a left dock and lets you left-click geometry in the viewport to highlight it in red and inspect its properties. |
| Real-time rendering controls | Toggles wireframe (`W`), backface culling (`B`), lighting (`L`), and OSG performance statistics (`S`) directly from the keyboard, plus live FPS and memory readouts in the status bar. |
| Extensible OSG plugin layout | Isolates format parsers under `plugins/` so additional `osgdb_*` readers can be compiled into `osgPlugins-3.6.5` and loaded at startup. |

## Architecture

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

- **`src/main.cpp`**: Preloads `osgdb_lmb` and `osgdb_gltf` via `osgDB::Registry::instance()->loadLibrary(...)` and launches `MainWindow`.
- **`MainWindow` (`src/view/MainWindow.h`, `src/view/MainWindow.cpp`)**: Manages menus, the central `OSGWidget`, the left scene-tree dock, the right node-properties dock, and the status bar showing FPS and memory usage (working set via Windows `Psapi`; `0.0 MB` on non-Windows).
- **`OSGWidget` (`src/view/OSGWidget.h`, `src/view/OSGWidget.cpp`)**: Hosts `osgViewer::Viewer` on `osgViewer::GraphicsWindowEmbedded`, handles camera navigation, orthographic/perspective projection, ray-based node picking (`osgUtil::LineSegmentIntersector`), red selection highlight, and render-state toggles.
- **`plugins/`**: Contains `osgdb_lmb` (`ReaderWriterLMB`, `LmbParser`), `osgdb_gltf` (`ReaderWriterGLTF`, `GltfParser` backed by `third-party/tinygltf`), and shared `PluginLogger`.

## Quick Install

### Prerequisites

- **OS**: Windows 10/11 or Linux
- **Compiler**: C++17-compatible compiler (MSVC 2017+ recommended on Windows)
- **Build tool**: CMake 3.14+
- **Qt 5**: 5.14.2+ (`Core`, `Gui`, `Widgets`, `OpenGL`, `Svg`)
- **OpenSceneGraph**: 3.6.5 (`osg`, `osgDB`, `osgGA`, `osgUtil`, `osgViewer`, `osgText`, `osgAnimation`)

### Build from Source

```bash
git clone https://github.com/zly258/QtOsg.git
cd QtOsg
mkdir build && cd build
cmake .. -DQT_DIR="<path-to-qt5>" -DOSG_DIR="<path-to-osg-3.6.5>"
cmake --build . --config Release
```

On Windows, example paths matching the default CMake cache entries are:

```powershell
cmake .. -DQT_DIR="D:/tools/QT/5.14.2/msvc2017_64" -DOSG_DIR="D:/tools/OSG/OpenSceneGraph-3.6.5-debug"
cmake --build . --config Release
```

The build produces the `LMBModelViewer` executable and compiles `osgdb_lmb` and `osgdb_gltf` into `<build-dir>/osgPlugins-3.6.5`.

## Quick Start

1. Ensure the Qt 5 and OpenSceneGraph runtime libraries (and `osgPlugins-3.6.5`) are discoverable on your system `PATH` / library path.
2. Launch the viewer from the build output directory:

```bash
# Windows (MSVC multi-config)
./src/Release/LMBModelViewer.exe

# Linux
./src/LMBModelViewer
```

3. Open a model via **File -> Open...** (`文件 -> 打开...`) and select any supported 3D file (`.lmb`, `.gltf`, `.glb`, `.osg`, `.osgt`, `.ive`, or `.obj`).
4. Inspect the model:
   - The 3D model renders in the central viewport (orthographic projection is enabled by default).
   - The left **Model Structure** (`模型结构`) dock expands the loaded `osg::Node` hierarchy.
   - Left-clicking a mesh highlights the picked `osg::Geode` in red and populates the right **Properties** (`属性`) dock with node name, class, translation, vertex/primitive-set counts, diffuse material, and texture unit count.

## Controls and Supported Formats

### Supported Formats

| Format | Extensions | Reader |
|---|---|---|
| LMB | `.lmb` | Custom `osgdb_lmb` plugin (`ReaderWriterLMB` / `LmbParser`) |
| glTF / GLB | `.gltf`, `.glb` | Custom `osgdb_gltf` plugin (`ReaderWriterGLTF` / `GltfParser` + `tinygltf`) |
| OpenSceneGraph native | `.osg`, `.osgt`, `.ive` | OpenSceneGraph built-in plugins |
| Wavefront OBJ | `.obj` | OpenSceneGraph built-in plugin |

### Mouse and Keyboard Controls

| Input | Action |
|---|---|
| Left-button drag | Rotate camera (`TrackballManipulator`) |
| Left-button click | Pick node at cursor, highlight in red, and show properties |
| Middle-button drag | Pan camera |
| Right-button drag | Forwarded to `TrackballManipulator` (zoom in perspective mode) |
| Mouse wheel | Zoom view (adjusts orthographic scale or perspective scroll) |
| `W` | Toggle wireframe polygon mode |
| `B` | Toggle backface culling |
| `L` | Toggle OpenGL lighting |
| `S` | Toggle OSG `StatsHandler` overlay |

### Menu Actions

- **File (`文件`)**: `Open...` (`打开...`) to load a 3D model.
- **View (`视图`)**: Toggle `Orthographic View` (`正交视图`) and switch between six standard views (`Front`, `Back`, `Left`, `Right`, `Top`, `Bottom`).
- **Scene (`场景`)**: `Clear Scene` (`清空场景`) to remove loaded nodes and reset selection.

## Configuration and Plugin Extension

### CMake Path Variables

Root [`CMakeLists.txt`](./CMakeLists.txt) exposes two cache paths:

```cmake
set(QT_DIR "D:/tools/QT/5.14.2/msvc2017_64" CACHE PATH "Qt5 root path")
set(OSG_DIR "D:/tools/OSG/OpenSceneGraph-3.6.5-debug" CACHE PATH "OSG root path")
```

Note on Windows post-build plugin copy: [`plugins/osgdb_lmb/CMakeLists.txt`](./plugins/osgdb_lmb/CMakeLists.txt) and [`plugins/osgdb_gltf/CMakeLists.txt`](./plugins/osgdb_gltf/CMakeLists.txt) define `OSG_PLUGIN_DIR` (`D:/tools/OSG/OpenSceneGraph-3.6.5-debug/bin/osgPlugins-3.6.5`) and run a `POST_BUILD` step on `WIN32` to copy each built plugin DLL into that directory. Update `OSG_PLUGIN_DIR` if your local OSG installation uses a different path.

### Adding a Custom OSG Plugin

1. Create a new subdirectory under `plugins/` (for example, `plugins/osgdb_<format>`).
2. Implement an `osgDB::ReaderWriter` subclass and add its `CMakeLists.txt` targeting `${CMAKE_BINARY_DIR}/osgPlugins-3.6.5`.
3. Register the subdirectory in [`plugins/CMakeLists.txt`](./plugins/CMakeLists.txt).
4. Load the plugin in [`src/main.cpp`](./src/main.cpp) via `osgDB::Registry::instance()->loadLibrary("osgdb_<format>")` and add its file extension to the file dialog filter in [`src/view/MainWindow.cpp`](./src/view/MainWindow.cpp).

## Contributing

Issues and pull requests are welcome at [GitHub Issues](https://github.com/zly258/QtOsg/issues).

1. Fork the repository.
2. Create a feature branch (`git checkout -b feature/your-change`).
3. Commit your changes (`git commit -m "Describe your change"`).
4. Push the branch (`git push origin feature/your-change`) and open a pull request.
