#Requires -Version 5.1
<#
.SYNOPSIS
    cpp-gym 자동 채점 (Windows / MSVC)

.DESCRIPTION
    1. 빌드        Debug, 경고=에러
    2. 정답 테스트  Debug, correctness_test (테스트별 메모리 누수 검사 포함)
    3. Sanitizer   ASan 빌드로 정답 테스트 재실행 (MSVC는 UBSan 미지원)
    4. 성능 테스트  Release, performance_test (제한 시간 초과 시 실패)
    5. 정적 분석    clang-tidy, 경고만 출력 (실패로 처리하지 않음)

    하나라도 실패하면 즉시 중단하고 실패 단계와 원인을 출력한다.
    결과는 problems/<id>/REVIEW.md (키워드는 keywords/<id>/REVIEW.md) 의 "제출 이력" 표에 한 줄 추가된다.

.EXAMPLE
    .\scripts\submit.ps1 001-dynamic-array

.EXAMPLE
    .\scripts\submit.ps1 001 -NoRecord     # 번호만 써도 된다. -NoRecord: 제출 이력에 남기지 않음

.EXAMPLE
    .\scripts\submit.ps1 k1                # 키워드 01 (keywords/01-atomic). 01-atomic 으로 써도 된다
#>
[CmdletBinding()]
param(
    [Parameter(Mandatory = $true, Position = 0)]
    [string] $Problem,

    # REVIEW.md 제출 이력에 기록하지 않는다 (연습용 확인)
    [switch] $NoRecord,

    # 5단계 정적 분석(clang-tidy)을 건너뛴다
    [switch] $NoTidy,

    # 테스트 실행 파일 하나의 최대 실행 시간(초)
    [int] $TimeoutSec = 300
)

Set-StrictMode -Version Latest
$ErrorActionPreference = 'Stop'

# 예상하지 못한 오류도 스택 추적 대신 한 줄 메시지로 보여 준다.
trap {
    Write-Host "오류: $($_.Exception.Message)" -ForegroundColor Red
    exit 2
}

$RepoRoot = Split-Path -Parent $PSScriptRoot
$Utf8NoBom = New-Object System.Text.UTF8Encoding($false)
$script:VsInstallPath = $null

# ===========================================================================
# 출력 도우미
# ===========================================================================
function Write-Step([string] $Text) {
    Write-Host ''
    Write-Host "==> $Text" -ForegroundColor Cyan
}

function Write-Info([string] $Text) {
    Write-Host "    $Text" -ForegroundColor DarkGray
}

function Get-StatusColor([string] $Status) {
    switch ($Status) {
        'PASS' { return 'Green' }
        'FAIL' { return 'Red' }
        'WARN' { return 'Yellow' }
        default { return 'DarkGray' }
    }
}

function Limit-Text([string] $Text, [int] $Max = 150) {
    if ($Text.Length -le $Max) { return $Text }
    return $Text.Substring(0, $Max - 3) + '...'
}

