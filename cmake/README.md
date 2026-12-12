Usage of win32-gui wrapper in cmake projects
--------------------------------------------


Sample adding this to your Application:
(adopt win32-gui-wrapper to the path where you place this library in your tree.)

`find_package(win32-gui-wrapper)` pulls in `thRichEdit` (Scintilla) and `thStringGrid` (SimpleGrid). It finds those packages from `external/` when they are not already in the project. Finding them first is still valid:

```
find_package(simplegrid GLOBAL CONFIG REQUIRED NO_DEFAULT_PATH PATHS win32-gui-wrapper/external/simple_grid)
find_package(scintilla GLOBAL CONFIG REQUIRED NO_DEFAULT_PATH PATHS win32-gui-wrapper/external/)
find_package(win32-gui-wrapper CONFIG REQUIRED NO_DEFAULT_PATH PATHS win32-gui-wrapper/cmake)
```

Link the application with `win32-gui-wrapper`. Scintilla, SimpleGrid, and `UxTheme` follow as public dependencies.
