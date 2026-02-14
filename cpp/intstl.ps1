#!/usr/bin/env pwsh
# Interstellar Intelligence Project Management Script

param(
    [Parameter(Position = 0)]
    [string]$Command,
    
    [Parameter(Position = 1)]
    [string]$SubCommand,
    
    [Parameter(Position = 2)]
    [string]$Argument
)

$ErrorActionPreference = "Stop"
$InternalDir = Join-Path $PSScriptRoot ".internal"
$ScenariosDir = Join-Path $InternalDir "scenarios"
$VcpkgDir = Join-Path $PSScriptRoot "vendors\vcpkg"

function Show-Usage {
    Write-Host @"
Interstellar Intelligence - Project Management Tool

Usage:
    intstl setup                  # Initialize submodules, bootstrap vcpkg, extract nav files
    intstl test agent <scenario>  # Configure, build, and test agent with scenario
    intstl test encodings         # Configure, build, and run encodings target
    intstl test puzzle            # Configure, build, and run puzzle target
    intstl submit navigation      # Submit navigation phase (snapshot nav, extract puzzle)
    intstl submit puzzle          # Submit puzzle phase (snapshot puzzle)

Note: Dependencies are installed automatically via vcpkg manifest during CMake configuration.

Available scenarios:
"@
    
    if (Test-Path $ScenariosDir) {
        Get-ChildItem -Path $ScenariosDir -Directory | ForEach-Object {
            Write-Host "    - $($_.Name)"
        }
    }
}

function Invoke-Setup {
    Write-Host "Setting up project..." -ForegroundColor Cyan
    
    # Initialize submodules
    Write-Host "`n[1/3] Initializing submodules..." -ForegroundColor Yellow
    Push-Location $PSScriptRoot
    try {
        git submodule update --init --recursive
        if ($LASTEXITCODE -ne 0) {
            Write-Error "Failed to initialize submodules"
            exit 1
        }
        Write-Host "✓ Submodules initialized" -ForegroundColor Green
    } finally {
        Pop-Location
    }
    
    # Bootstrap vcpkg
    Write-Host "`n[2/3] Bootstrapping vcpkg..." -ForegroundColor Yellow
    $VcpkgExe = Join-Path $VcpkgDir "vcpkg.exe"
    if (-not (Test-Path $VcpkgExe)) {
        Push-Location $VcpkgDir
        try {
            if ($IsWindows -or $env:OS -eq "Windows_NT") {
                .\bootstrap-vcpkg.bat
            } else {
                .\bootstrap-vcpkg.sh
            }
            
            if ($LASTEXITCODE -ne 0) {
                Write-Error "Failed to bootstrap vcpkg"
                exit 1
            }
            Write-Host "✓ vcpkg bootstrapped" -ForegroundColor Green
        } finally {
            Pop-Location
        }
    } else {
        Write-Host "✓ vcpkg already bootstrapped" -ForegroundColor Green
    }
    
    # Install vcpkg packages
    Write-Host "`n[3/4] Installing vcpkg packages..." -ForegroundColor Yellow
    Push-Location $InternalDir
    try {
        & $VcpkgExe install
        if ($LASTEXITCODE -ne 0) {
            Write-Error "Failed to install vcpkg packages"
            exit 1
        }
        Write-Host "✓ vcpkg packages installed" -ForegroundColor Green
    } finally {
        Pop-Location
    }
    
    # Extract navigation files
    Write-Host "`n[4/4] Extracting navigation files..." -ForegroundColor Yellow
    $RtDir = Join-Path $PSScriptRoot ".internal\.rt"
    $NavDir = Join-Path $PSScriptRoot "navigation"
    $SnappyExe = Join-Path $PSScriptRoot ".internal\snappy.exe"
    
    & $SnappyExe -x nav cpp "$RtDir" "$NavDir"
    
    if ($LASTEXITCODE -ne 0) {
        Write-Error "Failed to extract navigation files"
        exit 1
    }
    
    Write-Host "`n✓ Setup complete!" -ForegroundColor Green
}

