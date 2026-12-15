cmake_minimum_required(VERSION 3.25)	# 满足预设要求的最低cmake版本 

set(ASSET_FILES
  logo.png
  config.json
)

# vcpkg 工具链：CI 由 lukka/run-vcpkg 设置 VCPKG_ROOT；本机 Windows 使用
# vendor 子模块。两者都不存在时走系统已安装的 spdlog / GTest / benchmark，
# 这样 Linux 上也能直接执行 cmake --preset release。
if(NOT CMAKE_TOOLCHAIN_FILE)
  if(DEFINED ENV{VCPKG_ROOT} AND EXISTS "$ENV{VCPKG_ROOT}/scripts/buildsystems/vcpkg.cmake")
    set(
      CMAKE_TOOLCHAIN_FILE "$ENV{VCPKG_ROOT}/scripts/buildsystems/vcpkg.cmake"
      CACHE STRING "The toolchain file"
    )
  elseif(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/vendor/vcpkg/scripts/buildsystems/vcpkg.cmake")
    set(
      CMAKE_TOOLCHAIN_FILE "${CMAKE_CURRENT_SOURCE_DIR}/vendor/vcpkg/scripts/buildsystems/vcpkg.cmake"
      CACHE STRING "The toolchain file"
    )
  endif()
endif()
if(CMAKE_TOOLCHAIN_FILE)
  message(STATUS "CMAKE_TOOLCHAIN_FILE  VALUE 用来告诉cmake去哪里找vcpkg: ${CMAKE_TOOLCHAIN_FILE}")
else()
  message(STATUS "未设置 CMAKE_TOOLCHAIN_FILE，使用系统已安装的 spdlog / GTest / benchmark")
endif()

set(ASSET_DEST "${CMAKE_BINARY_DIR}/assets")
# Ensure the destination directory exists
file(MAKE_DIRECTORY ${ASSET_DEST})

foreach(asset IN LISTS ASSET_FILES)
  # Build the full path to the current asset file 
  set(src_path "${CMAKE_CURRENT_SOURCE_DIR}/assets/${asset}")
  # Copy the source file to the destination directory.
  file(COPY ${src_path} DESTINATION ${ASSET_DEST})
  message(STATUS "Copied ${src_path} to asset directory")
endforeach()


# Name the overall project  替换CPACK_PACKAGE_NAME 、CPACK_PACKAGE_VERSION变量
project(
  Greeter VERSION "1.0"
  HOMEPAGE_URL "https://github.com/hoyeziyu/BuildPipeline"
)

include(cmake/Sanitize.cmake)
include(cmake/Format.cmake)

# Bring in our components   add_subdirectory命令形成构建树build-tree依赖
add_subdirectory(greeter) # The library 
add_subdirectory(app)     # The executable

enable_testing() 
add_subdirectory(tests)
add_subdirectory(benchmarks)

# Passing targets we want to format as arguments 这里的顺序很重要
add_clang_format(GreeterLib GreeterApp GreeterAppLogic)


set(CPACK_ARCHIVE_COMPONENT_INSTALL ON)
# 同一产品每次打包都使用这个 GUID，Windows 才能把新的 MSI 识别为升级而不是另一款软件。
# 这是本仓库自己生成的，不要沿用课程页面上的示例值。
set(CPACK_WIX_UPGRADE_GUID "3b58e699-2ff3-48f5-8d10-fb3d7805f8c9")
set(CPACK_WIX_LICENSE_RTF "${CMAKE_SOURCE_DIR}/license.rtf")
# install 命令将我们build构建目录中杂乱无章的内容复制到一个干净的“安装树”install-tree中；
# CPack 基于此方法进行扩展。它会自动运行此安装install 步骤，然后将安装树的内容打包成一个单一的归档或安装文件
include(CPack)  # CPack生成包的元数据

cpack_add_component(Development
  DISPLAY_NAME "The Greeter Library"
  DESCRIPTION "Compiled Library, Header, and CMake Files"
)

cpack_add_component(Application
  DISPLAY_NAME "The Greeter Application"
  DESCRIPTION "An application that says hello to the user"
  REQUIRED
)

install(FILES
  "${CMAKE_SOURCE_DIR}/Documentation.pdf"
  DESTINATION "docs"
  COMPONENT Documentation
)

cpack_add_component_group(SupportingFiles
  DISPLAY_NAME "Supporting Files"
  DESCRIPTION "Additional optional content"
  EXPANDED
)

cpack_add_component(Documentation
  DISPLAY_NAME "Greeter Documentation"
  DESCRIPTION "A PDF file explaining how to use the application"
  GROUP SupportingFiles
)