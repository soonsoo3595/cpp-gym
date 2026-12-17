#Requires -Version 5.1
<#
.SYNOPSIS
    새 문제 또는 키워드 폴더를 만든다 (Windows).

.DESCRIPTION
    문제:   problems/<3자리 번호>-<주제>/  (PROBLEM.md, REVIEW.md)
    키워드: keywords/<2자리 번호>-<키워드>/ (KEYWORD.md, REVIEW.md)  — -Keyword 스위치
    templates/의 문서를 복사하고 CMakeLists.txt와 빈 테스트 파일을 만든다.
    내용과 베이스 코드는 이후 AI가 채운다.

.EXAMPLE
    .\scripts\new-problem.ps1 001 dynamic-array

.EXAMPLE
    .\scripts\new-problem.ps1 -Keyword 01 atomic     # scripts\new-keyword.cmd 01 atomic 과 같다
#>
[CmdletBinding()]
param(
    [Parameter(Mandatory = $true, Position = 0)]
    [string] $Number,

    [Parameter(Mandatory = $true, Position = 1)]
    [string] $Name,

    # 문제 대신 키워드(keywords/)를 만든다
    [switch] $Keyword
)

Set-StrictMode -Version Latest
$ErrorActionPreference = 'Stop'

trap {
    Write-Host "오류: $($_.Exception.Message)" -ForegroundColor Red
    exit 2
}

$RepoRoot = Split-Path -Parent $PSScriptRoot
$Utf8NoBom = New-Object System.Text.UTF8Encoding($false)

function Write-TextFile([string] $Path, [string] $Content) {
    [System.IO.File]::WriteAllText($Path, $Content.Replace("`r`n", "`n"), $Utf8NoBom)
}

if ($Keyword) {
    $category = 'keywords'; $width = 2; $docFile = 'KEYWORD.md'; $kindName = '키워드'
    $cmakeFn = 'cppgym_add_keyword'; $example = '01 atomic'
}
else {
    $category = 'problems'; $width = 3; $docFile = 'PROBLEM.md'; $kindName = '문제'
    $cmakeFn = 'cppgym_add_problem'; $example = '001 dynamic-array'
}

if ($Number -notmatch "^\d{1,$width}$") {
    throw "번호는 1~${width}자리 숫자여야 합니다: '$Number' (예: $example)"
}
if ($Name -notmatch '^[a-z0-9]+(-[a-z0-9]+)*$') {
    throw "이름은 kebab-case(소문자, 숫자, 하이픈)여야 합니다: '$Name' (예: $example)"
}

$num = $Number.PadLeft($width, '0')
$id = "$num-$Name"
$problemsDir = Join-Path $RepoRoot $category
$problemDir = Join-Path $problemsDir $id

New-Item -ItemType Directory -Path $problemsDir -Force | Out-Null
$existing = @(Get-ChildItem -LiteralPath $problemsDir -Directory | Where-Object { $_.Name -like "$num-*" })
if ($existing.Count -gt 0) {
    throw "번호 $num 은(는) 이미 사용 중입니다: $category/$($existing[0].Name)"
}

foreach ($sub in 'include', 'src', 'tests') {
    New-Item -ItemType Directory -Path (Join-Path $problemDir $sub) -Force | Out-Null
}

# 템플릿 복사 (제목의 [번호]와 문제 제목을 채운다)
foreach ($file in $docFile, 'REVIEW.md') {
    $template = [System.IO.File]::ReadAllText((Join-Path $RepoRoot "templates\$file"), $Utf8NoBom)
    $content = $template.Replace('[번호]', "[$num]").Replace('문제 제목', $Name).Replace('키워드 이름', $Name)
    Write-TextFile (Join-Path $problemDir $file) $content
}

Write-TextFile (Join-Path $problemDir 'CMakeLists.txt') @"
# [$num] $Name
# src/*.cpp(학습자 구현), tests/correctness_test.cpp, tests/performance_test.cpp 를 자동으로 등록한다.
# 다른 문제의 구현을 재사용하려면: ${cmakeFn}(LIBRARIES <번호>-<주제>_impl)
${cmakeFn}()

"@

Write-TextFile (Join-Path $problemDir 'tests\correctness_test.cpp') @"
// [$num] $Name — 정답 테스트
// TODO(AI): $docFile 조건에 맞춰 경계값, 빈 입력, 최대 크기, 예외 상황을 검사한다.

#include <gtest/gtest.h>

"@

Write-TextFile (Join-Path $problemDir 'tests\performance_test.cpp') @"
// [$num] $Name — 성능 테스트 (Release 빌드에서 실행)
// TODO(AI): $docFile 의 최대 데이터 크기와 시간 제한을 상수로 두고
//           expect_within_time_limit 으로 측정한다.

#include <gtest/gtest.h>

#include "cppgym/perf.hpp"

"@

# 빈 폴더도 git에 남도록 한다 (AI가 파일을 추가하면 지워도 된다)
Write-TextFile (Join-Path $problemDir 'include\.gitkeep') ''
Write-TextFile (Join-Path $problemDir 'src\.gitkeep') ''

# Visual Studio는 CMake 입력 파일이 바뀔 때만 다시 구성한다. 새 폴더는 알아채지 못하므로
# 루트 CMakeLists.txt의 수정 시각을 갱신해서 자동 재구성을 일으킨다 (내용은 바뀌지 않는다).
(Get-Item (Join-Path $RepoRoot 'CMakeLists.txt')).LastWriteTime = Get-Date

Write-Host "새 ${kindName}를 만들었습니다: $category/$id" -ForegroundColor Green
Write-Host ''
Write-Host '  다음 단계'
Write-Host "  1. AI에게 ${kindName} 생성을 요청한다 ($docFile, include/, src/ 스텁, tests/)"
Write-Host '  2. src/ 의 TODO를 직접 구현한다'
Write-Host "  3. scripts\submit.cmd $id  로 제출한다"
