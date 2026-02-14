# Interstellar Intelligence — Solutions (C++ & Python)

## Overview
This repository contains working solutions and tooling for the Interstellar Intelligence challenge in **both C++ and Python**. It includes:
- a C++ implementation and build system (`cpp/`)
- a Python implementation and test harness (`py/`)

Use the `intstl.ps1` helper scripts (one in `cpp/`, one in `py/`) to set up, build, test and create submissions.

---

## Contents
- `cpp/` — C++ solution, CMake presets, vcpkg manifest and build scripts
- `py/` — Python solution, tests and management script
- `cpp/.internal/` and `py/.internal/` — per-language runtime data, engine binaries, and scenario files (not shared)

---

## Prerequisites (Windows)
Before building or running tests, install these tools:

- Git (latest)
- PowerShell 7+ (pwsh) — recommended to set as your default Windows Terminal profile
- Python 3.8+ (for the Python agent and test tooling)
- Visual Studio Build Tools (MSVC) 2022 or later
- LLVM (clang-cl) — optional but supported by CMake presets
- CMake (latest stable)
- Ninja (recommended generator)

Notes:
- vcpkg is included as a git submodule; the project CMake configuration will use it to install required C++ packages.
- All provided scripts assume PowerShell; run them from a PowerShell 7 shell when possible.

---

## Clone & initialize
Recommended (single step):

```bash
git clone --recurse-submodules <repo-url>
```

If you already cloned without submodules:

```bash
git submodule update --init --recursive
```

---

## C++: build & run
1. Open PowerShell (pwsh) and switch to the `cpp/` directory:

```powershell
cd cpp
.\intstl.ps1 setup
```

2. Build and run tests / scenarios (examples):

- Build and test the agent for a scenario:
  ```powershell
  .\intstl.ps1 test agent scenario_4
  ```

- Run encodings or puzzle tests:
  ```powershell
  .\intstl.ps1 test encodings
  .\intstl.ps1 test puzzle
  ```

The C++ script will bootstrap `vcpkg`, install required packages and use CMake presets (Ninja or MSVC) to configure and build.

---

## Python: setup & run
1. Switch to `py/` and run setup (installs pip deps and extracts navigation files):

```powershell
cd py
.\intstl.ps1 setup
```

2. Run tests or run an agent against a scenario:

```powershell
.\intstl.ps1 test encodings
.\intstl.ps1 test puzzle
.\intstl.ps1 test agent <scenario_name>
```

The Python `intstl.ps1` will call `pip install -r requirements.txt` and extract the runtime data needed by the agent.

---

## Submission (NOT PROVIDED)
Submission tooling (snappy snapshot, `.rt` runtime directories) is not included in this checkout. The `submit` commands present in the helper scripts are historical/placeholders and will fail here — do not use them. If you require official submission capabilities, obtain the release that includes the submission tools or contact the project maintainer for guidance.

---

## Troubleshooting
- Agent/engine communication uses `127.0.0.1:54321`. If you see connection refused, confirm the agent server started and that nothing else is listening on that port.
- If CMake configuration fails, verify Visual Studio toolchain or Ninja and that `vcpkg` packages were installed during `setup`.
- Use `git submodule update --init --recursive` if build scripts can't find `vendors/vcpkg`.
- Run scripts from PowerShell 7 (`pwsh`) when possible; Windows PowerShell (5.1) may behave differently.

---

## Developer notes
- C++ builds use CMake presets in `cpp/.internal/CMakePresets.json`.
- Python agent code lives in `py/navigation/` and can be run independently or used by the engine via the remote agent protocol.

---

## License
See `LICENSE` for license details.

