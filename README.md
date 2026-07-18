# AutoCadAddon

A minimal C++ ObjectARX add-on for AutoCAD 2025 with a single command:

- **CIRCLE3P** — pick 3 points in the drawing and it creates a circle passing through all three.

## Requirements

- AutoCAD 2025
- ObjectARX 2025 SDK (headers + import libs)
- Visual Studio 2022 (17.8+) with the "Desktop development with C++" workload

## SDK setup

The ObjectARX SDK is not part of this repo (it's Autodesk's, not redistributable). Download it from the
[Autodesk Developer Center](https://aps.autodesk.com/developer/overview/objectarx-autocad-sdk) and extract it
somewhere on disk, e.g. `C:\ObjectARX\2025`.

The project locates the SDK via a single MSBuild property in `AutoCadAddon/AutoCadAddon.vcxproj`:

```xml
<ObjectArxSdkDir>C:\ObjectARX\2025\CDROM1</ObjectArxSdkDir>
```

Update this path if your SDK lives elsewhere. Everything else (`IncludePath`, `LibraryPath`) is derived from it.

## Building

Open `AutoCadAddon.sln` in Visual Studio and build `Debug|x64` or `Release|x64`. There's no 32-bit
configuration — ObjectARX has been 64-bit only for years. The build produces `AutoCadAddon.arx` under
`x64\Debug` or `x64\Release`.

## Running it in AutoCAD

1. Start AutoCAD 2025 — either launch it directly, or hit **F5** in Visual Studio, which launches
   `acad.exe` under the debugger (the project's debug settings already point at it).
2. In AutoCAD, run **`APPLOAD`**, browse to the built `AutoCadAddon.arx`, and click **Load**.
   (Not `NETLOAD` — that's for .NET assemblies. `APPLOAD` is for native ARX modules.)
3. Run **`CIRCLE3P`** and pick 3 points. A circle through those points is added to the current space.

While the `.arx` is loaded in a running AutoCAD session, the file is locked — unload it via `APPLOAD`
(or close AutoCAD) before rebuilding, or the linker will fail to overwrite it.

## Project layout

```
AutoCadAddon.sln
AutoCadAddon/
  AutoCadAddon.vcxproj       - project settings, SDK paths, linked libs
  acrxEntryPoint.cpp         - module entry point + CIRCLE3P command registration
  Circle3PCommand.h/.cpp     - command implementation (point picking, circle creation)
```
