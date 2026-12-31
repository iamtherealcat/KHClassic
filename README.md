# KHClassic

![KHClassic showcase](docs/preview.jpg)

Navigate a compact vertical menu with a live monochrome shader, a brush-lettered header and a moving selection bar. The panel resizes as you switch between short and long lists.

| Navigation | Tuning | Azure | Ember |
| --- | --- | --- | --- |
| ![Navigation](docs/navigation.jpg) | ![Tuning](docs/tuning.jpg) | ![Azure](docs/azure.jpg) | ![Ember](docs/ember.jpg) |

## Try it

- Press **Q** or **E** to switch tabs. Use the arrow keys to select a row and change a value. **Enter** or **Space** activates the selected row.
- Open **Options → Appearance & Themes** to switch between Monochrome, Azure, Lilac and Ember. **F2** toggles the particle scene and camera.
- Use **Backspace** or right-click to go back. You can also scroll with the wheel, click rows and drag the header.

Press **F3** to start the guided tour. Press **F3** again or **Esc** to return to your session. Use **Ctrl + mouse wheel** to zoom, **F11** to reset the zoom and **Alt + F4** to exit.

This is a standalone interface. All actions and data are simulated locally. The backdrop and camera moves in the screenshots are part of the showcase.

## Build on Windows

1. Install Visual Studio 2026 with **Desktop development with C++**, the v145 toolset and a Windows SDK.
2. Open [KHClassic.sln](KHClassic.sln), select **Release | x64** and build.
3. Run `bin/Release/KHClassic.exe`. Dear ImGui and the Win32 and DirectX 11 backends are included. The resource compiler embeds the [UI assets](framework/data/assets.rc) into the executable.

From the repository root, `.\build.ps1 -Test` builds the solution and runs four offline checks covering rendering, input, the window and the guided tour.

## Source layout

The [interface](framework/gui.cpp) and [widgets](framework/widgets) are separate from the [Windows host](framework/main.cpp). The [Visual Studio project](framework/KHClassic.vcxproj) groups [headers](framework/headers), [rendering helpers](framework/helpers), [settings](framework/settings), [resources](framework/data) and [tests](framework/tests). Edit [Project.props](framework/settings/Project.props) to change build paths.

## Design and licenses

[Design reference](https://www.youtube.com/watch?v=UCcR8hQNF04) · [Code Engine](https://discord.gg/f2JN3Uxuhp) · [Third-party notices](LICENSES.md)
