# ParkSync

From the project root run `.\Dataset\Build.cmd` and then `.\Dataset\build\ParkSync.exe`. The script uses the Visual Studio 2026 Insiders installation on the development PC. On another PC use an x64 Visual Studio Developer Command Prompt with C++17 support. In Visual Studio you can also add all four source files to one empty console project and set the working directory to the repository root.

Main.cpp has the only main function. Choose 1 for the unsorted array, 2 for AVL or 3 for the hash table and queue. Each session starts with 50,000 free spaces. Park an A Car with registration ABC123, look up ticket 1001, then exit with that ticket. PS100001 goes to the back of the line, so PS100016 is next. Changes stay in memory.

Dataset/Parking.h declares the shared record and operations. All three stores return the longest waiting free space in the requested category. The array scans for the smallest sequence number. AVL orders IDs and uses 15 queues for allocation. HashQueue uses a chained ID index and hashes categories into FIFO queues. The AVL parking result therefore measures queue access. Ticket searches still traverse records. Menu summaries use counters.

## Reproduce the measurements

Choice 4 runs one comparison. For seven fresh runs per structure, run `.\Dataset\Benchmark.ps1` from PowerShell after building. It first tests all menus, then records Trials.csv, Results.csv, Tests.txt and Benchmarks.svg. Generate.ps1 is optional and replaces parking.csv with the standard dataset.

![Benchmark graphs](Benchmarks.svg)

Results.csv reports the median of seven runs on Windows x64 with MSVC C++17 /O2. Each process loads the CSV once. Other timings divide a batch duration by 100 operations, including correctness checks. Small timings are sensitive to clock resolution and repeated lookups benefit from caching. Peak working set is sampled for the whole process in MiB. The graph converts load time to milliseconds.

Each run looks up the first, middle, last and missing IDs, parks 100 A cars, then fills the category outside the timer until one space remains. It tests availability with one space left and again when full. Count occupied traverses the structure to verify the counter. Exit releases 100 tickets spaced 33 apart. Add checks for duplicates before inserting 100 new IDs. The CSV remains unchanged.
