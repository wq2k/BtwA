# Run every tests\cases\*.btwa on Windows and compare stdout, stderr, and exit code.
# Optional sidecars: <name>.in, <name>.exit (default 0), <name>.stderr.
$ErrorActionPreference = 'Stop'

$root = Split-Path -Parent $PSScriptRoot
$interpreter = Join-Path $root 'btwa.exe'
if (-not (Test-Path -LiteralPath $interpreter -PathType Leaf)) {
    [Console]::Error.WriteLine("error: btwa.exe was not found; run build.bat first")
    exit 1
}

$cases = Join-Path $root 'tests\cases'

function Quote-Arg {
    param([string]$Value)
    if ($Value.Length -eq 0) { return '""' }
    if ($Value -notmatch '[\s"]') { return $Value }
    $sb = New-Object System.Text.StringBuilder
    [void]$sb.Append([char]'"')
    $backslashes = 0
    foreach ($ch in $Value.ToCharArray()) {
        if ($ch -eq [char]'\') {
            $backslashes++
            continue
        }
        if ($ch -eq [char]'"') {
            [void]$sb.Append([char]'\', [int](2 * $backslashes + 1))
            [void]$sb.Append([char]'"')
            $backslashes = 0
            continue
        }
        if ($backslashes -gt 0) {
            [void]$sb.Append([char]'\', [int]$backslashes)
            $backslashes = 0
        }
        [void]$sb.Append($ch)
    }
    if ($backslashes -gt 0) {
        [void]$sb.Append([char]'\', [int](2 * $backslashes))
    }
    [void]$sb.Append([char]'"')
    return $sb.ToString()
}

function Invoke-Interpreter {
    param([string[]]$Arguments, [byte[]]$InputBytes)
    if ($null -eq $Arguments) { $Arguments = @() }
    if ($null -eq $InputBytes) { $InputBytes = [byte[]]@() }

    $psi = New-Object System.Diagnostics.ProcessStartInfo
    $psi.FileName = $interpreter
    $psi.WorkingDirectory = $root
    $psi.UseShellExecute = $false
    $psi.CreateNoWindow = $true
    $psi.RedirectStandardInput = $true
    $psi.RedirectStandardOutput = $true
    $psi.RedirectStandardError = $true
    if ($Arguments.Count -gt 0) {
        $quoted = @()
        foreach ($arg in $Arguments) {
            $quoted += Quote-Arg $arg
        }
        $psi.Arguments = $quoted -join ' '
    }

    $proc = New-Object System.Diagnostics.Process
    $proc.StartInfo = $psi
    [void]$proc.Start()
    if ($InputBytes.Length -gt 0) {
        $proc.StandardInput.BaseStream.Write($InputBytes, 0, $InputBytes.Length)
    }
    $proc.StandardInput.Close()

    $stdout = New-Object System.IO.MemoryStream
    $stderr = New-Object System.IO.MemoryStream
    $proc.StandardOutput.BaseStream.CopyTo($stdout)
    $proc.StandardError.BaseStream.CopyTo($stderr)
    $proc.WaitForExit()

    return [pscustomobject]@{
        Status = $proc.ExitCode
        Stdout = [byte[]]$stdout.ToArray()
        Stderr = [byte[]]$stderr.ToArray()
    }
}

function Test-BytesEqual {
    param([byte[]]$Left, [byte[]]$Right)
    if ($null -eq $Left) { $Left = [byte[]]@() }
    if ($null -eq $Right) { $Right = [byte[]]@() }
    if ($Left.Length -ne $Right.Length) { return $false }
    for ($i = 0; $i -lt $Left.Length; $i++) {
        if ($Left[$i] -ne $Right[$i]) { return $false }
    }
    return $true
}

$passed = 0
$failed = 0
$total = 0

$files = Get-ChildItem -LiteralPath $cases -Filter '*.btwa' | Sort-Object Name
foreach ($file in $files) {
    $total++
    $name = $file.BaseName
    $expectedPath = Join-Path $cases ($name + '.expected')
    $inputPath = Join-Path $cases ($name + '.in')
    $exitPath = Join-Path $cases ($name + '.exit')
    $stderrPath = Join-Path $cases ($name + '.stderr')

    $expectedExit = 0
    if (Test-Path -LiteralPath $exitPath) {
        $expectedExit = [int]([System.IO.File]::ReadAllText($exitPath).Trim())
    }
    $inputBytes = [byte[]]@()
    if (Test-Path -LiteralPath $inputPath) {
        $inputBytes = [System.IO.File]::ReadAllBytes($inputPath)
    }

    $sourceArg = 'tests/cases/' + $file.Name
    $result = Invoke-Interpreter -Arguments @($sourceArg) -InputBytes $inputBytes

    $ok = $true
    $reasons = @()
    if (-not (Test-Path -LiteralPath $expectedPath)) {
        $ok = $false
        $reasons += ('missing ' + $name + '.expected')
    } else {
        $expected = [System.IO.File]::ReadAllBytes($expectedPath)
        if (-not (Test-BytesEqual $result.Stdout $expected)) {
            $ok = $false
            $reasons += ('stdout differs from ' + $name + '.expected')
        }
    }
    if ($result.Status -ne $expectedExit) {
        $ok = $false
        $reasons += ("exit code {0}, expected {1}" -f $result.Status, $expectedExit)
    }
    if (Test-Path -LiteralPath $stderrPath) {
        $expectedErr = [System.IO.File]::ReadAllBytes($stderrPath)
        if (-not (Test-BytesEqual $result.Stderr $expectedErr)) {
            $ok = $false
            $reasons += ('stderr differs from ' + $name + '.stderr')
        }
    }

    if ($ok) {
        Write-Output ('ok   ' + $name)
        $passed++
    } else {
        [Console]::Error.WriteLine('FAIL ' + $name + ': ' + ($reasons -join '; '))
        $failed++
    }
}

function Check-ExitOne {
    param([string]$Label, [string[]]$Arguments)
    $script:total++
    $result = Invoke-Interpreter -Arguments $Arguments -InputBytes ([byte[]]@())
    if ($result.Status -eq 1 -and $result.Stdout.Length -eq 0 -and $result.Stderr.Length -gt 0) {
        Write-Output ('ok   ' + $Label)
        $script:passed++
    } else {
        [Console]::Error.WriteLine(("FAIL {0}: expected exit 1, empty stdout, and a message on stderr (got exit {1})" -f $Label, $result.Status))
        $script:failed++
    }
}

Check-ExitOne 'usage_no_arguments' @()
Check-ExitOne 'usage_extra_arguments' @('tests/cases/hello_world.btwa', 'extra')
Check-ExitOne 'unreadable_file' @('tests/cases/no_such_file.btwa')

Write-Output ("{0} passed, {1} failed, {2} total" -f $passed, $failed, $total)
if ($failed -ne 0) { exit 1 }
exit 0
