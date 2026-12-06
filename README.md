## Requirements

- Windows with **Visual Studio 2022 or higher**, with the *Desktop development with C++* workload
- **Git**
- **CMake 3.25 or higher**
- **vcpkg** (one-time installation per computer, see below)

## Installing vcpkg (one-time per computer)

```
cd C:\
git clone https://github.com/microsoft/vcpkg.git
.\vcpkg\bootstrap-vcpkg.bat
setx VCPKG_ROOT "C:\vcpkg"  (or the path you want it to be)
```

After running these commands, close and reopen your terminal (or Visual Studio).

## Building

```
git clone https://github.com/dzfenam/MyEngine.git 
cd MyEngine
cmake --preset default
cmake --build --preset debug
```

The initial configuration takes a few minutes because vcpkg downloads and builds SDL3, Box2D, GLAD, and GLM.

## Running

```
cd build\XenonClone\Debug
.\XenonClone.exe
```

With Visual Studio: open the folder (*File → Open → Folder*) and press F5.
May need to regenerate the cache otherwise memory leaks may occur


## Memory Checking (AddressSanitizer)

```
cmake --preset asan
cmake --build --preset asan
cd build-asan\XenonClone\Debug
.\XenonClone.exe
```

