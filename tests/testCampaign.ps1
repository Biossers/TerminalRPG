$ErrorActionPreference = 'Stop'
$exe = (Resolve-Path "$PSScriptRoot/../build/TerminalRPG.exe").Path
$previousEncoding = [Console]::OutputEncoding
$dir = New-Item -ItemType Directory -Path "$PSScriptRoot/../build/campaign-$([guid]::NewGuid())"
Push-Location $dir.FullName
try {
    [Console]::OutputEncoding = [Text.Encoding]::GetEncoding(936)
    function Invoke-Campaign([string]$keys) {
        $output = ($keys.ToCharArray() | & $exe) -join ' '
        if ($LASTEXITCODE -ne 0) { throw "Exit code $LASTEXITCODE" }
        return $output
    }

    $log = Invoke-Campaign '20'
    if ([regex]::Matches($log, '\b\d+\. 空槽').Count -ne 10 -or
        $log -notmatch '没有可以读取的存档') { throw 'Empty list failed' }

    # 每串数字是一关的战斗操作，关间选择 1 休整。
    $routes = @(
        ,@('222', '2252', '222511', '2221511151', '222151', '22521151', '222115111511', '2221111', '222111511151', '22251115111')
        ,@('33', '333', '3333', '33333', '3333', '33333', '33333', '333533', '335333', '3333533')
        ,@('333', '3333', '33353', '333333', '33333', '335333', '333333', '3333533', '33533353', '333533351')
    )
    foreach ($job in 1..3) {
        $actions = $routes[$job - 1] -join '1'
        $log = Invoke-Campaign "1${job}1A${job}1${actions}0"
        $rounds = [regex]::Matches($log, '第 (\d+) 关  [^ ]+  第 1 回合')
        $numbers = ($rounds | ForEach-Object { $_.Groups[1].Value }) -join ','
        if ($numbers -ne '1,2,3,4,5,6,7,8,9,10' -or $log -notmatch '通关！A击败了熔心巨龙，完成全部 10 关。') {
            throw "Job $job failed at $numbers"
        }
        Write-Output "Job $job passed"
    }

    # 空槽取消或中断都不写盘。已有存档在第二次确认前保持原样。
    foreach ($keys in '111B500', '111B5', '111B100', '111B11', '111B11000') {
        $log = Invoke-Campaign $keys
        if ($log -notmatch '确认选择' -or $log -match '已保存到槽位' -or
            (Test-Path data/save_5.txt) -or ((Get-Content data/save_1.txt) -join ',') -ne 'A,1,1') {
            throw "Confirmation failed for $keys"
        }
        if (($log -match '确认选择.*1\. A（战士）.*原进度无法恢复') -ne $keys.StartsWith('111B11')) {
            throw "Unexpected overwrite prompt for $keys"
        }
    }
    # 三次火球术击败守卫。结算倒序显示六条，下一关从空记录开始。
    $lines = '22222100'.ToCharArray() | & $exe
    $summary = [array]::IndexOf($lines, '结算记录（最新行动在前）')
    if ($LASTEXITCODE -ne 0 -or $summary -lt 0 -or
        $lines[$summary + 1] -notmatch '火球术.*损失 4 点生命' -or
        $lines[$summary + 4] -notmatch '受到灼烧' -or
        $lines[$summary + 5] -notmatch '火球术.*损失 22 点生命' -or
        $lines[$summary + 6] -notmatch '因灼烧损失' -or
        $lines[$summary + 7] -ne '') { throw 'Battle summary failed' }
    $next = ($lines -join ' ') -split '第 2 关  余烬回廊'
    if ($next.Count -ne 2 -or $next[1] -match '最近行动') { throw 'Battle log carried over' }
    Write-Output 'Battle log checks passed'

    Set-Content data/save_4.txt -Encoding ASCII -Value @('Test Mage','2','4')
    Set-Content data/save_7.txt -Encoding ASCII -Value @('Extra','1','1','extra')
    $log = Invoke-Campaign '2700'
    if ($log -notmatch '这个槽位的存档无法读取') { throw 'Unexpected fourth line accepted' }
    Set-Content data/save_9.txt -Encoding ASCII -Value @('Mage','2','9')
    Set-Content data/save_8.txt -Encoding ASCII -Value @('Bad','2','11')
    # 第四关胜利后覆盖原档，再选 1 应直接进入第五关。
    $log = Invoke-Campaign '24333332411100'
    if ($log -notmatch '已保存到槽位 4.*1\. 休整并进入下一关.*第 5 关  王座密道') {
        throw 'Continue after save failed'
    }
    if ($log -notmatch '第 4 关  灰烬王座' -or (Get-Content data/save_4.txt)[2] -ne '5') { throw '4 -> 5 failed' }
    # 保存后按 0 回主菜单，再按 0 退出，不应自动进入第十关。
    $log = Invoke-Campaign '29335333291100'
    if ($log -notmatch '已保存到槽位 9.*1\. 休整并进入下一关.*1\. 开始新游戏' -or
        $log -match '第 10 关  深渊熔炉') { throw 'Return after save failed' }
    if ((Get-Content data/save_9.txt)[2] -ne '10') { throw '9 -> 10 failed' }
    $log = Invoke-Campaign '28933335330'
    if ($log -notmatch '这个槽位的存档无法读取' -or $log -notmatch '第 10 关  深渊熔炉' -or $log -notmatch '通关！Mage' -or $log -match '第 11 关') { throw 'Load failed' }
    # 继续或直接返回都不应写盘，另存也应保留原档。
    if ((Get-Content data/save_2.txt)[2] -ne '1') { throw 'Unexpected autosave' }
    $log = Invoke-Campaign '223300'
    if ((Get-Content data/save_2.txt)[2] -ne '1') { throw 'Menu return saved progress' }
    # 取消选槽后继续战斗。再保存时拒绝坏档，取消覆盖，改选第 10 槽。
    $keys = '223320133327210'.ToCharArray() + @('10', '1', '0')
    $log = ($keys | & $exe) -join ' '
    if ($LASTEXITCODE -ne 0 -or $log -notmatch '存档损坏或无法读取，请选择其他槽位' -or
        $log -notmatch '已保存到槽位 10' -or (Get-Content data/save_2.txt)[2] -ne '1' -or
        (Get-Content data/save_7.txt).Count -ne 4 -or (Test-Path data/save_5.txt) -or
        ((Get-Content data/save_10.txt) -join ',') -ne 'A,2,3') { throw 'Slot selection failed' }
    $list = ($log -split '选择存档槽位')[1] -split '请输入列表里的槽号'
    foreach ($slot in 1..10) {
        if ($list[0] -notmatch "\b$slot\. ") { throw "Missing slot $slot" }
    }

    # 写入失败时取消保存，回关间菜单重选。
    Set-Content data/save_5.txt.tmp -Encoding ASCII -Value 'Busy'
    $log = Invoke-Campaign '223325102610'
    if ($log -notmatch '保存失败' -or (Test-Path data/save_5.txt) -or
        (Get-Content data/save_6.txt)[2] -ne '2') { throw 'Save retry failed' }

    # 满槽时覆盖其他有效槽位，不改动读档来源。
    Set-Content data/save_5.txt -Encoding ASCII -Value @('Full','1','1')
    # 槽位 5 留有临时文件，覆盖失败后重试应再次确认，拒绝时保留旧档。
    $log = Invoke-Campaign '111B5111000'
    if ([regex]::Matches($log, '原进度无法恢复').Count -ne 2 -or
        [regex]::Matches($log, '已选择槽位 5').Count -ne 1 -or
        ((Get-Content data/save_5.txt) -join ',') -ne 'Full,1,1') { throw 'Retry confirmation failed' }
    $log = Invoke-Campaign '223321110'
    if (((Get-Content data/save_1.txt) -join ',') -ne 'A,2,2' -or
        (Get-Content data/save_2.txt)[2] -ne '1') { throw 'Full slot overwrite failed' }
    Write-Output 'Save checks passed'
    # 空行和纯空格应重输，合法名字中的所有普通空格都应原样保存。
    $name = '  Dark  Knight  '
    $keys = @('1', '1', '1', '', '   ', $name, '1', '1', '1', '0', '0')
    $log = ($keys | & $exe) -join ' '
    if ($LASTEXITCODE -ne 0 -or [regex]::Matches($log, '角色名不能为空').Count -ne 2 -or
        (Get-Content data/save_1.txt)[0] -cne $name) { throw 'Name input failed' }
    $log = Invoke-Campaign '2100'
    if (!$log.Contains("角色名：$name  职业：战士")) { throw 'Name round trip failed' }
    foreach ($invalidName in @('', '   ')) {
        Set-Content data/save_1.txt -Encoding ASCII -Value @($invalidName, '1', '1')
        $log = Invoke-Campaign '2100'
        if ($log -notmatch '这个槽位的存档无法读取') { throw 'Blank name accepted' }
    }
    Write-Output 'Name checks passed'
} finally {
    [Console]::OutputEncoding = $previousEncoding
    Pop-Location
}
