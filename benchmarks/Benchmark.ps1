$ErrorActionPreference = 'Stop'
Set-Location "$PSScriptRoot\.."
$exe = (Resolve-Path Dataset\build\ParkSync.exe).Path
$names = 'Array','AVL','HashQueue'
$tests = foreach ($choice in 1..3) {
    $keys = "$choice x 1 PS150001 Z Bike 1 PS150001 B Bike 1 PS150001 7 PS150001 7 PS150000 7 PS999999 9 3 A Car ABC123 8 abc 8 1001 9 5 4 1001 8 1001 5 9 2 A Car 6 0"
    $output = ($keys | & $exe) -join ' '
    if ($LASTEXITCODE -or $output -notmatch 'Invalid input.*Invalid zone.*added successfully.*already exists.*PS150001.*PS150000.*space not found.*A\s+3334.*Ticket ID: 1001.*Invalid ticket.*PS100001.*Vehicle: ABC123.*A\s+3333.*50001.*50000.*Occupied: 1.*exit completed.*Ticket not found.*50001.*50001.*Occupied: 0.*A\s+3334.*Available space: PS100016.*Showing 20') {
        throw "Menu check failed for $choice. $output"
    }
    "$($names[$choice-1]) PASS - input validation, add, duplicate, ID search, park, ticket, exit, counts, FIFO and display"
}
$tests | Set-Content benchmarks\Tests.txt
$trials = foreach ($trial in 1..7) {
    foreach ($name in $names) {
        $p = New-Object System.Diagnostics.Process
        $p.StartInfo.WorkingDirectory = $PWD.Path
        $p.StartInfo.FileName = $exe
        $p.StartInfo.Arguments = "--benchmark $name"
        $p.StartInfo.UseShellExecute = $false
        $p.StartInfo.RedirectStandardOutput = $true
        $p.StartInfo.CreateNoWindow = $true
        [void]$p.Start()
        $peak = 0L
        while (!$p.HasExited) {
            $p.Refresh()
            $peak = [Math]::Max($peak, $p.PeakWorkingSet64)
            Start-Sleep -Milliseconds 5
        }
        $lines = $p.StandardOutput.ReadToEnd().Trim().Split([char]10)
        if ($p.ExitCode -or $lines.Count -ne 11) { throw "$name failed" }
        $p.Dispose()
        foreach ($line in $lines) {
            $op,$value = $line.Split(',')
            [pscustomobject]@{Trial=$trial;Structure=$name;Operation=$op;Unit='us';Value=[double]$value}
        }
        [pscustomobject]@{Trial=$trial;Structure=$name;Operation='Peak memory';Unit='MiB';Value=[math]::Round($peak/1MB,2)}
    }
}
$trials | Export-Csv benchmarks\Trials.csv -NoTypeInformation
$results = foreach ($op in ($trials.Operation | Select-Object -Unique)) {
    $row = [ordered]@{Operation=$op;Unit='us'}
    foreach ($name in $names) {
        $batch = $trials | Where-Object { $_.Structure -eq $name -and $_.Operation -eq $op }
        $row[$name] = ($batch.Value | Sort-Object)[3]
        $row.Unit = $batch[0].Unit
    }
    [pscustomobject]$row
}
$results | Export-Csv benchmarks\Results.csv -NoTypeInformation
$results | Format-Table

# Draw each panel from zero to the largest value for that operation.
$colors = '#136B71','#4657AA','#AE4D26'
$titles = 'Load 50,000 spaces','First ID','Middle ID','Last ID','Missing ID','Park a car','One space left','Category full','Count occupied','Exit by ticket','Add a space','Peak process memory'
$svg = @(
'<svg xmlns="http://www.w3.org/2000/svg" viewBox="0 0 1020 1180" width="1020" height="1180" font-family="Segoe UI,Arial,sans-serif" fill="#182C42">'
'<rect width="1020" height="1180" fill="#F3F6FA"/>'
'<text x="30" y="44" font-size="29" font-weight="bold">ParkSync  /  Performance comparison</text>'
'<text x="30" y="74" font-size="16">Median of 7 runs   |   50,000 spaces   |   Lower is better   |   Each panel has its own linear scale</text>'
for ($i=0; $i -lt 12; $i++) {
    $r = $results[$i]
    $max = ($names | ForEach-Object { [double]$r.$_ } | Measure-Object -Maximum).Maximum
    $x = 25 + 495 * ($i % 2)
    $y = 98 + 178 * [math]::Floor($i / 2)
    $unit = if ($i -eq 11) {'MiB'} elseif ($i -eq 0) {'ms'} else {'&#181;s'}
    "<g transform='translate($x $y)'><rect width='475' height='163' rx='10' fill='white'/>"
    "<text x='19' y='31' font-size='19' font-weight='bold'>$($titles[$i])</text><text x='450' y='31' text-anchor='end'>$unit</text>"
    for ($j=0; $j -lt 3; $j++) {
        $name = $names[$j]
        $v = [double]$r.$name
        $w = [math]::Round(227*$v/$max,4).ToString([cultureinfo]::InvariantCulture)
        if ($i -eq 0) { $v /= 1000 }
        $label = $v.ToString('0.000',[cultureinfo]::InvariantCulture)
        $top = 51 + $j*35
        "<g transform='translate(19 $top)' font-size='15'><text y='14'>$name</text><rect x='97' width='227' height='16' fill='#EDF2F7'/><rect x='97' width='$w' height='16' fill='$($colors[$j])'/><text x='432' y='14' text-anchor='end'>$label</text></g>"
    }
    '</g>'
}
'</svg>'
)
$svg | Set-Content benchmarks/Benchmarks.svg -Encoding ascii


