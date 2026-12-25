# engine

## Feature

- Render Pipeline

	cluster deferred lighting, PBR, TAA, shadow, SSAO, 

- Gameplay

	ECS Framework

- Script Binding

	cpython with cxx binding interface

- Physics

	powered by NVIDIA Physx

## Screenshot

![gun](resource/images/screenshot/gun.png)
![ball](resource/images/screenshot/pbr.png)
![cluster](resource/images/screenshot/cluster1000.png)
![taa](resource/images/screenshot/taa.png)
![taa_detail](resource/images/screenshot/taa_detail.png)
![fog_inside](resource/images/screenshot/fog_inside.png)
![fog_ea](resource/images/screenshot/fog_ea.png)
![rotate](resource/images/screenshot/rotate.gif)
![table](resource/images/screenshot/table.gif)

## Build and run

Use [xmake](https://xmake.io/) 2.9.8 or newer and a C++17 toolchain.
The bundled PhysX and CPython 3.9 libraries target Windows x64 (MSVC)
and Linux x86-64 (GCC or Clang). Running the scene requires OpenGL 4.3.

```sh
git clone https://github.com/Hithy/engine.git
cd engine
xmake -y
xmake run engine
```

The first build needs network access. On Windows, xmake builds packages
from source and caches them. Some packages use CMake internally. GLAD
uses a build-time Python interpreter separate from the embedded runtime.
Local clones under `3rd/` from older builds are unused.

`xmake run engine` sets the working directory to the repository root so the
engine can find `3rd/python`, `script`, `shader` and `resource`. Use this same
working directory in a debugger. On Windows the build copies the runtime
DLLs to `build/windows/x64/<mode>/` alongside the executable. When migrating
from a build with bundled GLAD and ImGui, use a fresh build directory
(`xmake f -o build-new`) to avoid linking stale copies of their libraries.

## Dependencies

[`xmake/dependencies.lua`](xmake/dependencies.lua) pins GLFW, GLM, stb,
GLAD, ImGui and Assimp. GLAD targets OpenGL 4.3 Core. ImGui uses only
the GLFW and OpenGL 3 backends. Assimp retains its importers and builds
without exporters. The stb_image implementation lives in
[`src/render/stb_image.cpp`](src/render/stb_image.cpp).

The [CPython 3.9.7](xmake/packages/python/xmake.lua) and
[PhysX 4.1.2](xmake/packages/physx/xmake.lua) packages use the bundled headers
and libraries under `3rd/`. The embedded standard library omits CPython's
own regression suite (`Lib/test`). The Windows runtime includes Python 3.9,
PhysX, PhysXCommon, PhysXFoundation and the two VCRuntime DLLs.
The engine also requires the MSVC C++ runtime (`MSVCP140.dll`).
If you add Python native extensions or PhysX cooking, include their
dependencies in the runtime rule and test them in a fresh build.

## Development

The default `releasedbg` mode enables optimization and debug symbols.
Switch modes with `xmake f -m debug`, `xmake f -m release` or
`xmake f -m releasedbg`, then run `xmake`. Debug mode disables optimization
but keeps `NDEBUG` for compatibility with PhysX and uses the release CRT
on Windows because the repository ships the release Python DLL.

```sh
xmake test                          # Headless runtime smoke test
xmake project -k compile_commands   # Compilation database for editors
```

The `engine` executable and the optional `engine-smoke` test share the
`engine-core` static library. The test initializes PhysX, imports an OBJ
with Assimp, decodes a PNG, loads the Python scene module, calls native
bindings and checks shader access. It does not require an OpenGL context.

Edit [scene.py](script/ecs/scene.py) to change the default scene.

