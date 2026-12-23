**Session 1: let it crash, then look around**

```output
Thread 1 received signal SIGSEGV, Segmentation fault.
0x... in firstEven (a=...) at crashme.cpp:9
9	    return *found;                      // crashes when no element is even
#0  0x... in firstEven (a=...) at crashme.cpp:9
#1  0x... in main () at crashme.cpp:15
found = 0x...
$1 = (const int *) 0x...
#1  0x... in main () at crashme.cpp:15
15	    cout << firstEven(a) << "\n";
$2 = {3, 5, 7}
```

**Session 2: stop at the start of the function and step**

```output
Breakpoint 1 at 0x...: file crashme.cpp, line 6.
Thread 1 hit Breakpoint 1, firstEven (a=...) at crashme.cpp:6
6	    const int* found = nullptr;
7	    for (const int& x : a)
8	        if (x % 2 == 0 && found == nullptr) found = &x;
7	    for (const int& x : a)
$1 = (const int &) @0x...: 3
$2 = (const int *) 0x...
Num     Type           Disp Enb Address            What
1       breakpoint     keep y   0x... in firstEven(std::vector<int, std::allocator<int> > const&) at crashme.cpp:6
	breakpoint already hit 1 time
```