# ===========================================================================
# 채점 대상 폴더 찾기
#   문제:   "001-dynamic-array", "001", "1", "problems/001-dynamic-array"
#   키워드: "01-atomic", "k1", "k01", "keywords/01-atomic"
# ===========================================================================
function Resolve-Target([string] $Name) {
    $trimmed = $Name.Trim().TrimEnd('\', '/')
    $leaf = Split-Path -Leaf $trimmed
    $parentPath = Split-Path -Parent $trimmed
    $parent = if ($parentPath) { Split-Path -Leaf $parentPath } else { '' }

    if ($parent -eq 'problems' -or $parent -eq 'keywords') { $category = $parent }
    elseif ($leaf -match '^[kK](\d{1,2})$') { $category = 'keywords'; $leaf = $Matches[1] }
    elseif ($leaf -match '^\d{2}-') { $category = 'keywords' }
    else { $category = 'problems' }

    $width = if ($category -eq 'keywords') { 2 } else { 3 }
    if ($leaf -match '^\d+$') { $leaf = $leaf.PadLeft($width, '0') }

    $baseDir = Join-Path $RepoRoot $category
    $id = $null
    if (Test-Path -LiteralPath (Join-Path $baseDir $leaf) -PathType Container) {
        $id = $leaf
    }
    else {
        $found = @(Get-ChildItem -LiteralPath $baseDir -Directory -ErrorAction SilentlyContinue |
            Where-Object { $_.Name -like "$leaf-*" })
        if ($found.Count -gt 1) {
            throw "'$Name'에 해당하는 폴더가 여러 개입니다: $(($found | ForEach-Object Name) -join ', ')"
        }
        if ($found.Count -eq 1) { $id = $found[0].Name }
    }
    if (-not $id) { throw "폴더를 찾을 수 없습니다: $category/$leaf" }

    # CMake 타깃 이름 규칙 (cmake/CppGym.cmake 와 같아야 한다)
    $prefix = if ($category -eq 'keywords') { "keyword-$id" } else { $id }
    return [pscustomobject]@{ Category = $category; Id = $id; Prefix = $prefix }
}

# ===========================================================================
# MSVC 개발 환경: cl.exe가 PATH에 없으면 vswhere로 Visual Studio를 찾아 vcvars64.bat을 불러온다
# ===========================================================================
function Find-VisualStudio {
    if ($env:VSINSTALLDIR -and (Test-Path -LiteralPath $env:VSINSTALLDIR)) { return $env:VSINSTALLDIR.TrimEnd('\') }
    $vswhere = Join-Path ${env:ProgramFiles(x86)} 'Microsoft Visual Studio\Installer\vswhere.exe'
    if (-not (Test-Path -LiteralPath $vswhere)) { return $null }
    $path = & $vswhere -latest -products * -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath |
        Select-Object -First 1
    if ($path) { return $path.Trim() }
    return $null
}

function Initialize-BuildEnvironment {
    $script:VsInstallPath = Find-VisualStudio

    if (-not (Get-Command cl.exe -ErrorAction SilentlyContinue)) {
        if (-not $script:VsInstallPath) {
            throw 'Visual Studio(C++ 데스크톱 개발 워크로드)를 찾을 수 없습니다. README의 "필요 도구"를 참고하세요.'
        }
        $vcvars = Join-Path $script:VsInstallPath 'VC\Auxiliary\Build\vcvars64.bat'
        Write-Info "MSVC 개발 환경을 불러옵니다: $script:VsInstallPath"
        $lines = & cmd.exe /c "call `"$vcvars`" >nul 2>&1 && set"
        if ($LASTEXITCODE -ne 0) { throw "vcvars64.bat 실행에 실패했습니다: $vcvars" }
        foreach ($line in $lines) {
            if ($line -match '^([^=]+)=(.*)$') {
                [Environment]::SetEnvironmentVariable($Matches[1], $Matches[2], 'Process')
            }
        }
    }

    foreach ($tool in 'cl.exe', 'cmake.exe', 'ninja.exe') {
        if (-not (Get-Command $tool -ErrorAction SilentlyContinue)) {
            throw "$tool 을(를) 찾을 수 없습니다. Visual Studio 설치 관리자에서 'Windows용 C++ CMake 도구'를 설치하세요."
        }
    }
}

# ===========================================================================
# 외부 명령 실행
# ===========================================================================

# 빌드 명령: 출력을 모아 두고, 실패했을 때만 화면에 보여 준다.
function Invoke-BuildCommand([string[]] $Arguments) {
    $output = New-Object System.Collections.Generic.List[string]
    $previous = $ErrorActionPreference
    $ErrorActionPreference = 'Continue'
    try {
        & cmake.exe @Arguments 2>&1 | ForEach-Object {
            if ($_ -is [System.Management.Automation.ErrorRecord]) { $output.Add($_.Exception.Message) }
            else { $output.Add("$_") }
        }
        $code = $LASTEXITCODE
    }
    finally {
        $ErrorActionPreference = $previous
    }
    return [pscustomobject]@{ ExitCode = $code; Lines = $output.ToArray() }
}

# 테스트 실행 파일: 제한 시간을 걸고 실행한 뒤 출력을 보여 준다.
function Invoke-TestBinary([string] $Exe, [int] $Timeout) {
    $psi = New-Object System.Diagnostics.ProcessStartInfo
    $psi.FileName = $Exe
    $psi.WorkingDirectory = Split-Path -Parent $Exe
    $psi.UseShellExecute = $false
    $psi.RedirectStandardOutput = $true
    $psi.RedirectStandardError = $true
    $psi.StandardOutputEncoding = [System.Text.Encoding]::UTF8
    $psi.StandardErrorEncoding = [System.Text.Encoding]::UTF8

    $process = [System.Diagnostics.Process]::Start($psi)
    $stdoutTask = $process.StandardOutput.ReadToEndAsync()
    $stderrTask = $process.StandardError.ReadToEndAsync()

    $timedOut = -not $process.WaitForExit($Timeout * 1000)
    if ($timedOut) {
        try { $process.Kill() } catch { }
    }
    $process.WaitForExit()

    $text = $stdoutTask.Result
    $errText = $stderrTask.Result
    if ($errText) { $text = $text.TrimEnd() + "`n" + $errText }
    $lines = @($text -split "`r?`n")

    foreach ($line in $lines) { Write-Host $line }
    return [pscustomobject]@{ ExitCode = $process.ExitCode; TimedOut = $timedOut; Lines = $lines }
}

function Format-ExitCode([int] $Code) {
    $unsigned = [BitConverter]::ToUInt32([BitConverter]::GetBytes($Code), 0)
    $hex = '{0:X8}' -f $unsigned
    $known = @{
        'C0000005' = 'ACCESS_VIOLATION (잘못된 메모리 접근)'
        'C00000FD' = 'STACK_OVERFLOW (스택 오버플로)'
        'C0000409' = 'STACK_BUFFER_OVERRUN (디버그 검사 실패 또는 비정상 종료)'
        'C0000374' = 'HEAP_CORRUPTION (힙 손상)'
        'C0000094' = 'INTEGER_DIVIDE_BY_ZERO (0으로 나누기)'
        '80000003' = 'BREAKPOINT (디버그 검사 실패)'
        '00000003' = 'abort() 호출'
    }
    $name = if ($known.ContainsKey($hex)) { " $($known[$hex])" } else { '' }
    if ($unsigned -gt 0xFFFF) { return "0x$hex$name" }
    return "$Code$name"
}

# ===========================================================================
# 결과 분석
# ===========================================================================
function Get-FirstMatch([string[]] $Lines, [string] $Pattern) {
    foreach ($line in $Lines) {
        if ($line -match $Pattern) { return $Matches }
    }
    return $null
}

# 컴파일·링크 오류에서 첫 번째 오류 줄을 찾는다.
function Get-BuildFailureDetail([string[]] $Lines) {
    foreach ($pattern in @(': (fatal )?error [A-Z]+\d+', 'error:', 'CMake Error', '\berror\b', '오류')) {
        $hit = $Lines | Where-Object { $_ -match $pattern } | Select-Object -First 1
        if ($hit) { return (Limit-Text $hit.Trim()) }
    }
    return '빌드 실패 (위 출력 참고)'
}

# gtest 출력에서 실패 원인을 요약한다.
function Get-TestFailureDetail($Run) {
    if ($Run.TimedOut) { return "시간 초과 (${TimeoutSec}초) — 무한 루프나 교착 상태를 확인하세요" }

    $lines = $Run.Lines
    $parts = New-Object System.Collections.Generic.List[string]

    if (Get-FirstMatch $lines '등록된 테스트가 없습니다') { return '등록된 테스트가 없습니다' }

    $timeout = Get-FirstMatch $lines '^\[TIMEOUT\] (\S+) seconds=(\d+)'
    if ($timeout) {
        return "시간 초과: $($timeout[1]) ($($timeout[2])초) — 무한 루프, 교착 상태, 또는 요구 복잡도보다 느린 풀이인지 확인하세요"
    }

    # Sanitizer 보고서의 스택에서 학습자 코드의 첫 위치(예: src/array_sum.cpp:17)를 찾는다.
    $idPattern = [regex]::Escape($ProblemId)
    $frame = Get-FirstMatch $lines "^\s*#\d+ .*$Category[\\/]$idPattern[\\/]([^:\s]+):(\d+)"
    $where = if ($frame) { " ($($frame[1] -replace '\\', '/'):$($frame[2]))" } else { '' }

    $asan = Get-FirstMatch $lines 'ERROR: AddressSanitizer: ([\w-]+)'
    if ($asan) { $parts.Add("AddressSanitizer: $($asan[1])$where") }

    $leakTests = @($lines | ForEach-Object {
            if ($_ -match '^\[LEAK\] (\S+) blocks=(\d+)') { [pscustomobject]@{ Name = $Matches[1]; Blocks = $Matches[2] } }
        })
    if ($leakTests.Count -gt 0) {
        $shown = ($leakTests | Select-Object -First 3 | ForEach-Object { "$($_.Name) ($($_.Blocks)개)" }) -join ', '
        if ($leakTests.Count -gt 3) { $shown += " 외 $($leakTests.Count - 3)개" }
        $parts.Add("메모리 누수 테스트 $($leakTests.Count)개: $shown")
    }
    $leakNames = @($leakTests | ForEach-Object { $_.Name })

    # typed·parameterized 테스트 이름(GraphTest/0.Name, Prefix/Suite.Name/1)의 '/'도 포함한다
    $failed = @($lines | ForEach-Object { if ($_ -match '^\[  FAILED  \] ([A-Za-z_][\w/]*\.[\w/]+)') { $Matches[1] } } |
        Select-Object -Unique | Where-Object { $leakNames -notcontains $_ })
    if ($failed.Count -gt 0) {
        $shown = ($failed | Select-Object -First 3) -join ', '
        if ($failed.Count -gt 3) { $shown += " 외 $($failed.Count - 3)개" }
        $parts.Add("실패한 테스트 $($failed.Count)개: $shown")
    }

    if ($parts.Count -eq 0) {
        if ($Run.ExitCode -ne 0) { return "비정상 종료 (종료 코드 $(Format-ExitCode $Run.ExitCode))" }
        return '알 수 없는 실패 (위 출력 참고)'
    }
    return (Limit-Text ($parts -join ' / ') 200)
}

function Get-PassedTestCount([string[]] $Lines) {
    $hit = Get-FirstMatch $Lines '^\[  PASSED  \] (\d+) test'
    if ($hit) { return [int]$hit[1] }
    return 0
}

function Get-PerfResults([string[]] $Lines) {
    $results = New-Object System.Collections.Generic.List[object]
    foreach ($line in $Lines) {
        if ($line -match '^\[PERF\] (\S+) measured=([\d.]+)ms limit=([\d.]+)ms result=(\w+)') {
            $results.Add([pscustomobject]@{
                    Name     = $Matches[1]
                    Measured = [double]::Parse($Matches[2], [Globalization.CultureInfo]::InvariantCulture)
                    Limit    = [double]::Parse($Matches[3], [Globalization.CultureInfo]::InvariantCulture)
                    Result   = $Matches[4]
                })
        }
    }
    return , $results.ToArray()
}

function Format-Ms([double] $Value) {
    $inv = [Globalization.CultureInfo]::InvariantCulture
    if ($Value -ge 100) { return $Value.ToString('0', $inv) }
    if ($Value -ge 10) { return $Value.ToString('0.#', $inv) }
    return $Value.ToString('0.##', $inv)
}

# REVIEW.md 표에 넣을 짧은 성능 요약 (예: "Sum: 3.2/100ms, RangeSum: 3.4/100ms")
function Format-PerfCell($Perf) {
    if (-not $Perf -or $Perf.Count -eq 0) { return '-' }
    $cells = foreach ($p in $Perf) {
        $short = ($p.Name -split '\.')[-1]
        $measured = if ($p.Result -eq 'ABORTED') { ">$(Format-Ms $p.Measured)" } else { Format-Ms $p.Measured }
        "${short}: $measured/$(Format-Ms $p.Limit)ms"
    }
    return ($cells -join ', ')
}

# ===========================================================================
# REVIEW.md 제출 이력 기록
# ===========================================================================
function Add-SubmissionRecord([string] $Path, [string[]] $Cells) {
    if (-not (Test-Path -LiteralPath $Path)) {
        Write-Warning "REVIEW.md가 없어 제출 이력을 기록하지 못했습니다: $Path"
        return $null
    }
    $text = [System.IO.File]::ReadAllText($Path, $Utf8NoBom)
    $newline = if ($text.Contains("`r`n")) { "`r`n" } else { "`n" }
    $lines = New-Object System.Collections.Generic.List[string]
    $lines.AddRange([string[]]($text -split "`r?`n"))

    $section = -1
    for ($i = 0; $i -lt $lines.Count; $i++) {
        if ($lines[$i] -match '^##\s*제출 이력') { $section = $i; break }
    }
    if ($section -lt 0) {
        Write-Warning 'REVIEW.md에서 "## 제출 이력" 섹션을 찾지 못해 기록하지 않았습니다.'
        return $null
    }

    $lastRow = -1
    $maxRound = 0
    for ($i = $section + 1; $i -lt $lines.Count; $i++) {
        $line = $lines[$i]
        if ($line -match '^\s*\|') {
            $lastRow = $i
            $first = $line.Split('|')[1].Trim()
            if ($first -match '^\d+$') { $maxRound = [Math]::Max($maxRound, [int]$first) }
        }
        elseif ($lastRow -ge 0 -or $line -match '^#') {
            break
        }
    }
    if ($lastRow -lt 0) {
        Write-Warning 'REVIEW.md에서 제출 이력 표를 찾지 못해 기록하지 않았습니다.'
        return $null
    }

    $round = $maxRound + 1
    $row = '| ' + ((@("$round") + $Cells) -join ' | ') + ' |'
    $lines.Insert($lastRow + 1, $row)
    [System.IO.File]::WriteAllText($Path, ($lines -join $newline), $Utf8NoBom)
    return $round
}

# ===========================================================================
# 정적 분석 (clang-tidy)
# ===========================================================================
function Find-ClangTidy {
    $cmd = Get-Command clang-tidy.exe -ErrorAction SilentlyContinue
    if ($cmd) { return $cmd.Source }
    if ($script:VsInstallPath) {
        foreach ($sub in 'VC\Tools\Llvm\x64\bin\clang-tidy.exe', 'VC\Tools\Llvm\bin\clang-tidy.exe') {
            $candidate = Join-Path $script:VsInstallPath $sub
            if (Test-Path -LiteralPath $candidate) { return $candidate }
        }
    }
    return $null
}

function Invoke-ClangTidy([string] $ProblemDir, [string] $BuildDir) {
    $tidy = Find-ClangTidy
    if (-not $tidy) {
        return [pscustomobject]@{ Status = 'SKIP'; Detail = 'clang-tidy 없음 (VS 설치 관리자: Windows용 C++ Clang 도구)' }
    }

    $files = @(Get-ChildItem -LiteralPath (Join-Path $ProblemDir 'src') -Filter '*.cpp' -File -ErrorAction SilentlyContinue |
        ForEach-Object FullName)
    if ($files.Count -eq 0) {
        # 헤더 전용 구현(템플릿)은 정답 테스트를 통해 헤더를 분석한다.
        $files = @(Join-Path $ProblemDir 'tests\correctness_test.cpp')
    }

    $output = New-Object System.Collections.Generic.List[string]
    $previous = $ErrorActionPreference
    $ErrorActionPreference = 'Continue'
    try {
        & $tidy -p $BuildDir --quiet '--extra-arg=/WX-' @files 2>&1 | ForEach-Object { $output.Add("$_") }
    }
    finally {
        $ErrorActionPreference = $previous
    }

    # 학습자 코드(include/, src/)에 대한 진단만 보여 준다.
    # (경로는 절대 경로 또는 빌드 폴더 기준 상대 경로로 나올 수 있다)
    $ownPattern = "$Category[\\/]$([regex]::Escape($ProblemId))[\\/](include|src)[\\/][^:]*:\d+:\d+: (warning|error): "
    $warnings = New-Object System.Collections.Generic.List[string]
    $show = $false
    foreach ($line in $output) {
        if ($line -match ':\d+:\d+: (warning|error|note): ') {
            $isOwn = $line -match $ownPattern
            if ($isOwn) { $warnings.Add($line) }
            $show = $isOwn -or ($show -and $line -match ': note: ')
        }
        if ($show) { Write-Host "    $line" -ForegroundColor Yellow }
    }

    if ($warnings.Count -eq 0) { return [pscustomobject]@{ Status = 'PASS'; Detail = '경고 없음' } }
    return [pscustomobject]@{ Status = 'WARN'; Detail = "경고 $($warnings.Count)개 (실패로 처리하지 않음)" }
}

# ===========================================================================
# 채점
# ===========================================================================
$Target = Resolve-Target $Problem
$Category = $Target.Category
$ProblemId = $Target.Id
$ProblemDir = Join-Path $RepoRoot "$Category\$ProblemId"
$ReviewFile = Join-Path $ProblemDir 'REVIEW.md'
$HasPerfTest = Test-Path -LiteralPath (Join-Path $ProblemDir 'tests\performance_test.cpp')
$CorrectnessTarget = "$($Target.Prefix)_correctness_test"
$PerformanceTarget = "$($Target.Prefix)_performance_test"

$Steps = [ordered]@{
    Build       = [pscustomobject]@{ Title = '1. 빌드 (Debug, 경고=에러)'; Status = 'SKIP'; Detail = '' }
    Correctness = [pscustomobject]@{ Title = '2. 정답 테스트 (Debug)'; Status = 'SKIP'; Detail = '' }
    Sanitizer   = [pscustomobject]@{ Title = '3. Sanitizer (ASan)'; Status = 'SKIP'; Detail = '' }
    Performance = [pscustomobject]@{ Title = '4. 성능 테스트 (Release)'; Status = 'SKIP'; Detail = '' }
    Tidy        = [pscustomobject]@{ Title = '5. 정적 분석 (clang-tidy, 선택)'; Status = 'SKIP'; Detail = '' }
}
$PerfResults = @()
$FailedStep = $null

function Set-Step([string] $Key, [string] $Status, [string] $Detail = '') {
    $Steps[$Key].Status = $Status
    $Steps[$Key].Detail = $Detail
    if ($Status -eq 'FAIL' -and -not $script:FailedStep) { $script:FailedStep = $Key }
}

# 구성(configure) + 빌드. 실패하면 오류 메시지를 반환한다.
function Build-Preset([string] $Preset, [string[]] $Targets) {
    $buildDir = Join-Path $RepoRoot "build\$Preset"
    if (-not (Test-Path -LiteralPath (Join-Path $buildDir 'CMakeCache.txt'))) {
        Write-Info "$Preset 첫 구성입니다. GoogleTest를 내려받아 빌드하므로 1~2분 걸릴 수 있습니다."
    }
    $configure = Invoke-BuildCommand @('--preset', $Preset)
    if ($configure.ExitCode -ne 0) {
        $configure.Lines | ForEach-Object { Write-Host $_ }
        return "CMake 구성 실패: $(Get-BuildFailureDetail $configure.Lines)"
    }
    $build = Invoke-BuildCommand (@('--build', $buildDir, '--target') + $Targets)
    if ($build.ExitCode -ne 0) {
        $build.Lines | ForEach-Object { Write-Host $_ }
        return (Get-BuildFailureDetail $build.Lines)
    }
    return $null
}

function Get-TestExe([string] $Preset, [string] $Kind) {
    return (Join-Path $RepoRoot "build\$Preset\$Category\$ProblemId\${Kind}_test.exe")
}

Write-Host ''
Write-Host "cpp-gym 자동 채점: $Category/$ProblemId" -ForegroundColor White
Initialize-BuildEnvironment
Push-Location $RepoRoot
try {
    if (-not (Test-Path -LiteralPath (Join-Path $ProblemDir 'tests\correctness_test.cpp'))) {
        throw "정답 테스트가 없습니다: $Category/$ProblemId/tests/correctness_test.cpp"
    }

    # ---- 1. 빌드 ----
    Write-Step $Steps.Build.Title
    $targets = @($CorrectnessTarget)
    if ($HasPerfTest) { $targets += $PerformanceTarget }
    $err = Build-Preset 'windows-debug' $targets
    if ($err) { Set-Step 'Build' 'FAIL' $err } else { Set-Step 'Build' 'PASS'; Write-Info '빌드 성공' }

    # ---- 2. 정답 테스트 ----
    if (-not $FailedStep) {
        Write-Step $Steps.Correctness.Title
        $run = Invoke-TestBinary (Get-TestExe 'windows-debug' 'correctness') $TimeoutSec
        if ($run.ExitCode -eq 0 -and -not $run.TimedOut) {
            Set-Step 'Correctness' 'PASS' "$(Get-PassedTestCount $run.Lines)개 테스트 통과, 메모리 누수 없음"
        }
        else {
            Set-Step 'Correctness' 'FAIL' (Get-TestFailureDetail $run)
        }
    }

    # ---- 3. Sanitizer ----
    if (-not $FailedStep) {
        Write-Step $Steps.Sanitizer.Title
        Write-Info '참고: MSVC는 UBSan(정의되지 않은 동작 검사)을 지원하지 않아 ASan만 실행합니다.'
        $err = Build-Preset 'windows-asan' @($CorrectnessTarget)
        if ($err) {
            Set-Step 'Sanitizer' 'FAIL' "ASan 빌드 실패: $err"
        }
        else {
            $env:ASAN_OPTIONS = 'halt_on_error=1:alloc_dealloc_mismatch=1'
            $run = Invoke-TestBinary (Get-TestExe 'windows-asan' 'correctness') $TimeoutSec
            Remove-Item Env:ASAN_OPTIONS -ErrorAction SilentlyContinue
            if ($run.ExitCode -eq 0 -and -not $run.TimedOut) { Set-Step 'Sanitizer' 'PASS' 'AddressSanitizer 오류 없음' }
            else { Set-Step 'Sanitizer' 'FAIL' (Get-TestFailureDetail $run) }
        }
    }

    # ---- 4. 성능 테스트 ----
    if (-not $FailedStep) {
        Write-Step $Steps.Performance.Title
        if (-not $HasPerfTest) {
            Set-Step 'Performance' 'SKIP' '성능 테스트 없음 (이 과제는 성능 요구 없음)'
        }
        else {
            $err = Build-Preset 'windows-release' @($PerformanceTarget)
            if ($err) {
                Set-Step 'Performance' 'FAIL' "Release 빌드 실패: $err"
            }
            else {
                $run = Invoke-TestBinary (Get-TestExe 'windows-release' 'performance') $TimeoutSec
                $PerfResults = Get-PerfResults $run.Lines
                if ($PerfResults.Count -gt 0) {
                    Write-Host ''
                    Write-Host '    측정 시간 / 제한 시간' -ForegroundColor White
                    foreach ($p in $PerfResults) {
                        $color = if ($p.Result -eq 'PASS') { 'Green' } else { 'Red' }
                        Write-Host ('    {0,-8} {1}  {2} ms / {3} ms' -f $p.Result, $p.Name, (Format-Ms $p.Measured), (Format-Ms $p.Limit)) -ForegroundColor $color
                    }
                }
                if ($run.ExitCode -eq 0 -and -not $run.TimedOut -and $PerfResults.Count -gt 0) {
                    Set-Step 'Performance' 'PASS' (Format-PerfCell $PerfResults)
                }
                elseif ($run.ExitCode -eq 0 -and $PerfResults.Count -eq 0) {
                    Set-Step 'Performance' 'FAIL' '측정값이 없습니다 (expect_within_time_limit 를 쓰는지 확인)'
                }
                else {
                    $slow = @($PerfResults | Where-Object { $_.Result -ne 'PASS' })
                    if ($slow.Count -gt 0) {
                        Set-Step 'Performance' 'FAIL' ("제한 시간 초과: " + (Format-PerfCell $slow))
                    }
                    else {
                        Set-Step 'Performance' 'FAIL' (Get-TestFailureDetail $run)
                    }
                }
            }
        }
    }

    # ---- 5. 정적 분석 (선택) ----
    if (-not $FailedStep -and -not $NoTidy) {
        Write-Step $Steps.Tidy.Title
        $tidy = Invoke-ClangTidy $ProblemDir (Join-Path $RepoRoot 'build\windows-debug')
        Set-Step 'Tidy' $tidy.Status $tidy.Detail
    }
}
finally {
    Pop-Location
}

# ===========================================================================
# 요약
# ===========================================================================
Write-Host ''
Write-Host '=================================================================' -ForegroundColor White
Write-Host " 채점 결과: $ProblemId" -ForegroundColor White
Write-Host '=================================================================' -ForegroundColor White
foreach ($step in $Steps.Values) {
    Write-Host ('  {0,-4}  ' -f $step.Status) -ForegroundColor (Get-StatusColor $step.Status) -NoNewline
    if ($step.Detail) { Write-Host "$($step.Title) — $($step.Detail)" }
    else { Write-Host $step.Title }
}
Write-Host '-----------------------------------------------------------------' -ForegroundColor White

function Get-Cell([string] $Key) {
    $status = $Steps[$Key].Status
    if ($status -eq 'SKIP') { return '-' }
    return $status
}

$stepNames = @{ Build = '빌드'; Correctness = '정답 테스트'; Sanitizer = 'Sanitizer'; Performance = '성능 테스트' }
$resultCell = if ($FailedStep) { "❌ $($stepNames[$FailedStep]) 실패" } else { '✅ 통과' }

if (-not $NoRecord) {
    $perfCell = if ($Steps.Performance.Status -eq 'SKIP') { '-' } else { Format-PerfCell $PerfResults }
    $cells = @(
        (Get-Date -Format 'yyyy-MM-dd'),
        (Get-Cell 'Build'),
        (Get-Cell 'Correctness'),
        (Get-Cell 'Sanitizer'),
        $perfCell,
        $resultCell
    )
    $round = Add-SubmissionRecord $ReviewFile $cells
    if ($round) { Write-Info "제출 이력 기록: $Category/$ProblemId/REVIEW.md (${round}회차)" }
}

if ($FailedStep) {
    Write-Host ''
    Write-Host "❌ 자동 채점 실패 — $($Steps[$FailedStep].Title)" -ForegroundColor Red
    Write-Host "   원인: $($Steps[$FailedStep].Detail)" -ForegroundColor Red
    exit 1
}

Write-Host ''
Write-Host '✅ 자동 채점 통과 — AI 리뷰를 요청하세요' -ForegroundColor Green
exit 0
