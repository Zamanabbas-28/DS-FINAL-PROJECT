$ErrorActionPreference = 'Stop'
Set-Location "$PSScriptRoot\.."
$exe = (Resolve-Path Dataset\build\ParkSync.exe).Path
$rows = foreach ($trial in 1..3) {
    foreach ($n in 10000,25000,50000,100000) {
        foreach ($offset in 0..2) {
            $choice = 1 + (($offset + $trial - 1) % 3)
            $line = & $exe --stress $choice $n
            if ($LASTEXITCODE -ne 0) { throw "Run failed for $choice / $n" }
            "$trial,$line"
        }
    }
}
@('Trial,Structure,N,Operations,Load_ms,Mixed_ms,Peak_MB') + $rows | Set-Content benchmarks/Scaling.csv -Encoding ascii