function Invoke-TestAgent {
    param([string]$Scenario)
    
    if ([string]::IsNullOrWhiteSpace($Scenario)) {
        Write-Error "Scenario name is required. Usage: intstl test agent <scenario>"
        Show-Usage
        exit 1
    }
    
    $ScenarioPath = Join-Path $ScenariosDir $Scenario
    if (-not (Test-Path $ScenarioPath)) {
        Write-Error "Scenario '$Scenario' not found in $ScenariosDir"
        Write-Host "`nAvailable scenarios:" -ForegroundColor Yellow
        Get-ChildItem -Path $ScenariosDir -Directory | ForEach-Object {
            Write-Host "    - $($_.Name)"
        }
        exit 1
    }
    
    Write-Host "Configuring and building agent for scenario: $Scenario" -ForegroundColor Cyan
    
    Push-Location $InternalDir
    try {
        # Configure
        Write-Host "Configuring..." -ForegroundColor Yellow
        cmake --preset default
        
        if ($LASTEXITCODE -ne 0) {
            Write-Error "Configuration failed"
            exit 1
        }
        
        # Build
        Write-Host "Building agent..." -ForegroundColor Yellow
        cmake --build build --target agent
        
        if ($LASTEXITCODE -ne 0) {
            Write-Error "Build failed"
            exit 1
        }
        
        Write-Host "✓ Agent built successfully" -ForegroundColor Green
        
        # Copy required DLLs
        Copy-VcpkgDlls
        
        # Run agent and engine
        $AgentExe = Join-Path $InternalDir "agent.exe"
        $EngineExe = Join-Path $InternalDir "engine.exe"
        
        if (-not (Test-Path $AgentExe)) {
            Write-Error "Agent executable not found after build"
            exit 1
        }
        
        if (-not (Test-Path $EngineExe)) {
            Write-Error "Engine executable not found in .internal directory"
            exit 1
        }
        
        Write-Host "`nRunning agent test with scenario: $Scenario" -ForegroundColor Cyan
        Set-Location $InternalDir
        
        # Start agent as a background job
        $AgentJob = $null
        $EngineProcess = $null
        
        try {
            Write-Host "[Test] Starting agent server..." -ForegroundColor Yellow
            $AgentJob = Start-Job -ScriptBlock {
                param($AgentPath, $WorkDir)
                Set-Location $WorkDir
                & $AgentPath
            } -ArgumentList $AgentExe, $InternalDir
            
            # Wait a moment for the agent to start listening
            Start-Sleep -Milliseconds 500
            
            # Check if agent started successfully
            if ($AgentJob.State -eq "Failed") {
                Write-Error "Agent failed to start"
                Receive-Job -Job $AgentJob
                exit 1
            }
            
            Write-Host "[Test] Starting engine with scenario: $Scenario" -ForegroundColor Yellow
            
            # Run engine in foreground (blocking)
            $EngineProcess = Start-Process -FilePath $EngineExe `
                -ArgumentList "cpp", $Scenario `
                -WorkingDirectory $InternalDir `
                -NoNewWindow `
                -PassThru
            
            # Wait for engine to complete
            $EngineProcess.WaitForExit()
            $EngineExitCode = $EngineProcess.ExitCode
            
            if ($EngineExitCode -eq 0) {
                Write-Host "`n✓ Test completed successfully" -ForegroundColor Green
            } else {
                Write-Host "`n✗ Test failed with exit code: $EngineExitCode" -ForegroundColor Red
            }
            
        } catch {
            Write-Host "`n[Test] Error: $_" -ForegroundColor Red
        } finally {
            # Cleanup: Stop agent job
            if ($AgentJob) {
                Write-Host "[Test] Stopping agent..." -ForegroundColor Yellow
                Stop-Job -Job $AgentJob -ErrorAction SilentlyContinue
                Remove-Job -Job $AgentJob -Force -ErrorAction SilentlyContinue
            }
            
            # Cleanup: Kill engine process if still running
            if ($EngineProcess -and -not $EngineProcess.HasExited) {
                Write-Host "[Test] Stopping engine..." -ForegroundColor Yellow
                Stop-Process -Id $EngineProcess.Id -Force -ErrorAction SilentlyContinue
            }
        }
        
    } finally {
        Pop-Location
    }
}

function Copy-VcpkgDlls {
    $VcpkgBinDir = Join-Path $InternalDir "build\vcpkg_installed\x64-windows\bin"
    if (Test-Path $VcpkgBinDir) {
        Get-ChildItem -Path $VcpkgBinDir -Filter *.dll | ForEach-Object {
            Copy-Item $_.FullName -Destination $InternalDir -Force
        }
    }
}

