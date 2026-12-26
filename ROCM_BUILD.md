# Building for ROCm

## Introduction

Unfortunately, building the ROCm libraries is a bit more complex and requires a few extra steps.
This document serves as a guide to help you build the ROCm libraries, but you will have to make
adjustments to the commands you run, based on your specific environment and requirements.

This document only provides instructions for building the ROCm libraries for Windows targets.

Also make sure you have enough time, because the build process for the ROCm libraries is
not exactly fast.

## Prerequisites

Before you begin, make sure you have the following prerequisites:
- Git
- VS2022 Build Tools
- [Miniconda](https://docs.conda.io/projects/conda/en/latest/index.html#install)
  - You can also use Anaconda, but Miniconda will suffice
- [w64devkit](https://github.com/skeeto/w64devkit)
- [ROCm SDK for your architecture](https://stable.repo.amd.com/rocm/core/tarball/)
  - If you have an RX 9000 series card, you want a `dist-windows-gfx120X-all` package
  - You can try building a multi-arch library, but I advise against it unless you want to distribute it because it takes a long time to build
- [Latest AMD HIP SDK for Windows](https://www.amd.com/en/developer/resources/rocm-hub/hip-sdk.html)

## Preparation

1. Install Git
2. Install Miniconda
3. Install AMD HIP SDK to its default location
4. Unpack w64devkit
   - Prefer unpacking it to a folder with a short path
5. Unpack ROCm SDK tarball
   - Prefer unpacking it to a folder with a short path
6. Start Anaconda prompt and create a new environment with Python 3.10 called "koboldbuild"
   - `conda create -n koboldbuild python=3.10`
   - You can use a different name if you want
7. Activate the new environment
   - `conda activate koboldbuild`
8. Navigate to the root folder of the repository
9. Install Python requirements
   - `pip install -r requirements.txt`
   - `pip install cmake ninja pyinstaller==6.4.0`
10. Close Anaconda prompt
11. Start w64devkit instead
12. Navigate to the root folder of the repository
13. Create a "build" folder if it doesn't exist yet
    - `mkdir build`
14. Export ROCm-related environment variables
    - I use my base paths as examples; you need to fill in your own
    - Due to the shell used by w64devkit, you need to use forward slashes on Windows in it
    - `export _ROCM_BASE_PATH="C:/Dev/TheRock" &&
    export _ROCM_BIN_BASE_PATH="$_ROCM_BASE_PATH/lib/llvm/bin" &&
    export _KOBOLD_BASE_PATH="$HOME/.conda/envs/koboldbuild" &&
    export _MSVC_BASE_PATH="C:/Program Files/Microsoft Visual Studio/2022/Community/VC/Tools/MSVC/14.44.35207" &&
    export _HIP_SDK_BASE_PATH="C:/Program Files/AMD/ROCm/7.2" &&
    export _LLVM_BIN_PATH="C:/Program Files/LLVM/bin" &&
    export HIP_DEVICE_LIB_PATH="$_ROCM_BASE_PATH/lib/llvm/amdgcn/bitcode" &&
    export HIP_PATH="$_ROCM_BASE_PATH" &&
    export HIP_PLATFORM="amd" &&
    export CC="$_ROCM_BIN_BASE_PATH/clang.exe" &&
    export CXX="$_ROCM_BIN_BASE_PATH/clang++.exe" &&
    export ROCM_CC="$_ROCM_BIN_BASE_PATH/clang.exe" &&
    export ROCM_CXX="$_ROCM_BIN_BASE_PATH/clang++.exe" &&
    export LLVM_CC="$_LLVM_BIN_PATH/clang.exe" &&
    export LLVM_CXX="$_LLVM_BIN_PATH/clang++.exe" &&
    export RC="$_HIP_SDK_BASE_PATH/bin/llvm-rc.exe" &&
    export CMAKE_PREFIX_PATH="$_ROCM_BASE_PATH"`
    - And finally, if you have all the others correct...
    - `export PATH="C:/Dev/w64devkit/bin;$_KOBOLD_BASE_PATH;$_KOBOLD_BASE_PATH/Scripts;$_KOBOLD_BASE_PATH/Library/bin;$_MSVC_BASE_PATH/bin/Hostx64/x64;$_LLVM_BIN_PATH;$PATH"`
15. Navigate to "build" folder in root folder of repository
    - `cd build`
16. Run the CMake configuration command with your desired GPU targets
    - If you want to build for RX 9000 series, that would be "gfx1201":
      - `cmake .. -G "Ninja" -DCMAKE_BUILD_TYPE=Release -DLLAMA_HIPBLAS=ON -DHIP_PLATFORM=amd -DAMDGPU_TARGETS="gfx1201" -DLLAMA_BUILD_TESTS=OFF -DCMAKE_HIP_FLAGS="--rocm-device-lib-path=$HIP_DEVICE_LIB_PATH"`
    - If you want to build for all available GPU targets (the config will be quick, but the build will take long):
      - `cmake .. -G "Ninja" -DCMAKE_BUILD_TYPE=Release -DLLAMA_HIPBLAS=ON -DHIP_PLATFORM=amd -DAMDGPU_TARGETS="gfx1010;gfx1011;gfx1012;gfx1030;gfx1031;gfx1032;gfx1033;gfx1034;gfx1035;gfx1036;gfx1100;gfx1101;gfx1102;gfx1103;gfx1200;gfx1201" -DLLAMA_BUILD_TESTS=OFF -DCMAKE_HIP_FLAGS="--rocm-device-lib-path=$HIP_DEVICE_LIB_PATH"`
17. Build the library
    - `cmake --build . --config Release`
    - You can limit the amount of threads used by specifying the parameter -j with a number, e.g. to use 16 threads:
        - `cmake --build . --config Release -j 16`
18. After a successful build, navigate to the root repo folder and generate the current version file
    - `./kcpp_src/packaging/create_ver_file.bat`
19. Generate the launcher binary
    -  `PyInstaller  --onedir --noconfirm --clean --console --runtime-hook "./tools/kcpplauncherhook.py" --icon "./niko.ico" --version-file "./kcpp_src/packaging/version.txt" "./koboldcpp.py" -n "koboldcpp-launcher"`
20. Prepare KoboldCPP files not included in repository (you can grab them from the matching extracted KoboldCPP release)
    - vulkan-1.dll
    - koboldcpp_default.dll
    - koboldcpp_failsafe.dll
    - koboldcpp_noavx2.dll
    - koboldcpp_vulkan_noavx2.dll
    - koboldcpp_vulkan.dll
    - koboldcpp_vulkan_shaders.dll
    - koboldcpp_vulkan_noext_shaders.dll
21. Prepare AMD ROCm libraries needed for the package, these are part of the downloaded SDK
    - Copy the folders `hipblaslt` and `rocblas` from `[ROCm SDK]/bin` to a subdirectory called `amd_files` in the project folder
    - Copy the following DLLs from the same ROCm SDK folder to `amd_files`:
        - amd_comgr.dll
        - amdhip64_7.dll
        - hipblas.dll
        - libhipblaslt.dll
        - rocblas.dll
        - rocsolver.dll
22. Generate the full package
    `PyInstaller --noconfirm --onefile --clean --console --collect-all customtkinter --collect-all jinja2 --collect-all psutil --icon "./niko.ico" --add-data "./dist/koboldcpp-launcher/koboldcpp-launcher.exe;." --add-data "./kcpp_src/bin/simplecpuinfo.exe;." --add-data "./kcpp_src/bin/aria2c-win.exe;." --add-data "./kcpp_adapters;./kcpp_adapters" --add-data "./koboldcpp.py;." --add-data "./kcpp_src/json_to_gbnf.py;." --add-data "./LICENSE.md;." --add-data "./src/LLAMACPP_LICENSE;." --add-data "./embd_res;./embd_res" --add-data "./koboldcpp_default.dll;." --add-data "./koboldcpp_failsafe.dll;." --add-data "./koboldcpp_noavx2.dll;." --add-data "./koboldcpp_vulkan_noavx2.dll;." --add-data "./koboldcpp_vulkan.dll;." --add-data "./koboldcpp_vulkan_noext_shaders.dll;." --add-data "./koboldcpp_vulkan_shaders.dll;." --version-file "./kcpp_src/packaging/version.txt" --add-data "./simpleclinfo.exe;." --add-data "./OpenCL.dll;." --add-data "./vulkan-1.dll;." --add-data "./koboldcpp_hipblas.dll;." --add-data "./amd_files/hipblas.dll;." --add-data "./amd_files/rocblas.dll;." --add-data "./amd_files/rocblas;./rocblas" --add-data "./amd_files/hipblaslt;./hipblaslt" --add-data "./amd_files/libhipblaslt.dll;." --add-data "./amd_files/rocsolver.dll;." --add-data "./amd_files/amd_comgr.dll;." --add-data "./amd_files/amdhip64_7.dll;." --add-data "C:/Windows/System32/msvcp140.dll;." --add-data "C:/Windows/System32/vcruntime140_1.dll;." "./koboldcpp.py" -n "koboldcpp_rocm_full.exe"`