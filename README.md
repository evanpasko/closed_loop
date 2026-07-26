# closed_loop

Practice control theory in C++ with shared sims/controllers and separate experiments.

## Layout

```text
closed_loop/
├── CMakeLists.txt
├── cmake/                 # shared CMake helpers (optional)
├── libs/
│   ├── core/              # shared types, time, logging, …
│   │   ├── include/closed_loop/core/
│   │   └── src/
│   ├── sim/               # physics / robot simulation
│   │   ├── include/closed_loop/sim/
│   │   ├── src/
│   │   └── assets/        # shared MJCF / URDF / meshes
│   └── control/           # reusable controllers
│       ├── include/closed_loop/control/
│       └── src/
├── projects/              # runnable experiments
│   ├── cartpole_balance/
│   ├── quadruped_walk/
│   └── arm_tracking/
├── tests/
│   ├── control/
│   └── sim/
├── third_party/           # external deps
├── tools/                 # scripts
└── docs/
```

Suggested dependency direction: `projects` / `tests` → `control` / `sim` → `core`.

## Build

```bash
# configure
cmake -S . -B build

# compile
cmake --build build

# run tests (once you register them with CTest)
ctest --test-dir build --output-on-failure
```

Useful variants:

```bash
# debug build
cmake -S . -B build -DCMAKE_BUILD_TYPE=Debug
cmake --build build

# skip projects or tests
cmake -S . -B build -DCLOSED_LOOP_BUILD_PROJECTS=OFF
cmake -S . -B build -DCLOSED_LOOP_BUILD_TESTS=OFF

# rebuild from scratch
rm -rf build && cmake -S . -B build && cmake --build build
```

## Wiring things in

1. Add sources under the matching `libs/*/src` or `include` tree.
2. Add a `CMakeLists.txt` in that library/project/tests folder.
3. Uncomment the matching `add_subdirectory(...)` in the root `CMakeLists.txt`.
4. Reconfigure and build.

Example once a project exists:

```bash
./build/projects/cartpole_balance/cartpole_balance
```
