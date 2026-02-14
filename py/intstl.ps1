#!/usr/bin/env pwsh
# Interstellar Intelligence Project Management Script (Python version)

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

function Show-Usage {
    Write-Host @"
Interstellar Intelligence - Project Management Tool (Python)

Usage:
    intstl setup                    # Install Python dependencies and extract nav files
    intstl test agent <scenario>    # Test agent with scenario
    intstl test encodings           # Run encodings tests
    intstl test puzzle              # Run puzzle tests
    intstl submit navigation        # Submit navigation phase (snapshot nav, extract puzzle)
    intstl submit puzzle            # Submit puzzle phase (snapshot puzzle)

Available scenarios:
"@
    
    if (Test-Path $ScenariosDir) {
        Get-ChildItem -Path $ScenariosDir -Directory | ForEach-Object {
            Write-Host "    - $($_.Name)"
        }
    }
}

function Invoke-Setup {
    Write-Host "Setting up Python project..." -ForegroundColor Cyan
    
    Write-Host "`n[1/2] Installing Python dependencies..." -ForegroundColor Yellow
    pip install -r (Join-Path $PSScriptRoot "requirements.txt")
    
    if ($LASTEXITCODE -ne 0) {
        Write-Error "Failed to install dependencies"
        exit 1
    }
    
    Write-Host "`n[2/2] Extracting navigation files..." -ForegroundColor Yellow
    $RtDir = Join-Path $PSScriptRoot ".internal\.rt"
    $NavDir = Join-Path $PSScriptRoot "navigation"
    $SnappyExe = Join-Path $PSScriptRoot ".internal\snappy.exe"
    
    & $SnappyExe -x nav py "$RtDir" "$NavDir"
    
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
    
    Write-Host "Running agent test with scenario: $Scenario" -ForegroundColor Cyan
    
    $AgentScript = Join-Path $InternalDir "run_agent.py"
    $EngineExe = Join-Path $InternalDir "engine.exe"
    
    if (-not (Test-Path $EngineExe)) {
        Write-Error "Engine executable not found in $InternalDir"
        exit 1
    }
    
    $AgentJob = $null
    $EngineProcess = $null
    
    # Change to .internal directory
    Push-Location $InternalDir
    
    try {
        Write-Host "[Test] Starting agent server..." -ForegroundColor Yellow
        $AgentJob = Start-Job -ScriptBlock {
            param($Script, $InternalDir)
            Set-Location $InternalDir
            python $Script
        } -ArgumentList $AgentScript, $InternalDir
        
        # Wait for agent to start
        Start-Sleep -Milliseconds 500
        
        if ($AgentJob.State -eq "Failed") {
            Write-Error "Agent failed to start"
            exit 1
        }
        
        Write-Host "[Test] Starting engine with scenario: $Scenario" -ForegroundColor Yellow
        
        $EngineProcess = Start-Process -FilePath $EngineExe `
            -ArgumentList "py", $Scenario `
            -WorkingDirectory $InternalDir `
            -NoNewWindow `
            -PassThru
        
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
        Pop-Location
        
        if ($AgentJob) {
            Stop-Job -Job $AgentJob -ErrorAction SilentlyContinue
            Remove-Job -Job $AgentJob -Force -ErrorAction SilentlyContinue
        }
        
        if ($EngineProcess -and -not $EngineProcess.HasExited) {
            Stop-Process -Id $EngineProcess.Id -Force -ErrorAction SilentlyContinue
        }
    }
}

function Invoke-TestEncodings {
    Write-Host "Running encodings tests..." -ForegroundColor Cyan
    
    # Change to .internal directory first
    Push-Location $InternalDir
    try {
        $env:PYTHONPATH = "$PSScriptRoot;$InternalDir;$env:PYTHONPATH"
        python -m pytest (Join-Path $PSScriptRoot "navigation\test.py") -v
        
        if ($LASTEXITCODE -eq 0) {
            Write-Host "`n✓ Encodings tests passed" -ForegroundColor Green
        } else {
            Write-Host "`n✗ Encodings tests failed" -ForegroundColor Red
            exit 1
        }
    } finally {
        Pop-Location
    }
}

function Invoke-TestPuzzle {
    Write-Host "Running puzzle tests..." -ForegroundColor Cyan
    
    # Change to .internal directory first
    Push-Location $InternalDir
    try {
        $env:PYTHONPATH = "$PSScriptRoot;$InternalDir;$env:PYTHONPATH"
        python -m pytest (Join-Path $PSScriptRoot "puzzle\test.py") -v
        
        if ($LASTEXITCODE -eq 0) {
            Write-Host "`n✓ Puzzle tests passed" -ForegroundColor Green
        } else {
            Write-Host "`n✗ Puzzle tests failed" -ForegroundColor Red
            exit 1
        }
    } finally {
        Pop-Location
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
    
    switch ($Phase.ToLower()) {
        "navigation" {
            Write-Host "Submitting navigation phase..." -ForegroundColor Cyan
            
            Write-Host "[1/2] Snapshotting navigation files..." -ForegroundColor Yellow
            $SnappyExe = Join-Path $PSScriptRoot ".internal\snappy.exe"
            & $SnappyExe -s nav py "$NavDir" "$RtDir"
            
            if ($LASTEXITCODE -ne 0) {
                Write-Error "Failed to snapshot navigation files"
                exit 1
            }
            
            Write-Host "[2/2] Extracting puzzle files..." -ForegroundColor Yellow
            $SnappyExe = Join-Path $PSScriptRoot ".internal\snappy.exe"
            & $SnappyExe -x puz py "$RtDir" "$PuzDir"
            
            if ($LASTEXITCODE -ne 0) {
                Write-Error "Failed to extract puzzle files"
                exit 1
            }
            
            Write-Host "`n✓ Navigation submission complete!" -ForegroundColor Green
        }
        "puzzle" {
            Write-Host "Submitting puzzle phase..." -ForegroundColor Cyan
            
            Write-Host "[1/1] Snapshotting puzzle files..." -ForegroundColor Yellow
            $SnappyExe = Join-Path $PSScriptRoot ".internal\snappy.exe"
            & $SnappyExe -s puz py "$PuzDir" "$RtDir"
            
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
