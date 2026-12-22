$types = 'Car','Bike','Truck'
foreach ($n in 10000,25000,50000,100000) {
    $file = if ($n -eq 50000) {'parking.csv'} else {"parking$n.csv"}
    $rows = @(
        'spaceID,zone,vehicleType'
        for ($i=0; $i -lt $n; $i++) {
            "PS$(100001+$i),$('ABCDE'[$i%5]),$($types[$i%3])"
        }
    )
    $rows | Set-Content "$PSScriptRoot/../Dataset/$file" -Encoding ascii
}
