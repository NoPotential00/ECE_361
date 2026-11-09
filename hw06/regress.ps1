# Windows counterpart of regress.sh; native exit codes must be checked explicitly.
$ErrorActionPreference = 'Stop'
Push-Location $PSScriptRoot
try {
    foreach ($scenario in Get-ChildItem -LiteralPath 'scenarios' -Filter '*.txt' | Sort-Object Name) {
        $output = @(& '.\replay.exe' $scenario.FullName)
        if ($LASTEXITCODE -ne 0) {
            throw "Replay failed for $($scenario.Name) (exit $LASTEXITCODE)"
        }
        $actual = ($output -join "`n") + "`n"
        $expectedPath = Join-Path 'expected' $scenario.Name
        $expected = [System.IO.File]::ReadAllText((Join-Path $PSScriptRoot $expectedPath)).Replace("`r`n", "`n")
        if ($actual -cne $expected) {
            throw "FAIL regression $($scenario.BaseName): output differs from $expectedPath"
        }
        Write-Output "PASS regression $($scenario.BaseName)"
    }
} catch {
    [Console]::Error.WriteLine($_.Exception.Message)
    exit 1
} finally {
    Pop-Location
}
