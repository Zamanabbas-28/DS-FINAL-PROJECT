$types = 'Car','Bike','Truck'
$rows = @(
    'spaceID,zone,vehicleType'
    for ($i = 0; $i -lt 50000; $i++) {
        "PS$(100001+$i),$('ABCDE'[$i%5]),$($types[$i%3])"
    }
)
$rows | Set-Content "$PSScriptRoot/parking.csv" -Encoding ascii
