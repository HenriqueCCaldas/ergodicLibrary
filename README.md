# Ergodic Theory Library — C++

A computational library for numerically investigating ergodic properties of discrete multidimensional dynamical maps.

## Structure
```
ergodicLibrary/
├── CMakeLists.txt
├── include/
│   ├── mapTemplate.h             # Abstract base class Map<dim>, aliases Map1D and Map2D, and the `real` type
│   ├── classicMaps1D.h           # 1D maps: Doubling, Logistic, Gauss Iterated
│   ├── classicMaps2D.h           # 2D maps: Hénon, Rulkov
│   └── ergodicAnalyzerTemplate.h # Analyzer<dim> and the multidimensional Histogram<dim>
├── src/
│   ├── mapTemplate.cpp           # Map<dim>::orbit() and Map<dim>::hashKey()
│   ├── classicMaps1D.cpp         # Logistic map constructor, CSV output for 1D
│   ├── classicMaps2D.cpp         # Hénon and Rulkov implementations, trajectory CSV output
│   └── ergodicAnalyzerTemplate.cpp # Birkhoff, Lyapunov, trajectory divergence, invariant measure
├── scripts/
│   ├── plot.py                   # Ergodic plots: Birkhoff, invariant measure, Lyapunov, divergence
│   ├── plot_trajectory.py        # Phase space and coordinates over time
│   └── animate_phase_space.py    # Animation of the doubling map for 150 points
├── data/                         # CSV files and plots, generated at runtime, not tracked by git
├── main1D.cpp                    # Demo of the 1D maps (executable: ergodic)
└── main2D.cpp                    # Demo of the Rulkov map (executable: ergodic2D)
```

## Dependencies

- C++17 compiler, CMake ≥ 3.16
- **[Boost.Multiprecision](https://www.boost.org/doc/libs/release/libs/multiprecision/)**: provides
the `real` type (`cpp_bin_float_100`) used in the library instead of `double`.
Fetched automatically via CMake `FetchContent`, together with Boost.Config.
- Python 3 with `matplotlib`, `pandas` and `numpy`, only for the plots.

## Build

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build
```

## Run

Running requires that a build already exists. There is one executable per dimension:

```bash
./build/ergodic     # 1D maps: Doubling, Logistic, Gauss Iterated
./build/ergodic2D   # 2D map: Rulkov
```

Each map writes its CSV files to its own folder, `data/<map name and parameters>/`, e.g. `data/logisticMap4.00/`.

### Plots

The CMake targets expect a virtual environment in `.venv`, at the root of the project:

```bash
python3 -m venv .venv
source .venv/bin/activate
pip install matplotlib pandas numpy
```

To run the 1D simulation and generate all the plots:
```bash
cmake --build build --target run_and_plot_ergodic
```

To plot the 2D trajectory, run `ergodic2D` first, since it is the one that writes `trajectory.csv`:
```bash
./build/ergodic2D
python3 scripts/plot_trajectory.py
```

To generate the animation of the doubling map (it must be run from `scripts/`):
```bash
cd scripts
python3 animate_phase_space.py
```

## Clean 
To clean the build:
```bash
rm -rf build
```

and the data:
```bash
rm -rf data
```

## Modules

All modules are methods of `Analyzer<dim>`, with the aliases `Analyzer1D` and `Analyzer2D`.

| Module | Method | What it computes |
|---|---|---|
| Birkhoff average | `birkhoffAverage` | (1/N) Σ f(Tⁿx₀) |
| Invariant measure | `invariantMeasure` | Joint histogram of orbit visits over the box [xmin, xmax], nested once per dimension |
| Lyapunov spectrum | `lyapunovExponent` | One exponent per dimension, by the Benettin/QR method. In 1D it reduces to (1/N) Σ log\|DT(xₙ)\| |

## Vector Modules

| Module | Method | What it computes |
|---|---|---|
| Birkhoff convergence | `birkhoffConvergence` | Running Birkhoff average at each of the N iterations |
| Lyapunov convergence | `lyapunovExponentConvergence` | Running Lyapunov spectrum at each of the N iterations |
| Trajectory divergence | `trajectoryDivergence` | log‖xₙ-yₙ‖ for two orbits starting at x₀ and x₀+δ |

## Available Maps

| 1D Maps | 2D Maps |
|---| --- |
| Doubling Map | Henón Map |
| Gauss Iterated | Rulkov Map |
| Logistic Map | |

*More maps to be added.*

## C++ Design

- `Map<dim>` and `Analyzer<dim>` are templates on the dimension of the phase space, explicitly instantiated for `dim` = 1 and 2
- Polymorphic `Map<dim>` hierarchy via abstract base class and virtual functions (`iterate`, `jacobian`, `name`, `xmin`, `xmax`)
- Points are `std::array<real, dim>` and Jacobians are `dim` × `dim` arrays
- `Histogram<dim>` is defined recursively: `hist[a]` in 1D, `hist[a][b]` in 2D
- `unique_ptr` for map ownership in the 1D demo; `Analyzer<dim>` borrows via `const Map<dim>&`
- `std::filesystem` for automatic CSV output directory creation
- CMake custom targets for integrated Python plotting

## Numerical considerations


### Floating point 

- For chaotic maps like the Doubling map, floating point introduces 
a fundamental limitation regardless of precision. Since `x0 = 0.2` cannot be represented exactly in 
binary, the stored value carries a small error `ε`. The Doubling map multiplies by 2 at each step, 
so this error grows as `2^n*ε` - exactly the rate predicted by the Lyapunov exponent `λ = ln 2 ≈ 0.693`. 
- With `double` (16 digits), the error dominates after ~50 iterations and the orbit collapses to 0; 
- With `cpp_bin_float_100` (storing 100 digits), this instead happens around n ≈ 100 · log₂(10) ≈ 330 iterations.
`main1D.cpp` runs `N = 500`, so the end of the doubling map orbit is past the precision window: it collapses to 0 at n = 336,
which affects its Birkhoff average and invariant measure. Use `N = 300` to stay inside the window.

### Arbitrary precision (Boost.Multiprecision)

- All maps and variables use `real = boost::multiprecision::cpp_bin_float_100` (100 digits) instead 
of `double` (16 digit).
- **Always construct `real` values from a string literal**, e.g. `real x0("0.2")`, never `real x0 = 0.2`.
 This way the value is parsed directly at the precision of `real`.


## Note on AI usage
The plotting files were generated with assistance from Claude to better represent the data generated.
This README file was also written with assistance from Claude. The rest of the code was manually designed as exercise,
Claude was punctually used to help debugging the software.
