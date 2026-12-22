# ParkSync

Zaman Abbas / 250201074 / CS 06 B / Data Structures 209111

[GitHub repository](https://github.com/Zamanabbas-28/DS-Project-250201074-CS6B) · [Technical report](report/ParkSync.pdf)

A driver needs the longest-waiting free space for a zone and vehicle type. ParkSync issues a ticket and returns the space to the back of the queue on exit. All three implementations use the same requests and category order.

- Unsorted array with a release sequence and doubling capacity
- AVL tree ordered by ID with 15 FIFO category queues
- Chained hash index for IDs and a separate category hash table with queues

## Build and run

Use Windows x64 with Visual Studio C++ tools. From the project root in an x64 Developer PowerShell run

~~~powershell
.\Dataset\Build.cmd
.\Dataset\build\ParkSync.exe
~~~

The build script also detects the development PC's VS 2026 Insiders installation. Alternatively compile the four files together from an x64 Developer Command Prompt.

~~~cmd
cl /EHsc /std:c++17 /O2 /W4 src\*.cpp /Fe:ParkSync.exe
ParkSync.exe
~~~

The working directory must contain Dataset and benchmarks. Options 1 to 3 start an empty car park with 50,000 spaces. Try parking an A Car, looking up ticket 1001, then releasing it. Changes last one session. Option 4 compares individual operations. Option 5 exports 12 mixed runs to benchmarks/Session.csv. Its memory column tracks the whole session's running peak.

## Reproduce the report

CSV inputs are included. The first command below is optional and overwrites the four generated datasets. Use PowerShell from the root after building.

~~~powershell
.\data_scripts\Generate.ps1
.\benchmarks\Scale.ps1
.\benchmarks\Benchmark.ps1
~~~

Scale.ps1 launches a fresh process per measurement and rotates structure order. Each run does 2,000 cycles of ID hit, ID miss, availability check, park, ticket check and exit. Only one ticket is active at a time. Each median below uses three runs. Time excludes loading. Memory is the process peak working set including loading, in decimal MB.

| Spaces | Array ms | AVL ms | Hash ms | Array MB | AVL MB | Hash MB |
|---:|---:|---:|---:|---:|---:|---:|
| 10,000 | 345.92 | 20.43 | 257.07 | 7.66 | 6.37 | 6.51 |
| 25,000 | 898.95 | 21.37 | 1385.76 | 10.88 | 9.29 | 9.63 |
| 50,000 | 1784.48 | 21.33 | 2955.14 | 17.33 | 14.12 | 14.73 |
| 100,000 | 3759.50 | 22.43 | 6367.25 | 30.24 | 23.86 | 24.95 |

[Raw scaling logs](benchmarks/Scaling.csv) · [Individual operation tests](benchmarks/Operations.md) · [Menu checks](benchmarks/Tests.txt)

AVL led this mix. A ticket search visits low IDs early in the AVL traversal, but late in the reverse-order hash record list. The result depends on the order of arrivals and departures. For ID lookup alone the hash index had the fastest median last-ID search.

The report records the supplied run. Repeating the scripts updates CSV and SVG outputs and will produce different measurements.
