# Articulus - Software Engineer (C++) Assignment

**Candidate:** N Trinay

Three independently runnable programs in one Visual Studio solution (`Assignment.sln`), built on the supplied GLUT/OpenGL `Canvas` framework with no additional third-party libraries.

| Project | Task |
| --- | --- |
| `Problem1_CircleRasterization` | **Problem 1.** 20x20 grid of gray points; drag the mouse to draw a circle; the grid points that best represent it turn blue; the original circle (thick blue) and the inner and outer circles (thin red) are drawn; a new drag resets everything. |
| `Problem2_BestFitCircle` | **Problem 2.** 20x20 grid; click to select/deselect points; **G** draws the best-fit circle; **C** resets the grid. |
| `Extra_Credit` | **Extra credit.** Same as Problem 2, but **G** draws the best-fit ellipse. |

## Controls
| Program | Input |
| --- | --- |
| Problem 1 | Left button down = circle centre (exact, not snapped); drag = radius; release = rasterize. ESC quits. |
| Problem 2 | Left click toggles a point (blue = selected). **G** best-fit circle. **C** clear. ESC quits. |
| Extra credit | Left click toggles a point. **G** best-fit ellipse (needs 5+ points). **C** clear. ESC quits. |

Invalid input (too few or collinear points) prints a message to the console and draws nothing.

## Development environment
- Visual Studio 2013 project files (toolset v120, **Win32**). Newer Visual Studio versions can open the solution and retarget it.
- Dependencies: only the supplied GLUT files in `Vendor/` (`glut.h`, `glut32.lib`, `glut32.dll`). Use Win32, not x64.
- Developed and tested with g++ (C++11) and freeglut on Linux; sources also syntax-checked against the supplied Windows `glut.h` using MinGW-w64.

## Build and run (Visual Studio)
1. Open `Assignment.sln`, choose **Win32** and Debug or Release.
2. Right-click a project, **Set as Startup Project**, press **F5** (Build > Build Solution builds all three).
3. A post-build step copies `glut32.dll` next to each executable. Include paths are relative (`..\Common`, `..\Vendor`); there are no machine-specific paths.

## Build and run (macOS / Linux, optional)
```
# macOS (note: output names must not equal the folder names, which macOS treats as the same file)
mkdir -p shim && echo '#include <GLUT/glut.h>' > shim/glut.h
clang++ -std=c++11 -DGL_SILENCE_DEPRECATION -Ishim -ICommon -IProblem1_CircleRasterization Common/*.cpp Problem1_CircleRasterization/*.cpp -framework GLUT -framework OpenGL -o circle_raster
clang++ -std=c++11 -DGL_SILENCE_DEPRECATION -Ishim -ICommon -IProblem2_BestFitCircle Common/*.cpp Problem2_BestFitCircle/*.cpp -framework GLUT -framework OpenGL -o circle_fit
clang++ -std=c++11 -DGL_SILENCE_DEPRECATION -Ishim -ICommon -IExtra_Credit Common/*.cpp Extra_Credit/*.cpp -framework GLUT -framework OpenGL -o ellipse_fit
```
On Linux use `-lglut -lGLU -lGL` with a `glut.h` that includes `<GL/freeglut.h>`.
Algorithm tests: `g++ -std=c++11 -ICommon -IProblem1_CircleRasterization -IProblem2_BestFitCircle -IExtra_Credit Tests/AlgorithmTests.cpp Common/Grid.cpp Common/PointSet.cpp Problem1_CircleRasterization/CircleRasterizer.cpp Problem2_BestFitCircle/CircleFitter.cpp Extra_Credit/EllipseFitter.cpp && ./a.out`

## Code structure
| File | Responsibility |
| --- | --- |
| `Common/Canvas.*` | Supplied framework, extended: `onMouseMotion` + `glutMotionFunc` (drag), `drawCircle` with sub-pixel centre/radius and line width, new `drawEllipse` |
| `Common/Grid.*` | 400 selection flags (logical grid) |
| `Common/GridCanvas.*` | Grid drawing, grid <-> canvas coordinate mapping, ESC |
| `Common/Geometry.h`, `PointSet.*`, `LinearSystem.h` | Vector type and distance; point normalization and collinearity test; 3x3 Gaussian elimination with partial pivoting |
| `Problem1_.../CircleRasterizer.*`, `MyCanvas.*` | Rasterization algorithm; mouse interaction and rendering |
| `Problem2_.../CircleFitter.*`, `MyCanvas.*` | Circle fitting; selection, keyboard and rendering |
| `Extra_Credit/EllipseFitter.*`, `MyCanvas.*` | Ellipse fitting; selection, keyboard and rendering |

Fitting and rasterization code never calls OpenGL; `MyCanvas` passes their results to the drawing helpers.

## Algorithms (summary; details in `Documentation/Algorithm_Explanation.pdf`)
- **Rasterization:** for each grid column (then row) within r/sqrt(2) of the centre, pick the grid point nearest to where the circle crosses that line. Gap-free, O(r). Inner/outer radius = min/max distance from the original centre to the selected points.
- **Circle fit:** algebraic least squares (3x3 normal equations, Gaussian elimination with partial pivoting) on centred, scaled points, refined by a few Levenberg-Marquardt steps on the true radial error. Rejects <3, repeated, collinear points and non-finite results.
- **Ellipse fit:** direct least squares with the ellipse constraint 4ac - b^2 = 1 (Halir-Flusser formulation); centre, semi-axes and rotation recovered from the conic.

## Documentation and tests
- `Documentation/Algorithm_Explanation.pdf` - algorithm write-up
- `Documentation/Testing_Report.pdf` - test table with screenshots
- `Documentation/Unit_Test_Output.txt` - output of `Tests/AlgorithmTests.cpp`
- `Documentation/Screenshots/` - screenshots of every feature

## Known limitations
- The inner/outer circle definition (min/max distance of the selected points) is my interpretation of the brief.
- An ellipse fitted to very poorly distributed points (e.g. a short arc) is valid but poorly determined, as with any least-squares ellipse fit.
- The fitted circle is cleared when the selection changes, so it always matches the selected points; press G again to refit.
