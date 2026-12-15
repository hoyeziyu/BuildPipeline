# BuildPipeline

按 [Managing C++ Projects Using CMake](https://www.studyplan.dev/cmake) 做的 Greeter 练习。课程一共 61 课。这个仓库原先做到第 59 课（在 GitHub Actions 里打开发者 ZIP 包）。第 60 课的安装包和第 61 课的 GitHub Release 已经补上。学习记录在 [docs/学习笔记.md](docs/学习笔记.md)。

## 课程收尾时实际跑过的命令

在 Linux 上用 Ninja。没有 vcpkg 时，CMake 使用系统里的 spdlog、GTest 和 benchmark。

```
cmake --preset release
cmake --build --preset release
ctest --preset release
cpack --preset dev-zip
cpack --preset app-tgz
```

产物在 `build/release/`：

- `Greeter-1.0-Linux-Development.zip`：库、头文件、CMake 包配置
- `Greeter-1.0-Linux-Application.tar.gz`：`GreeterApp`，以及它依赖的 spdlog/fmt 动态库
- `Greeter-1.0-Linux-SupportingFiles.tar.gz`：`Documentation.pdf`

用开发包验证 `find_package`：

```
cmake --install build/release --prefix /tmp/greeter-prefix --component Development
cmake -S examples/consumer -B /tmp/consumer-build -DCMAKE_PREFIX_PATH=/tmp/greeter-prefix
cmake --build /tmp/consumer-build
/tmp/consumer-build/consume
```

本机如果装的是 Visual Studio 2022，用多配置预设：

```
cmake --preset windows-static-release
cmake --build --preset windows-static-release
ctest --preset windows-static-release
cpack --preset windows-static-dev-zip
cpack --preset windows-release-installer
```

GitHub 的 `windows-latest` 已经没有 Visual Studio 17 生成器。CI 在 MSVC 环境里用 Ninja 预设 `ci-windows-static-release`，工具链指向 `lukka/run-vcpkg` 提供的 `VCPKG_ROOT`，再执行 `cpack --preset ci-windows-release-installer`。

推送 `v*` 标签会触发 `.github/workflows/release.yml`。三个系统打包后，GitHub 会建一个同名的 Release：上面是这一版的说明，下面是 zip、tar.gz 和 msi。例如：

```
git tag v1.0.0
git push origin v1.0.0
```

## Windows 本机（MSVC + vcpkg 子模块）

```
git submodule update --init vendor/vcpkg
vendor\vcpkg\bootstrap-vcpkg.bat
```

`CMakePresets.json` 里的 Windows 预设把 `CMAKE_TOOLCHAIN_FILE` 指到 `vendor/vcpkg/scripts/buildsystems/vcpkg.cmake`。

`ctest --preset sanitize` 的 `PATH` 需要能找到 `clang_rt.asan_dynamic-x86_64.dll`。当前写的是本机 VS 目录，换机器时改 `CMakePresets.json` 里 sanitize 测试预设的 `PATH`。

```
cmake --preset windows-msvc-debug
cmake --build --preset windows-msvc-debug
ctest --preset windows-msvc-debug
```

格式化：

```
cmake --preset format
cmake --build --preset format
```

需要本机有 `clang-format`。