function Invoke-Submit {
    param([string]$Phase)
    
    if ([string]::IsNullOrWhiteSpace($Phase)) {
        Write-Error "Phase is required. Usage: intstl submit <navigation|puzzle>"
        Show-Usage
        exit 1
    }
    
    $RtDir = Join-Path $PSScriptRoot ".internal\.rt"
    $NavDir = Join-Path $PSScriptRoot "navigation"
    $PuzDir = Join-Path $PSScriptRoot "puzzle"
    $SnappyExe = Join-Path $PSScriptRoot ".internal\snappy.exe"
    
    switch ($Phase.ToLower()) {
        "navigation" {
            Write-Host "Submitting navigation phase..." -ForegroundColor Cyan
            
            Write-Host "[1/2] Snapshotting navigation files..." -ForegroundColor Yellow
            & $SnappyExe -s nav cpp "$NavDir" "$RtDir"
            
            if ($LASTEXITCODE -ne 0) {
                Write-Error "Failed to snapshot navigation files"
                exit 1
            }
            
            Write-Host "[2/2] Extracting puzzle files..." -ForegroundColor Yellow
            & $SnappyExe -x puz cpp "$RtDir" "$PuzDir"
            
            if ($LASTEXITCODE -ne 0) {
                Write-Error "Failed to extract puzzle files"
                exit 1
            }
            
            Write-Host "`n✓ Navigation submission complete!" -ForegroundColor Green
        }
        "puzzle" {
            Write-Host "Submitting puzzle phase..." -ForegroundColor Cyan
            
            Write-Host "[1/1] Snapshotting puzzle files..." -ForegroundColor Yellow
            & $SnappyExe -s puz cpp "$PuzDir" "$RtDir"
            
            if ($LASTEXITCODE -ne 0) {
                Write-Error "Failed to snapshot puzzle files"
                exit 1
            }
            
            Write-Host "`n✓ Puzzle submission complete!" -ForegroundColor Green
        }
        default {
            Write-Error "Unknown phase: $Phase. Use 'navigation' or 'puzzle'."
            exit 1
        }
    }
}

function Invoke-TestEncodings { 
    Write-Host "Configuring and building encodings target..." -ForegroundColor Cyan
    
    Push-Location $InternalDir
    try {
        # Configure
        Write-Host "Configuring..." -ForegroundColor Yellow
        cmake --preset encodings
        
        if ($LASTEXITCODE -ne 0) {
            Write-Error "Configuration failed"
            exit 1
        }
        
        # Build
        Write-Host "Building..." -ForegroundColor Yellow
        cmake --build build --target encodings
        
        if ($LASTEXITCODE -eq 0) {
            Write-Host "✓ Encodings built successfully" -ForegroundColor Green
            
            # Copy required DLLs
            Copy-VcpkgDlls
            
            # Run the executable
            $EncodingsExe = Join-Path $InternalDir "encodings.exe"
            if (Test-Path $EncodingsExe) {
                Write-Host "`nRunning encodings..." -ForegroundColor Cyan
                Set-Location $InternalDir
                & $EncodingsExe
            }
        } else {
            Write-Error "Build failed"
            exit 1
        }
    } finally {
        Pop-Location
    }
}

function Invoke-TestPuzzle {
    Write-Host "Configuring and building puzzle target..." -ForegroundColor Cyan
    
    Push-Location $InternalDir
    try {
        # Configure
        Write-Host "Configuring..." -ForegroundColor Yellow
        cmake --preset puzzle
        
        if ($LASTEXITCODE -ne 0) {
            Write-Error "Configuration failed"
            exit 1
        }
        
        # Build
        Write-Host "Building..." -ForegroundColor Yellow
        cmake --build build --target puzzle
        
        if ($LASTEXITCODE -eq 0) {
            Write-Host "✓ Puzzle built successfully" -ForegroundColor Green
            
            # Copy required DLLs
            Copy-VcpkgDlls
            
            # Run the executable
            $PuzzleExe = Join-Path $InternalDir "puzzle.exe"
            if (Test-Path $PuzzleExe) {
                Write-Host "`nRunning puzzle tests..." -ForegroundColor Cyan
                Set-Location $InternalDir
                & $PuzzleExe
            }
        } else {
            Write-Error "Build failed"
            exit 1
        }
    } finally {
        Pop-Location
    }
}

# Main script logic
if ([string]::IsNullOrWhiteSpace($Command)) {
    Show-Usage
    exit 0
}

switch ($Command.ToLower()) {
    "setup" {
        Invoke-Setup
    }
    "test" {
        switch ($SubCommand.ToLower()) {
            "agent" {
                Invoke-TestAgent -Scenario $Argument
            }
            "encodings" {
                Invoke-TestEncodings
            }
            "puzzle" {
                Invoke-TestPuzzle
            }
            default {
                Write-Error "Unknown test subcommand: $SubCommand"
                Show-Usage
                exit 1
            }
        }
    }
    "submit" {
        Invoke-Submit -Phase $SubCommand
    }
    "help" {
        Show-Usage
    }
    default {
        Write-Error "Unknown command: $Command"
        Show-Usage
        exit 1
    }
}
